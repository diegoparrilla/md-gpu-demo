#!/usr/bin/env python3
"""emu_shot.py: run the firmware in EmuMD for a number of frames, press keys
once its main loop runs, and save the last frame as a PNG (with the run's log
beside it). Keys are ST scancodes (45 = X, 28 = Return, 1 = Esc); a single
character is typed as that character (2 = the digit 2).

Usage:  tools/dev/emu_shot.py <outdir> <frames> <settle_s> [key ...]
  e.g.  tools/dev/emu_shot.py build/emu/3d 500 6 2   # the 3D demo"""
import os, subprocess, sys, time
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
out, frames, settle, keys = os.path.abspath(sys.argv[1]), sys.argv[2], float(sys.argv[3]), sys.argv[4:]
os.makedirs(out, exist_ok=True)
log, fifo, shot = (os.path.join(out, n) for n in ("run.log", "cmd.fifo", "last.png"))
for p in (log, fifo, shot):
    if os.path.exists(p): os.remove(p)
cmd = [os.path.join(repo, "tools/dev/mdfw.sh"), "run", "--headless", "--frames", frames,
       "--timeout", "400", "--no-user-config", "-V", "--log", log, "--screenshot", shot,
       "--", "--cmd-fifo", fifo]
proc = subprocess.Popen(cmd, cwd=repo, stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT, start_new_session=True)
t0 = time.time()
while proc.poll() is None and time.time() - t0 < 300:
    try:
        if "Entering main loop" in open(log, errors="replace").read(): break
    except FileNotFoundError: pass
    time.sleep(0.5)
time.sleep(settle)
for k in keys:
    with open(fifo, "w") as f: f.write("hatari-event keypress %s\n" % k)
    time.sleep(1)
print("exit", proc.wait())
