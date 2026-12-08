# AGENTS.md

Guidance for coding agents maintaining `mattaereal/awesome-mpc-sample` or assisting Akai MPC Sample owners with SD cards, Linux workflows, and custom Knob FX plugins.

## Repository map

- `README.md` - Curated awesome list, `1.3.0.12` vs. `1.4.0.8` custom OS compatibility matrix, and hardware reference table. Keep it scannable; do not add long tutorials here.
- `docs/quickstart-sd-setup.md` - Beginner-friendly 10-minute multi-boot 1.4.0.8 SD card setup guide (Windows, macOS, Linux, visual folder map, plain-English glossary).
- `docs/using-oses-and-plugins.md` - Human-friendly musical guide (OS selection, sample/plugin folder map, button workflows, Knob FX and synth cheat sheets).
- `docs/linux-setup.md` - MBR + exFAT formatting, SD Card Access with Linux `uid`/`gid` mount options, manual `.img` updates/downgrades, `mpc-sample.local`, and USB SSH.
- `docs/installing-plugins.md` - `VST2 Plugins/` layout, Open MPC `-mpc-sdk.zip` selection, two-folder split (effects vs. instruments), and Linux `file`/`readelf` ABI checks.
- `docs/building-a-knob-fx-plugin.md` - Compile-tested walkthrough for building a 6-knob `aarch64` Knob FX plugin on Linux with `mpc-plugin-builder-sdk` and Zig.
- `docs/troubleshooting-crashes.md` - `1.4.0.8` autorun traps, MP Selector `run.sh` foreground rule, `noexec` SD mount behavior, and USB SSH crash logging.
- `plugins/Rhythm Slicer/` - Ready-to-build 6-knob BPM-synced rhythmic slicer/trance gate + L/R auto-pan + SVF filter Knob FX plugin (`plugin.json`, `src/RhythmSlicer.cpp`, `README.md`).
- `CONTRIBUTING.md`, `.github/PULL_REQUEST_TEMPLATE.md`, `.github/workflows/links.yml`, `LICENSE` (CC0 1.0).

## Verified hardware and firmware invariants

Do not contradict or guess around these verified device facts:

- **Hardware (AC50):** Rockchip RK3566 (4x Cortex-A55 @ 1.8 GHz, `aarch64`), 2 GB RAM, 320x240 ST7796S SPI screen with no GPU driver bound, no Wi-Fi or Bluetooth, embedded Linux (`az07`) with PREEMPT_RT kernel and **glibc 2.39**.
- **SD card mount:** `edisksd` mounts microSD cards at `/media/<label>` with `nodev,noexec,nosuid,nosymfollow`. Binaries cannot execute directly from the card; launchers and OSes copy them into `/run` or tmpfs first. Recommend MBR (`msdos`) partition tables and short ASCII labels without spaces.
- **Firmware split (`1.3.0.12` vs. `1.4.0.8`):**
  - `1.3.0.12` auto-executes `autorun/` via `autorun.json` and `autorun.check`.
  - `1.4.0.8` runs kernel 6.18 with `LoadPin`, requires **Dev Enhancements (Beta)** -> **Developer Mode** persisted by a clean shutdown (power button -> **Yes**), requires **both** `autorun/` and `autorun.sh` at the card root, and shows the autorun confirmation prompt for roughly 1 second.
  - Never mark a `1.3.0.12`-only OS as supporting `1.4.0.8` without verifying its upstream release or README first.
- **Plugins on stock `1.4.0.8`:**
  - **Effects only** (6 Knob FX slots: 3 normal + 3 with `SHIFT`), `ARM aarch64`, `GLIBC <= 2.39`, loaded in-process without crash isolation.
  - Install into `<SD root>/VST2 Plugins/<Manufacturer> - VST - <Name>/` using official SDK packages (`-mpc-sdk.zip`, containing `plugin.json` and `*-arm64.so`), not `-mpc-armv7.zip` or desktop binaries.
  - Keep synth instruments and extracted `.clap` packs in `<SD root>/Melodee/Plugins/` so stock firmware never scans them.
- **Multi-boot rule (MP Selector):**
  - Every `/firmware/<id>/run.sh` must stay in the **foreground** until the OS exits and must not restart `ac50.service`.
  - Never wrap a standalone `autorun.sh` (which spawns a detached `systemd-run` unit and exits immediately) inside a custom `run.sh`; Cover Flow will relaunch on top of the booting OS and freeze the unit.
  - Use MP Selector's `importer/cli.mjs` (or `Add Firmware.html`) for Melodee and MPC Simple, and copy unmodified release folders directly into `/firmware/<id>/` with no custom `run.sh` on MP Selector 1.3.1+ (`run_raw`) for SampQOL OS, RHYTHMER OS, and MP DOOM.
- **Legal rule:** never commit Akai `.img` firmware binaries, factory `/content` audio, or commercial sample packs. Link only to official Akai pages/manifest or free open-licensed projects.

## Contribution and editing workflow

1. **Verify upstream live before writing.** Check live GitHub releases/READMEs (`gh release view`, raw READMEs) and confirm URLs resolve before recording version numbers, firmware compatibility, or free/paid labels.
2. **Keep table and lists synchronized.** When adding or updating a custom OS in `README.md`, update both the `Compatibility matrix` table and the corresponding firmware section (`Works on firmware 1.4.0.8 and 1.3.0.12` or `Firmware 1.3.0.12 only`).
3. **Formatting conventions:**
   - Bullet entries: `- [Project Name](https://example.com) - Concise factual description ending with a period.`
   - Use sentence-case headings, straight quotes, and `-` separators (no em dashes, no decorative emojis).
   - Follow `CONTRIBUTING.md`: state tested firmware versions and cost/license on every entry, keep PRs focused, and never add invented model co-author trailers to commits.
4. **Validate before committing:**
   - Verify all local relative file links and `#anchor` links across `README.md`, `CONTRIBUTING.md`, and `docs/*.md`.
   - Verify `.github/workflows/links.yml` parses as valid YAML and excludes non-routable local hostnames (`mpc-sample.local`, `melodee.local`, `rhythmer.local`, `192.168.*`).
   - Confirm new external URLs return HTTP 200 (matching what `lychee` checks in CI).

## Assisting users with real MPC Sample hardware

- **Mounting SD cards on Linux:** exFAT mounted with plain `sudo mount` is `root:root`; use `udisksctl mount -b /dev/sdX1` or `sudo mount -o uid=1000,gid=1000 /dev/sdX1 /mnt`, and always run `sync && sudo umount /mnt` before exiting **SD Card Access**.
- **Pre-flight binary checks:** run `file <binary>` (must be `ARM aarch64`) and `readelf -V <binary>` (highest `GLIBC_` must be `<= 2.39`) before deploying `.so` or `.clap` plugins.
- **Building Knob FX plugins:** keep parameter index `0` side-effect-free (Akai's host toggles parameter `0` during `prepare()`), build with `mpc-plugin-builder-sdk`'s Zig toolchain (`aarch64-linux-gnu.2.31`, `-mcpu=cortex_a55`), and pass both `tools/validate.py` and `host_sim <native.so> test --playing` before copying to hardware.
