# Linux setup and firmware updates

Akai only distributes desktop firmware updaters for Windows and macOS. On Linux, you can format SD cards properly, update or downgrade firmware with `.img` files, reach `mpc-sample.local`, and connect over USB SSH without Wine or a VM.

## Formatting a microSD card on Linux

Several custom OS crashes and silent boot failures on Linux come from how desktop partition tools format the card:

- **Use an MBR (MS-DOS) partition table, not GPT.** GNOME Disks and KDE Partition Manager default to GPT on large cards, which breaks low-level `autorun` routines on some setups.
- **Format as exFAT (or FAT32 for small cards) with a short ASCII volume label and no spaces** (for example `MPC` or `MPCSD`). The MPC mounts cards at `/media/<label>`, and spaces or non-ASCII labels can trip up shell scripts in community mods.
- **Use a fast UHS-I (V30 / A2) card.** Firmware 1.4 logs `"Disk Too Slow"` warnings when scrubbing long streamed samples on slow cards.
- **Always flush buffers before removing the card.** Run `sync` and unmount cleanly before pulling the reader; exFAT corrupts easily when yanked mid-write.

### CLI formatting example

Double-check your card's device path with `lsblk` first so you do not wipe another drive. Replace `/dev/sdX` with your actual SD card device:

```bash
# 1. Inspect devices and unmount any existing partition on the card
lsblk -o NAME,SIZE,MODEL,TRAN,MOUNTPOINTS
sudo umount /dev/sdX1

# 2. Create an MBR (msdos) partition table and one primary partition
sudo parted -s /dev/sdX mklabel msdos
sudo parted -s /dev/sdX mkpart primary 1MiB 100%

# 3. Format as exFAT with a clean ASCII label (requires exfatprogs)
sudo mkfs.exfat -n MPCSD /dev/sdX1
sync
```

If you prefer, you can also format the card directly on the MPC Sample after creating the MBR partition so the unit writes the exact layout it expects.

## Mounting the microSD card through the MPC (SD Card Access)

You do not need an external card reader to edit files on the microSD card from Linux:

1. Boot stock firmware cleanly (if a mod is crashing on boot, power on without the card, wait for stock firmware to load, reinsert the card, and press **No** on the autorun prompt).
2. Connect the MPC Sample via a data-capable USB-C cable.
3. Press `SHIFT + PAD 16 (PROJECT)`, turn the data encoder to **SD Card Access**, and press the encoder to expose the card as USB mass storage.
4. On Linux, check `lsblk -f` for the new removable partition (for example `/dev/sda1`). If your desktop does not auto-mount it, mount it owned by your user (mounting exFAT with plain `sudo mount` makes it `root:root` read-only for normal users):

```bash
# Option A: mount without sudo (auto-owned by your user)
udisksctl mount -b /dev/sdX1

# Option B: manual mount owned by your user (replace 1000 with id -u / id -g if needed)
sudo mount -o uid=1000,gid=1000 /dev/sdX1 /mnt
```

Before exiting **SD Card Access** on the MPC, always flush and unmount cleanly:

```bash
sync && sudo umount /mnt
```

## Updating (or reinstalling) firmware on Linux

Akai's v1.4.0 release notes warn that the automatic check inside `mpc-sample.local` can miss the 1.4.0 update. Use **Manual Update** with the `.img` file instead.

1. Download the official `.img` file from [Akai Pro MPC Sample Downloads](https://www.akaipro.com/downloads-and-support/downloads/?product=MPC%20Sample) or check the current direct `.img` URL in Akai's [updater manifest JSON](https://imb-web-az0x-updates.s3.amazonaws.com/mpc-sample/mpc-sample.version.json) (as of v1.4.0, the exact build expected by 1.4 mods is `1.4.0.8`).
2. Connect the MPC Sample to your Linux machine with a data-capable USB-C cable and power it on (without a mod SD card inserted).
3. Open `http://mpc-sample.local` (or `http://192.168.155.1` if mDNS does not resolve) in your browser.
4. Choose **Manual Firmware Upload** / **Manual Update**, select the `.img` file, and wait for the MPC to flash and reboot on its own. Do not unplug USB power while flashing.

To verify your exact build afterwards, press `SHIFT + PAD 8 (MIDI Config)`. Note that the display only prints `v1.4.0` without the final patch digit; if you are unsure whether you have `1.4.0.8` or an earlier `1.4.0.x` build, re-apply the `1.4.0.8` `.img` file via Manual Update.

### Rolling back to firmware 1.3.0.12

If you want to run 1.3-only operating systems (Am MOD, MaiaOS, DFOS v0.2.0, GRIDZILLA, MPC 600 S, MPCTRACKER), obtain the official `MPCSAMPLE-1.3.0.12-update.img` from Akai support downloads and flash it through the same Manual Update web flow. Back up your SD card and internal projects first.

## Fixing `mpc-sample.local` on Linux

The MPC Sample presents a USB-C gadget carrying UAC2 audio, MIDI, and an NCM network interface over one cable. If your browser cannot load `http://mpc-sample.local`:

1. **Test the direct USB IP first:** open `http://192.168.155.1` in a private/incognito window.
2. **Check the USB network interface:** run `ip link` and `ip addr` after plugging in the MPC. You should see an interface such as `usb0` or `enx...` receive an address on `192.168.155.0/24`.
3. **Verify mDNS (`avahi-daemon`):**
   ```bash
   sudo systemctl enable --now avahi-daemon
   ```
   Confirm `/etc/nsswitch.conf` lists `mdns_minimal [NOTFOUND=return]` before `dns` on the `hosts:` line.
4. **Pin a NetworkManager profile (Manjaro, Fedora, KDE Plasma):** create a dedicated Wired connection bound specifically to the MPC's USB interface (`usb0` / `enx...`) with IPv4 set to Automatic (DHCP) and "Use this connection only for resources on its network" enabled so it does not hijack your default internet route. Reconnect and reload `http://mpc-sample.local`.

## USB SSH and Remote Screen (v1.4.0.8)

1. Boot the MPC Sample **without** a mod SD card.
2. Press `SHIFT + PAD 8 (MIDI Config)` -> `B2 (Settings)` -> **Dev Enhancements (Beta)**.
3. Enable **Dev Enhancements (Beta)**, then enable **Developer Mode** (starts the USB SSH server) and optionally **Remote Screen**. Confirm every prompt.
4. **Power off cleanly using the physical power button and press Yes.** Developer Mode does not persist across a hard power cut; you must shut down cleanly once after enabling it.
5. Power the unit back on, check the **Remote Screen** page for the IP address and password, and connect from Linux:

```bash
ssh root@192.168.155.1
```

> **Security warning:** Developer Mode allows root access over USB without a password on some builds, and Remote Screen video/audio is unencrypted. Only connect the unit to machines and networks you trust while Developer Mode is enabled.

## USB audio and MIDI on Linux

The MPC Sample is a class-compliant USB Audio (UAC2) and MIDI device. Under PipeWire and ALSA, it shows up automatically with no driver installation required. Note that stock firmware exposes stereo audio, while custom OSes like SampQOL OS, Am MOD, and DFOS can expose 16 to 18 USB audio channels when enabled in their settings.
