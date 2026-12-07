# Troubleshooting crashes on firmware 1.4.0.8 and Linux

If custom OSes or plugins crash every time you try them on firmware `1.4.0`, walk through these checks in order. Almost every failure on `1.4.0` traces back to one of the six issues below.

## 1. Instant recovery to stock firmware

Every custom OS and plugin lives on the microSD card, not internal flash. To get back to a clean stock boot at any time:

1. Power off the MPC Sample.
2. Remove the microSD card.
3. Boot the unit without the card to confirm stock firmware still runs normally.
4. On Linux, disable a broken mod without deleting your samples by renaming `autorun` to `autorun-off` and `autorun.sh` to `autorun.sh.off` (or temporarily renaming `VST2 Plugins` to `VST2 Plugins-off`).

## 2. Check the exact firmware build (`1.4.0.8` vs. older `1.4.0.x`)

The `MIDI Config` screen only prints `v1.4.0`, hiding the patch number. Community mods built for 1.4 (including SampQOL OS, SampleBoot 1.0.6+, MP Selector 1.3.1+, and Melodee) specifically target **1.4.0.8**.

If you installed an earlier 1.4 build or are unsure, re-flash `MPCSAMPLE-1.4.0.8-update.img` via Manual Update (see [Linux setup](linux-setup.md#updating-or-reinstalling-firmware-on-linux)).

## 3. Do not run 1.3-only OSes on 1.4.0.8

Firmware 1.4 changed the kernel (6.18 with `LoadPin`), moved the settings path to `/data/Settings/MPC Sample/MPC Sample.settings`, changed the stock binary, and changed how SD autorun launches.

- **Works on 1.4.0.8:** Melodee, SampQOL OS (latest release), Rhythmer OS (0.3.0+), SampleBoot (1.0.6+), MP Selector (1.3.1+).
- **1.3.0.12 only (will not start or will crash on 1.4.0.8):** Am MOD, MaiaOS, MPC 600 S, MPCTRACKER, DFOS v0.2.0, GRIDZILLA.

If you want to try a 1.3-only OS, either wait for its 1.4.0.8 release or roll the unit back to `1.3.0.12`.

## 4. The three 1.4.0.8 autorun traps

Even with a 1.4.0.8-compatible OS, three sharp edges cause boots to fail silently or loop:

1. **Developer Mode was not persisted.** After enabling **Dev Enhancements (Beta)** -> **Developer Mode**, you *must* shut down via the physical power button and press **Yes**. Cutting power or rebooting abruptly discards the setting.
2. **Missing `autorun.sh` at the card root.** Firmware 1.3 only looked for the `autorun/` folder. Firmware 1.4 requires **both** `autorun.sh` and `autorun/` sitting directly at the root of the SD card (not inside an extracted release subfolder).
3. **Missed the 1-second boot prompt.** On 1.4.0.8, the prompt `"Autorun script ... Do you want to run it now?"` stays on screen for roughly one second. If you miss it, stock firmware loads instead. Wait until the project finishes loading, eject the microSD card, and reinsert it to re-trigger the prompt.

## 5. Multi-boot (MP Selector) and folder-layout traps

If you use [MP Selector](https://github.com/fomoPhil/mpselector) and every OS freezes, black-screens, or crashes right after selecting it in Cover Flow:

1. **Never wrap a standalone `autorun.sh` inside a custom `/firmware/<id>/run.sh`.** MP Selector requires `run.sh` to stay in the foreground until you quit the OS. Standalone `autorun.sh` scripts (Melodee, RHYTHMER OS, MPC Simple) spawn detached background `systemd-run` units and exit immediately. The moment `run.sh` exits, MP Selector relaunches Cover Flow on top of the booting OS, and both apps fight over `/dev/fb0`, `/dev/snd/midiC0D0`, and audio until the unit freezes.
   - **Fix for Melodee and MPC Simple:** import their official release `.zip` using MP Selector's importer (`Add Firmware.html` or `node importer/cli.mjs <release.zip> <card-mount>`), which generates foreground `--wait` `run.sh` wrappers, cover art, and `SHA256SUMS`.
   - **Fix for SampQOL OS (0.5.1+), RHYTHMER OS (0.3.0+), and MP DOOM (1.0.4+):** upgrade to **MP Selector 1.3.1+** and copy their unmodified release folders directly into `/firmware/<id>/` with a plain `name` file and **no** custom `run.sh`. MP Selector 1.3.1's built-in `run_raw` runner handles them cleanly.
2. **Keep required root data folders at the card root.**
   - **RHYTHMER OS:** `/Rhythmer/` (containing `sound-catalog.json` and engine `Plugins/`) must sit at the SD card root, not nested inside `/firmware/rhythmer/`.
   - **MPC Simple:** `/MPC-Simple/Models/` must hold `htdemucs-4s.bin` or `spleeter-4stems.mpcsnn` at the card root.
3. **Unzip plugin archives.** Melodee and Stock 1.4.0.8 will not load `.clap` or `.so` plugins left inside raw `.zip` files in `Plugins/` or `VST2 Plugins/`.

## 6. Linux SD card traps (`noexec`, GPT, dirty eject)

- **SD cards mount `noexec`.** The MPC's `edisksd` daemon mounts removable media with `nodev,noexec,nosuid,nosymfollow`. You cannot execute binaries directly from `/media/<label>/`; working mods and launchers copy their binaries into RAM/tmpfs before running them. Never try to work around a failure by `chmod +x` on the SD card from Linux (exFAT ignores POSIX permissions anyway).
- **GPT partition table.** Reformat with an **MBR (`msdos`)** partition table and an ASCII volume label without spaces (see [Linux setup](linux-setup.md#formatting-a-microsd-card-on-linux)).
- **Dirty unmount / line endings.** Always run `sync` and unmount before pulling the card. If you edited `autorun.sh` on a computer, verify it uses Unix LF line endings (`file autorun.sh` must not say `CRLF`).
- **SampleBoot black screen with countdown beeps.** Earlier SampleBoot releases hit `cannot open /dev/fb0` on 1.4.0.8. Update to SampleBoot 1.0.5+ (1.0.6+ recommended) and check `autorun/sampleboot/last-boot.log` on the card.

## 7. Capture real crash logs over USB SSH instead of guessing

When a custom OS or plugin crashes, stop guessing and read the actual error over SSH:

1. Remove the SD card (or rename `autorun.sh`) so stock firmware stays up with Developer Mode enabled.
2. Connect over USB-C from Linux:
   ```bash
   ssh root@192.168.155.1
   ```
3. Check the mounted card path and existing logs:
   ```bash
   mount | grep /media
   ls -la /media/*/
   journalctl -u ac50.service -n 100 --no-pager
   dmesg | tail -n 50
   ```
4. Look for these specific clues:
   - **`LoadPin` or `Operation not permitted` in `dmesg`:** the mod tried to load a kernel module or execute something blocked by 1.4's kernel policy.
   - **`GLIBC_2.xx not found` or `cannot execute binary file`:** wrong architecture (`armv7` or `x86_64`) or compiled against a glibc newer than `2.39`.
   - **`Segmentation fault` right after scanning `VST2 Plugins`:** move all folders out of `VST2 Plugins/` and add them back one at a time, rebooting between tests, to isolate the crashing plugin.
   - **OS mod log files on the card:** check `autorun/sampleboot/last-boot.log` (SampleBoot) or the mod's own `Logs/` folder on the SD card.

## 8. Quick sanity test for your 1.4.0.8 unit right now

To prove your card, Linux workflow, and Developer Mode all work before adding multiple OSes or plugins:

1. Format a clean microSD card as **MBR + exFAT** labeled `MPCSD` on Linux.
2. Confirm your unit is on **1.4.0.8**, enable **Dev Enhancements (Beta)** -> **Developer Mode**, and shut down cleanly with the power button (**Yes**).
3. Download the latest release of **one** verified 1.4.0.8 mod (for example [Melodee](https://github.com/keremimo/melodee-sample/releases) or [SampQOL OS](https://github.com/snarebes/SampQOL-OS/releases)).
4. Unzip it on Linux and verify `ls /mnt/card` shows `autorun` and `autorun.sh` directly at the top level (not nested inside a versioned folder). Run `sync` and unmount cleanly.
5. Insert the card, power on, and press **Yes** immediately when the autorun prompt appears (or reinsert the card once booted if you miss it).

Once one clean OS boots reliably, switch to [SampleBoot](https://github.com/pxcm/SampleBoot) or [MP Selector](https://github.com/fomoPhil/mpselector) to manage multiple OSes on the same card.
