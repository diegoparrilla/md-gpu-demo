# Changelog

## v2.0.0 (2026-12-09) - release

Bug-fix release: selected framework fixes from `md-framebuffer-template` (from the run-up to its v1.1.0), without its new features or build/CI changes.

- `X` in the demo menu returns to Booster without a power cycle: the SidecarT switches to Booster and the Atari cold-resets into it.
- The firmware runs in Hatari through EmuMD for testing before flashing (`emu/README.md`).
- Moving the mouse no longer exits the menu to GEM. The ST now turns the mouse and joysticks off reliably on a cold boot, and gives TOS its settings back on exit.
- Resetting the ST after an exit to GEM starts the demo again instead of dropping straight back to GEM. The ST says hello at every boot and the RP starts a new session.
- Key presses and releases are no longer lost. The keyboard is read from the ACIA's interrupt instead of a poll inside the blit.
- No more torn frames when a demo takes longer than a frame. The ST blits only a newly published frame.
- The last word of the cartridge image is copied. An odd-sized image used to lose it, an `rte` in this build. Builds now stop at the first failed step instead of embedding a stale image.
- The RP's heap can no longer grow into the cartridge window the ST runs from.
- Pulling the SD card while `DEMO.YMS` streams no longer freezes the app (fatfs-sdk v3.6.2). SD and settings lookups are bounds-checked.
- SELECT works while the demo runs: a short press restarts the SidecarT, and a 10-second hold is a factory reset. Core 1 never touches flash, and interrupts are masked before jumping to Booster.
- Each core has a guarded 4 KB stack, and the ROM3 capture ring counts overruns.
- The 8x8 font gets real descenders (`g`, `j`, `p`, `q`, `y`, `,`, `_`), and the corrupt `"`, `8` and `~` glyphs are redrawn.
- `pico_w` is the only board: the `pico` and `sidecartos_16mb` targets never built.

## v2.0.0beta (2026-06-07) - release

First release based on the new `md-framebuffer-template` framework, with a rewritten demo set and menu system focused on classic Atari and demoscene effects such as animated menus, parallax scrolling, filled 3D vectors, multi-sprite stress tests, and Cojorotozoom-style intros. This release also improves sprite/tile rendering, main-loop performance, flash/RAM asset handling, clocking and DMA behavior, debug launch setup, and support for Atari ST, STE, Mega ST, and Mega STE.

## v1.0.3beta (2026-01-23) - release
- Bumped version and Atari ST firmware version.
- Optimized sprite/tile rendering and main loop performance.
- Moved sprite/tile/font assets to flash with RAM copies at runtime.
- Tweaked clocking and DMA priorities/behavior.
- Removed unused ROM_TEMP section, local settings, and unused libraries (sdcard, lwipopts, fatfs).
- Added AGENTS.md and improved debug launch behavior.

---

## v1.0.2dev (2025-08-17) - release
- Fixed screen address memory setting in ST computers.

---

## v1.0.0dev (2025-08-11) - release
- First version

---
