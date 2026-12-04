#!/usr/bin/env python3
"""Hardware smoke test over USB serial (no extra packages needed).

    python3 tools/smoke.py [port]

Prints the firmware name, CPU load and free memory.  On the Fish firmware it
also loads all 12 programs one by one and reports each one's measured CPU load,
so you can see the real headroom on your Wingie.
"""
import os, sys, termios, time, glob, select

def open_port(path):
    fd = os.open(path, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    a = termios.tcgetattr(fd)
    a[0] = 0; a[1] = 0; a[2] = termios.CS8 | termios.CREAD | termios.CLOCAL; a[3] = 0
    a[4] = a[5] = termios.B115200
    termios.tcsetattr(fd, termios.TCSANOW, a)
    return fd

def talk(fd, line, wait=0.6):
    os.write(fd, (line + "\n").encode())
    out, end = b"", time.time() + wait
    while time.time() < end:
        r, _, _ = select.select([fd], [], [], 0.05)
        if r:
            try: out += os.read(fd, 4096)
            except BlockingIOError: pass
    return out.decode(errors="replace").strip()

port = sys.argv[1] if len(sys.argv) > 1 else (glob.glob("/dev/cu.usbserial*") + glob.glob("/dev/cu.wchusbserial*") + [None])[0]
if not port: sys.exit("no Wingie found on USB")
fd = open_port(port)
time.sleep(0.3)
info = talk(fd, "info", 1.0)
print(info)
if "Fish" in info:
    print(talk(fd, "ls", 1.0))
    worst = 0
    for s in range(12):
        r = talk(fd, f"load {s}", 1.5)
        time.sleep(2.0)       # let the load meter settle
        talk(fd, "cpu", 0.3)  # resets the peak
        time.sleep(2.0)
        st = talk(fd, "stat", 0.6)
        print(f"slot {s:2d}: {r.splitlines()[0] if r else '?'} | {st}")
        try: worst = max(worst, int(st.split("peak ")[1].split("%")[0]))
        except Exception: pass
    print(f"\nworst peak CPU {worst}% of the audio deadline")
    print("PASS" if worst < 90 else "WARNING: a program is close to the limit")
else:
    time.sleep(3)
    print(talk(fd, "cpu"))
