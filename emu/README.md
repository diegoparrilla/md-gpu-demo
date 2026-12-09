# The firmware in Hatari (EmuMD)

[EmuMD](https://github.com/neilrackett/emumd) builds this firmware's own C
code for the host as a `.mdfw` and runs it in its fork of Hatari, which has
a Multi-device on the cartridge port: the ST boots the cartridge image, the
firmware's `main()` runs on a host thread as core 0 and reads the ST's ROM3
accesses as it does on the device. It is the fast loop for logic, drawing,
input and the ST side. It times nothing on the RP (the emulated Multi-device
is infinitely fast, so the DRAW/C2P readout shows about 0): timings, and
anything that depends on them, still need the device.

`emu/emumd` is a submodule pinned to EmuMD `6b1cde1`, unmodified. The Hatari
fork it builds (`d1a926c`) goes to this project's own cache,
`tools/dev/builds/emumd-cache/`, not the shared `~/.cache/emumd`, which other
projects use at other EmuMD versions.

## Setup

```sh
git submodule update --init emu/emumd
tools/dev/build_hatari_fork.sh       # EmuMD's Hatari and EmuTOS, once
mkdir -p emu/tos
ln -s "/path/to/TOS 1.62 - English-UK - 50Hz" emu/tos/tos162uk.img
```

macOS needs `brew install cmake sdl2 libpng pkg-config`.
`tools/dev/hatari_fork.cmake` keeps an old XQuartz's libpng out of the build
(it breaks every screenshot) and adds `/Library/Frameworks` to the binary's
rpath for SDL2.framework. `emu/tos/`, `emu/sd/` (the emulated microSD card)
and `tools/dev/builds/` are gitignored.

## Build and run

```sh
tools/dev/mdfw.sh build              # build/md-gpu-demo.mdfw
tools/dev/mdfw.sh run                # in a window
tools/dev/mdfw.sh run --headless --frames 600 --no-user-config --screenshot build/shot.png
tools/dev/emu_shot.py build/emu/3d 500 6 2   # press 2 in the menu, save the last frame
```

`mdfw.ini` (at the repository's root) lists the sources: everything in
`rp/src` (EmuMD leaves out and stands in for the bus, SELECT and the SD card
driver) and this folder. The machine is an STE with TOS 1.62 and the borders
shown; `--machine st`, `--tos FILE` and other Hatari options after `--`
change it. The build is a release build (`_DEBUG=0`); `-V` shows the
firmware's `DPRINTF` lines in the log.

## What this folder adds

- `fb_workers.c`: the framebuffer's Thumb assembly workers
  (`fb_c2p_half`, `fb_chunk_reverse_copy48`, `fb_blit_key_row`) as C, which
  the host cannot assemble.
- `shim/hardware/interp.h`, `interp.c`: the interpolator, as far as the
  rotozoomers use it.
- `template_extra.c`: `commemul_getOverruns()` on EmuMD's ROM3 ring, and
  `select_poll()` (SELECT is never pressed).

In the firmware itself, `fb_chunked.c` passes core 1's jobs through a slot
under `#ifdef EMUMD` (a host's pointers do not fit the 32-bit FIFO), and
addresses derived from the linker-script symbols are kept in `uintptr_t`
(64 bits on the host; the build fails on a cast that would cut one).

## Limits

- **A device restart hangs the run.** After `reset_device()` (X in the menu,
  a SELECT press) the firmware waits for a reboot that never comes, and
  Hatari stops answering, even to SIGTERM: kill its process group. So the
  return to Booster can be followed up to the settings write and the reboot
  request, not into Booster.
- `--headless` stops after 500 frames unless `--frames` says otherwise.
- Never give Hatari a GEMDOS drive (`--harddrive`): it takes the first 1 KB
  of the cartridge, and the cartridge's boot code does not run.
- Use `--no-user-config`, or Hatari reads your own `hatari.cfg`.
