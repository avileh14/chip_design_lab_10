#!/usr/bin/env python3
"""board_test.py - Lab 8 board tests over the UART (1 Mbps, 8N1, RTS/CTS)

Runs the board test table and prints PASS / FAIL for every line.

usage (PowerShell, from the project folder, after the board is programmed):
  python scripts\\board_test.py COM3                 all the tests (about 1 minute)
  python scripts\\board_test.py COM3 --read 030      read one register (address in hex)
  python scripts\\board_test.py COM3 --write 00C 16  write one register (address and data in hex)

Test 1 (no stray bytes) is meaningful only right after programming / pressing cpu_resetn.
"""
import sys
import time

BAUD = 8_000_000
MSG_LEN = 16
WIDTH = HEIGHT = 256
N_PIXELS = WIDTH * HEIGHT

# register map (pkg_rgf)
IMG_STATUS, IMG_TX_MON, IMG_CTRL = 0x000, 0x004, 0x008
FIFO_CFG, FIFO_STATUS = 0x00C, 0x010
RX_PKT_CNT, TX_PKT_CNT, COLOR_MSG_CNT, CFG_MSG_CNT = 0x018, 0x01C, 0x020, 0x024
SYS_CTRL, SYS_STATUS, SYS_VERSION = 0x02C, 0x030, 0x034   # Lab 10: moved by PARITY_ERR_CNT (0x028)
INVALID_ADDR = 0x7FF            # not mapped
COUNTERS = {"RX_PKT_CNT": RX_PKT_CNT, "TX_PKT_CNT": TX_PKT_CNT,
            "COLOR_MSG_CNT": COLOR_MSG_CNT, "CFG_MSG_CNT": CFG_MSG_CNT}

results = []


def report(num, name, ok, info=""):
    results.append((num, name, ok, info))
    print(f"  {'PASS' if ok else 'FAIL'}  {num:>2}. {name}   {info}")


# ---------------------------------------------------------------- messages
def read_cmd(addr):
    return b"{R" + f"{addr:03X}".encode() + b"}"


def write_cmd(addr, data):
    # {W A2A1A0 ,V xx DH1 DH0 ,V xx DL1 DL0}  - the first byte of every V field is don't care
    return (b"{W" + f"{addr:03X}".encode()
            + b",V\x00" + ((data >> 16) & 0xFFFF).to_bytes(2, "big")
            + b",V\x00" + (data & 0xFFFF).to_bytes(2, "big") + b"}")


def read_msg(ser):
    """one 16-byte message that starts with '{' and ends with '}', or None on timeout"""
    buf = bytearray()
    while True:
        chunk = ser.read(MSG_LEN - len(buf))
        if not chunk:
            return None
        buf += chunk
        if len(buf) < MSG_LEN:
            continue
        if buf[0] == ord("{") and buf[15] == ord("}"):
            return bytes(buf)
        del buf[0]                          # lost sync: drop one byte


def is_pixel(m):
    return m[6] == ord("C")


def read_reg(ser, addr):
    ser.write(read_cmd(addr))
    while True:
        m = read_msg(ser)
        if m is None:
            raise TimeoutError(f"no response to {{R{addr:03X}}}")
        if is_pixel(m):                     # a pixel message of a running image: skip it
            continue
        if m[2:5].decode(errors="replace") != f"{addr:03X}":
            raise ValueError(f"response for {m[2:5]!r}, expected {addr:03X}: {m!r}")
        return (m[8] << 24) | (m[9] << 16) | (m[13] << 8) | m[14]


def write_reg(ser, addr, data):
    ser.write(write_cmd(addr, data))
    ser.flush()
    time.sleep(0.01)                        # no response to a write: give it time before the next command


def read_counters(ser):
    return {name: read_reg(ser, a) for name, a in COUNTERS.items()}


def receive_image(ser, slow=False):
    """clear complete / error, start an image and receive it.
    returns (pixels {(row, col): (r, g, b)}, number of pixel messages, repeated positions)"""
    read_reg(ser, IMG_TX_MON)               # R0C: clears complete / error of the last image
    write_reg(ser, IMG_CTRL, 1)             # start
    pixels, count, repeated = {}, 0, 0
    while count < N_PIXELS:
        m = read_msg(ser)
        if m is None:
            break                           # timeout
        if not is_pixel(m):
            continue
        row = int.from_bytes(m[2:5], "big")
        col = int.from_bytes(m[7:10], "big")
        if (row, col) in pixels:
            repeated += 1
        pixels[(row, col)] = (m[12], m[13], m[14])
        count += 1
        if slow and count % 512 == 0:
            time.sleep(0.2)                 # slow reader: the PC buffer fills, RTS/CTS must stop the FPGA
        if count % 16384 == 0:
            print(f"        ... {count} pixels")
    return pixels, count, repeated


def save_ppm(pixels, name):
    with open(name, "w") as f:
        f.write(f"P3\n{WIDTH} {HEIGHT}\n255\n")
        for r in range(HEIGHT):
            f.write(" ".join("%d %d %d" % pixels.get((r, c), (0, 0, 0)) for c in range(WIDTH)) + "\n")


# ---------------------------------------------------------------- tests
def run_all(ser):
    print("1. reset: waiting 1 s for stray bytes ...")
    time.sleep(1.0)
    stray = ser.in_waiting
    report(1, "Reset - no stray bytes", stray == 0, f"bytes waiting: {stray}")
    ser.reset_input_buffer()

    v = read_reg(ser, SYS_VERSION)
    report(2, "Version read (RO)", (v >> 16) == 10, f"SYS_VERSION = 0x{v:08X} (lab {v >> 16}, rev {v & 0xFFFF})")

    s = read_reg(ser, IMG_STATUS)
    h, w, ready = s & 0x3FF, (s >> 10) & 0x3FF, (s >> 20) & 1
    report(3, "Image status", (h, w, ready) == (256, 256, 1),
           f"IMG_STATUS = 0x{s:08X}: height {h}, width {w}, ready {ready}")

    orig = read_reg(ser, FIFO_CFG)
    test_val = (2 << 3) | 5                 # almost_empty_thr 2, almost_full_thr 5
    write_reg(ser, FIFO_CFG, test_val)
    rb = read_reg(ser, FIFO_CFG)
    write_reg(ser, FIFO_CFG, orig)          # back to the original thresholds
    restored = read_reg(ser, FIFO_CFG)
    report(4, "Write and read-back (RW)", (rb & 0x3F) == test_val and restored == orig,
           f"wrote 0x{test_val:02X}, read 0x{rb:02X}; restored 0x{restored:02X}")

    read_reg(ser, SYS_STATUS)               # clear old flags
    before = read_reg(ser, SYS_VERSION)
    write_reg(ser, SYS_VERSION, 0x12345678)
    st = read_reg(ser, SYS_STATUS)
    after = read_reg(ser, SYS_VERSION)
    report(5, "Write to a read-only register", (st >> 1) & 1 == 1 and after == before,
           f"SYS_STATUS = 0x{st:X} (ro_wr_err {(st >> 1) & 1}), SYS_VERSION 0x{after:08X}")

    read_reg(ser, SYS_STATUS)               # clear old flags
    inv = read_reg(ser, INVALID_ADDR)
    st1 = read_reg(ser, SYS_STATUS)
    st2 = read_reg(ser, SYS_STATUS)
    report(6, "Invalid address", inv == 0 and (st1 & 1) == 1 and st2 == 0,
           f"{{R7FF}} -> 0x{inv:X}; SYS_STATUS 1st 0x{st1:X}, 2nd 0x{st2:X}")

    c0 = read_counters(ser)
    print("7. full image transfer ...")
    t0 = time.time()
    pix1, n1, rep1 = receive_image(ser)
    dt = time.time() - t0
    report(7, "Full image transfer", n1 == N_PIXELS and len(pix1) == N_PIXELS and rep1 == 0,
           f"{n1} pixel messages, {len(pix1)} positions, {rep1} repeated, {dt:.1f} s")
    save_ppm(pix1, "image_test.ppm")

    m1 = read_reg(ser, IMG_TX_MON)
    m2 = read_reg(ser, IMG_TX_MON)
    c1 = read_counters(ser)
    print("8. second image without reset ...")
    pix2, n2, rep2 = receive_image(ser)
    ok8 = ((m1 >> 20) & 1) == 1 and ((m1 >> 21) & 1) == 0 and ((m2 >> 20) & 1) == 0 \
        and n2 == N_PIXELS and pix2 == pix1
    report(8, "Completion and repeat", ok8,
           f"IMG_TX_MON 1st 0x{m1:06X} (complete {(m1 >> 20) & 1}, row {m1 & 0x3FF}, col {(m1 >> 10) & 0x3FF}), "
           f"2nd 0x{m2:06X}; 2nd image {n2} px, same as the 1st: {pix2 == pix1}")

    print("9. back pressure: slow reader (about 30 s) ...")
    if hasattr(ser, "set_buffer_size"):
        ser.set_buffer_size(rx_size=4096)   # Windows: small driver buffer, so RTS really drops
    pix3, n3, rep3 = receive_image(ser, slow=True)
    report(9, "Back pressure (slow reader)", n3 == N_PIXELS and rep3 == 0 and pix3 == pix1,
           f"{n3} px, {rep3} repeated, same as the 1st image: {pix3 == pix1}")

    d = {k: c1[k] - c0[k] for k in COUNTERS}
    ok10 = N_PIXELS <= d["TX_PKT_CNT"] <= N_PIXELS + 10 and d["COLOR_MSG_CNT"] == 0 \
        and 1 <= d["CFG_MSG_CNT"] <= 10 and d["RX_PKT_CNT"] == d["CFG_MSG_CNT"]
    report(10, "Counters (around the 1st image)", ok10,
           "deltas: " + ", ".join(f"{k} +{v}" for k, v in d.items()))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    import serial
    ser = serial.Serial(sys.argv[1], BAUD, parity=serial.PARITY_EVEN, timeout=2, rtscts=True)
    try:
        if "--read" in sys.argv:
            a = int(sys.argv[sys.argv.index("--read") + 1], 16)
            ser.reset_input_buffer()
            print(f"0x{a:03X} = 0x{read_reg(ser, a):08X}")
        elif "--write" in sys.argv:
            i = sys.argv.index("--write")
            a, d = int(sys.argv[i + 1], 16), int(sys.argv[i + 2], 16)
            write_reg(ser, a, d)
            print(f"wrote 0x{d:08X} to 0x{a:03X}")
        else:
            run_all(ser)
            failed = [r for r in results if not r[2]]
            print(f"\n=== {len(results) - len(failed)} / {len(results)} passed ===")
            print("image of the 1st transfer saved as image_test.ppm")
    finally:
        ser.close()


if __name__ == "__main__":
    main()
