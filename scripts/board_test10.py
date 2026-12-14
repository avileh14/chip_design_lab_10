#!/usr/bin/env python3
"""board_test10.py - Lab 10 board tests over the UART (8 Mbaud, 8E1, RTS/CTS)

usage (terminal, after the board is programmed):
  python3 board_test10.py PORT test1     reset: no stray bytes
  python3 board_test10.py PORT test2     back pressure (reader frozen for 8 s)
  python3 board_test10.py PORT test3     5 downloads in a row
  python3 board_test10.py PORT test4     5 downloads with commands sent during each
  python3 board_test10.py PORT test5     software reset during a download, then 1 download
  python3 board_test10.py PORT read 034  read one register (hex address)
add --save to write the last image as image_<test>.ppm
"""
import sys, time, threading

BAUD = 8_000_000
MSG_LEN = 16
WIDTH = HEIGHT = 256
N_PIXELS = WIDTH * HEIGHT

# ---- registers (Lab 10 register file, pkg_rgf) ----
IMG_STATUS, IMG_TX_MON, IMG_CTRL = 0x000, 0x004, 0x008
FIFO_CFG, FIFO_STATUS, PARSE_ERR_CNT = 0x00C, 0x010, 0x014
PARITY_ERR_ADDR = 0x028    # PARITY_ERR_CNT, new in Lab 10
SYS_CTRL, SYS_STATUS, SYS_VERSION = 0x02C, 0x030, 0x034   # moved by PARITY_ERR_CNT (0x028)
TIMER_ADDR = None          # the design has no download timer register: the PC time is used
TIMER_UNIT_S = None        # seconds per timer count, used only when TIMER_ADDR is set

results = []


def report(name, ok, info=""):
    results.append(ok)
    print(f"  {'PASS' if ok else 'FAIL'}  {name}   {info}")


def open_port(port):
    import serial
    return serial.Serial(port, BAUD, parity=serial.PARITY_EVEN, timeout=2, rtscts=True)


# ---------------------------------------------------------------- messages
def read_cmd(a):
    return b"{R" + f"{a:03X}".encode() + b"}"


def write_cmd(a, d):
    return (b"{W" + f"{a:03X}".encode() + b",V\x00" + ((d >> 16) & 0xFFFF).to_bytes(2, "big")
            + b",V\x00" + (d & 0xFFFF).to_bytes(2, "big") + b"}")


def read_reg(ser, a):
    """send {Rxxx} and return the 32-bit value (pixel messages are skipped)"""
    ser.write(read_cmd(a))
    buf = bytearray()
    while True:
        chunk = ser.read(MSG_LEN - len(buf))
        if not chunk:
            raise TimeoutError(f"no response to {{R{a:03X}}}")
        buf += chunk
        if len(buf) < MSG_LEN:
            continue
        if buf[0] == ord("{") and buf[15] == ord("}"):
            m = bytes(buf); buf.clear()
            if m[6] == ord("C"):
                continue
            return int.from_bytes(m[8:10] + m[13:15], "big")
        del buf[0]


def write_reg(ser, a, d):
    ser.write(write_cmd(a, d)); ser.flush(); time.sleep(0.01)


def counters(ser):
    c = {"parse": read_reg(ser, PARSE_ERR_CNT)}
    if PARITY_ERR_ADDR is not None:
        c["parity"] = read_reg(ser, PARITY_ERR_ADDR)
    return c


def timer_text(ser):
    if TIMER_ADDR is None:
        return "timer n/a (set TIMER_ADDR)", None
    v = read_reg(ser, TIMER_ADDR)
    return (f"timer {v} = {v * TIMER_UNIT_S:.3f} s" if TIMER_UNIT_S else f"timer raw {v}"), v


# ---------------------------------------------------------------- download
def download(ser, freeze_s=0, during=None):
    """clear flags, start an image, receive it. returns a dict of results.
    freeze_s: stop reading for this many seconds after 1 s (slow reader).
    during: function(stop_event) run in a thread while the image is received."""
    ser.reset_input_buffer()
    read_reg(ser, IMG_TX_MON)                       # R0C: clears complete / error
    ser.reset_input_buffer()
    stop = threading.Event()
    th = threading.Thread(target=during, args=(stop,)) if during else None
    pix, rep, resync, bad, others, vals = {}, 0, 0, 0, [], []
    buf, timeout, frozen = bytearray(), False, False
    ser.write(write_cmd(IMG_CTRL, 1))               # start
    t0 = time.perf_counter()
    if th: th.start()
    while len(pix) < N_PIXELS:
        chunk = ser.read(max(1, min(ser.in_waiting, 65536)))
        if not chunk:
            timeout = True
            break
        buf += chunk
        i = 0
        while len(buf) - i >= MSG_LEN:
            if buf[i] == ord("{") and buf[i + 15] == ord("}"):
                m = bytes(buf[i:i + MSG_LEN]); i += MSG_LEN
                if m[6] != ord("C"):
                    others.append(m[2:5].decode(errors="replace"))
                    vals.append(int.from_bytes(m[8:10] + m[13:15], "big")); continue
                r, c = int.from_bytes(m[2:5], "big"), int.from_bytes(m[7:10], "big")
                if r >= HEIGHT or c >= WIDTH:
                    bad += 1; continue
                if (r, c) in pix: rep += 1
                pix[(r, c)] = (m[12], m[13], m[14])
            else:
                i += 1; resync += 1
        del buf[:i]
        if freeze_s and not frozen and time.perf_counter() - t0 > 1.0:
            frozen = True
            print(f"        reader frozen for {freeze_s} s ...")
            time.sleep(freeze_s)
    dt = time.perf_counter() - t0
    stop.set()
    if th: th.join()
    time.sleep(0.3)                                 # replies that arrive after the last pixel
    if ser.in_waiting:
        extra = ser.read(ser.in_waiting)
        for k in range(0, len(extra) - MSG_LEN + 1, MSG_LEN):
            if extra[k] == ord("{") and extra[k + 15] == ord("}") and extra[k + 6] != ord("C"):
                others.append(extra[k + 2:k + 5].decode(errors="replace"))
                vals.append(int.from_bytes(extra[k + 8:k + 10] + extra[k + 13:k + 15], "big"))
    return dict(pix=pix, got=len(pix), missing=N_PIXELS - len(pix), rep=rep, resync=resync,
                bad=bad, timeout=timeout, time=dt, others=others, vals=vals)


def save_ppm(pix, name):
    with open(name, "w") as f:
        f.write(f"P3\n{WIDTH} {HEIGHT}\n255\n")
        for r in range(HEIGHT):
            f.write(" ".join("%d %d %d" % pix.get((r, c), (0, 0, 0)) for c in range(WIDTH)) + "\n")


def load_rom():
    """the image of mem/*.mem as {(row, col): (r, g, b)}, or None if the files are not found"""
    import os
    d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "mem")
    try:
        words = [[int(w, 16) for w in open(os.path.join(d, c + "_hex.mem")).read().split()]
                 for c in ("red", "green", "blue")]
    except OSError:
        return None
    rom = {}
    for i in range(N_PIXELS):
        sh = 24 - 8 * (i % 4)                       # 4 pixels in a ROM word, the MSB byte first
        rom[(i // WIDTH, i % WIDTH)] = tuple((w[i // 4] >> sh) & 0xFF for w in words)
    return rom


def fifo_text(v):
    return (f"0x{v:03X} (level {v & 0x1F}, almost_full {(v >> 7) & 1}, "
            f"overflow {(v >> 9) & 1}, underflow {(v >> 10) & 1})")


def run_and_check(ser, label, ref, **kw):
    """one download with counters before / after. returns (result, pass)"""
    c0 = counters(ser)
    d = download(ser, **kw)
    c1 = counters(ser)
    ttxt, _ = timer_text(ser)
    dpar = c1.get("parity", 0) - c0.get("parity", 0)
    dprs = c1["parse"] - c0["parse"]
    same = ref is None or d["pix"] == ref
    ok = (d["got"] == N_PIXELS and d["rep"] == 0 and d["resync"] == 0 and d["bad"] == 0
          and not d["timeout"] and dpar == 0 and dprs == 0 and same)
    report(label, ok,
           f"{d['got']} px, missing {d['missing']}, repeated {d['rep']}, resync {d['resync']}, "
           f"timeout {int(d['timeout'])}, PC {d['time']:.3f} s, {ttxt}, "
           f"parity +{dpar if PARITY_ERR_ADDR is not None else 'n/a'}, parse +{dprs}, same image {same}")
    return d, ok


# ---------------------------------------------------------------- tests
def test1(ser):
    print("test 1: reset - waiting 1 s for stray bytes (press cpu_resetn first) ...")
    time.sleep(1.0)
    n = ser.in_waiting
    report("1. reset, no stray bytes", n == 0, f"bytes waiting: {n}")
    ser.reset_input_buffer()
    v = read_reg(ser, SYS_VERSION)
    print(f"        SYS_VERSION = 0x{v:08X}")


def test2(ser, save=False):
    print("test 2: back pressure - fast download, then one with the reader frozen for 8 s")
    d1, _ = run_and_check(ser, "2a. fast download", None)

    def status_reader(stop):            # one reads of FIFO_STATUS while the reader is frozen (1 s .. 9 s)
        for wait in (3.0,):    # sent 3 s after the start; a 2nd command before the reply would be sent back-to-back
            if stop.wait(wait):
                return
            ser.write(read_cmd(FIFO_STATUS))

    d2, _ = run_and_check(ser, "2b. frozen reader", d1["pix"], freeze_s=8, during=status_reader)
    v = d2["vals"]
    ok = (len(v) == 1 and (v[0] >> 7) & 1 == 1 and (v[0] & 0x1F) >= 8
          and all((x >> 9) & 3 == 0 for x in v))
    report("2c. FIFO_STATUS while frozen", ok,
           f"{len(v)} replies: " + "; ".join(fifo_text(x) for x in v))
    st = read_reg(ser, FIFO_STATUS)
    report("2d. FIFO_STATUS after", (st >> 9) & 3 == 0, fifo_text(st))
    if save: save_ppm(d2["pix"], "image_test2.ppm")


def test3(ser, save=False):
    print("test 3: 5 downloads in a row")
    ref = None
    for n in range(1, 6):
        d, _ = run_and_check(ser, f"3.{n} download {n}", ref)
        ref = ref or d["pix"]
    rom = load_rom()
    if rom is None:
        print("        mem/*.mem not found: the image was not compared with the ROM")
    else:
        diff = sum(1 for k in rom if ref.get(k) != rom[k])
        report("3.6 image equals the ROM (mem/*.mem)", diff == 0, f"{diff} of {N_PIXELS} pixels differ")
    if save: save_ppm(ref, "image_test3.ppm")


COMMANDS = [("read", SYS_VERSION), ("read", FIFO_STATUS), ("read", IMG_STATUS),
            ("write", FIFO_CFG), ("read", FIFO_CFG)]


def test4(ser, save=False):
    print("test 4: 5 downloads, a command every 50 ms during each one")
    ref = None
    for n in range(1, 6):
        sent = []

        def sender(stop):
            k = 0
            while not stop.is_set():
                kind, a = COMMANDS[k % len(COMMANDS)]
                if kind == "read":
                    ser.write(read_cmd(a)); sent.append(f"{a:03X}")
                else:
                    ser.write(write_cmd(a, 0x28))       # same value as after reset
                k += 1
                time.sleep(0.05)

        d, _ = run_and_check(ser, f"4.{n} download {n}", ref, during=sender)
        ref = ref or d["pix"]
        ok = d["others"] == sent
        report(f"4.{n} replies", ok, f"{len(sent)} read commands sent, {len(d['others'])} replies, in order: {ok}")
    if save: save_ppm(ref, "image_test4.ppm")


def sw_reset_case(ser, tag, wait_s):
    """start a download, write sw_rst after wait_s seconds, check the state, run a full download"""
    ser.reset_input_buffer()
    read_reg(ser, IMG_TX_MON)
    ser.write(write_cmd(IMG_CTRL, 1))
    t0, got = time.perf_counter(), 0
    while time.perf_counter() - t0 < wait_s:
        got += len(ser.read(max(1, min(ser.in_waiting, 65536))))
    print(f"        after {wait_s} s: {got // MSG_LEN} messages received, "
          f"sending sw_rst (SYS_CTRL = 0x3: sw_rst = 1, enable stays 1)")
    ser.write(write_cmd(SYS_CTRL, 3)); ser.flush()
    time.sleep(1.0)
    ser.reset_input_buffer()
    time.sleep(0.2)
    stray = ser.in_waiting
    report(f"{tag}a. no more pixels after the reset", stray == 0, f"bytes waiting: {stray}")
    s = read_reg(ser, IMG_STATUS)
    f = read_reg(ser, FIFO_STATUS)
    c = counters(ser)
    ttxt, _ = timer_text(ser)
    report(f"{tag}b. state after reset", (s >> 20) & 1 == 1 and (f >> 6) & 1 == 1 and (f >> 9) & 3 == 0,
           f"IMG_STATUS 0x{s:08X} (ready {(s >> 20) & 1}), FIFO_STATUS 0x{f:08X}, counters {c}, {ttxt}")
    d, _ = run_and_check(ser, f"{tag}c. last download", None)
    return d


def test5(ser, save=False):
    print("test 5: software reset during a download - in the middle (0.5 s) and near the end (1.4 s)")
    sw_reset_case(ser, "5.1", 0.5)
    d = sw_reset_case(ser, "5.2", 1.4)
    if save: save_ppm(d["pix"], "image_test5.ppm")


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    ser = open_port(sys.argv[1])
    cmd, save = sys.argv[2], "--save" in sys.argv
    try:
        if cmd == "read":
            a = int(sys.argv[3], 16)
            ser.reset_input_buffer()
            print(f"0x{a:03X} = 0x{read_reg(ser, a):08X}")
            return
        tests = {"test1": test1, "test2": test2, "test3": test3, "test4": test4, "test5": test5}
        for name in (tests if cmd == "all" else [cmd]):
            tests[name](ser, save) if name != "test1" else tests[name](ser)
        print(f"\n=== {sum(results)} / {len(results)} passed ===")
    finally:
        ser.close()


if __name__ == "__main__":
    main()