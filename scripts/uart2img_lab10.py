#!/usr/bin/env python3

import sys

WIDTH, HEIGHT = 256, 256
MSG_LEN = 16
BAUD = 8_000_000

CLEAR_CMD = b"{R004}"   # read IMG_TX_MON: clears the sticky complete/error flags
START_CMD = b"{W008,V\x00\x00\x00,V\x00\x00\x01}"


def parse_stream(read, width=WIDTH, height=HEIGHT):
    img = [[(0, 0, 0)] * width for _ in range(height)]
    got = [[False] * width for _ in range(height)]
    count = skipped = resyncs = 0
    buf = bytearray()
    while count < width * height:
        while len(buf) < MSG_LEN:
            chunk = read(MSG_LEN - len(buf))
            if not chunk:
                print(f"timeout: only {count} of {width*height} pixels received")
                return img, skipped, resyncs
            buf += chunk
        m = bytes(buf)
        if m[0] != ord("{") or m[15] != ord("}"):
            del buf[0]                      # lost sync: drop one byte and look again
            resyncs += 1
            continue
        del buf[:]
        if m[6] != ord("C"):                # a register-read response, not a pixel
            skipped += 1
            continue
        row = int.from_bytes(m[2:5], "big")
        col = int.from_bytes(m[7:10], "big")
        if row >= height or col >= width:
            print(f"bad row/col in message: row={row} col={col}")
            continue
        img[row][col] = (m[12], m[13], m[14])
        got[row][col] = True
        count += 1
    return img, skipped, resyncs


def save_pgm(img, width=WIDTH, height=HEIGHT):
    with open("image.pgm", "w") as f:
        f.write("P2\n")
        f.write(f"{width} {height}\n")
        f.write("255\n")
        for row in img:
            gray = [round(0.299 * r + 0.587 * g + 0.114 * b) for r, g, b in row]
            line = " ".join(str(v) for v in gray)
            print(line + "\n")
            f.write(line + "\n")
    print("Image saved as image.pgm")


def save_ppm(img, width=WIDTH, height=HEIGHT):
    with open("image.ppm", "w") as f:
        f.write("P3\n")
        f.write(f"{width} {height}\n")
        f.write("255\n")
        for row in img:
            f.write(" ".join(f"{r} {g} {b}" for r, g, b in row) + "\n")
    print("Image saved as image.ppm (color)")


def save(img, width=WIDTH, height=HEIGHT):
    save_pgm(img, width, height)
    save_ppm(img, width, height)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    if sys.argv[1] == "--file":                       
        with open(sys.argv[2], "rb") as f:
            img, skipped, resyncs = parse_stream(f.read)
        print(f"done: {skipped} response msgs skipped, {resyncs} resync bytes dropped")
        save(img)
        return
    import serial
    ser = serial.Serial(sys.argv[1], BAUD, parity=serial.PARITY_EVEN, timeout=5, rtscts=True)   # RTS/CTS = the lab's back pressure
    ser.reset_input_buffer()
    if "--no-start" not in sys.argv:
        ser.write(CLEAR_CMD)
        resp = ser.read(MSG_LEN)            # 16-byte register-read response, discarded
        if len(resp) < MSG_LEN:
            print("warning: no response to IMG_TX_MON read")
        ser.reset_input_buffer()
        ser.write(START_CMD)
        print("start command sent")
    img, skipped, resyncs = parse_stream(ser.read)
    ser.close()
    print(f"done: {skipped} response msgs skipped, {resyncs} resync bytes dropped")
    save(img)


if __name__ == "__main__":
    main()
