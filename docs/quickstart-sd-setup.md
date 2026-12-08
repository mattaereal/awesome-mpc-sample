# Start here: 10-minute 1.4.0.8 SD card setup guide

This guide takes you from a blank microSD card to a working multi-boot MPC Sample running **Stock 1.4.0.8**, **Melodee**, **SampQOL OS**, **RHYTHMER OS**, **MPC Simple**, and custom **Knob FX plugins**. No terminal or coding experience is required; it works on Windows, macOS, and Linux.

**Safety guarantee:** nothing in this guide modifies your MPC Sample's internal flash memory. Every custom OS and plugin lives on the microSD card. Taking the card out and rebooting always returns your unit to factory stock.

## 30-second plain-English glossary

- **Stock firmware (`1.4.0.8`):** Akai's official operating system installed inside your MPC Sample.
- **Boot menu (`MP Selector` or `SampleBoot`):** a small menu that pops up at power-on so you can pick which OS to start with the data dial instead of swapping SD cards.
- **OS mod (`SampQOL OS`, `MPC SXL`):** enhances Akai's stock app with extra tracks, mixer inserts, or stem separation while keeping familiar buttons.
- **Alternative OS (`Melodee`, `RHYTHMER OS`, `MPC Simple`):** replaces the stock app while running (from RAM) with a completely different groovebox or workflow, then returns to the boot menu when you quit.
- **Knob FX plugin (`VST2 Plugins/`):** an ARM64 Linux effect plugin that loads directly inside Stock 1.4.0.8 (and SampQOL) controlled by the 3 physical knobs + `SHIFT`.

## What your finished SD card will look like

Keep this map open while copying files. Almost every crash happens when a folder ends up one level too deep (or in the wrong place):

```text
<SD Card Root>/
├── autorun.sh                     <-- from MP Selector 1.3.1 (SD Card Files/)
├── autorun/                       <-- from MP Selector 1.3.1 (SD Card Files/)
├── firmware/
│   ├── melodee/                   <-- added via MP Selector Add Firmware.html
│   ├── mpc-simple/                <-- added via MP Selector Add Firmware.html
│   ├── sampqol/                   <-- SampQOL 0.5.1 autorun/ + autorun.sh + name file
│   └── rhythmer/                  <-- RHYTHMER 0.3.0 autorun/ + autorun.sh + name file
├── Rhythmer/                      <-- RHYTHMER sound-catalog.json, Plugins/, Samples/
├── MPC-Simple/
│   └── Models/                    <-- htdemucs-4s.bin or spleeter-4stems.mpcsnn
├── Melodee/
│   ├── Plugins/                   <-- synth instruments & unzipped .clap packs
│   └── Samples/                   <-- WAV, SFZ, SF2, DecentSampler instruments
├── MPC-Sample/
│   └── Samples/                   <-- your WAV drums & loops for Stock / SampQOL
└── VST2 Plugins/                  <-- EFFECTS ONLY (-mpc-sdk.zip Knob FX folders)
    ├── PotentialBreaks - VST - PotentialHeat/
    └── ...
```

---

## Step 1: Prepare your MPC Sample (one-time setup)

1. **Make sure you are on firmware `1.4.0.8`.**
   Boot the MPC Sample **without** any mod SD card inserted. Press `SHIFT + PAD 8 (MIDI Config)` and check the version in the top right. It should say `v1.4.0`. Because the screen hides the last digit, if you are unsure whether you have `1.4.0.8` or an earlier `1.4.0.x` build, run Akai's official `1.4.0.8` updater (Windows/macOS desktop app, or Manual Update via `http://mpc-sample.local` on Linux; see [Linux setup](linux-setup.md)).
2. **Enable Developer Mode and Custom Plug-In Support:**
   - Press `SHIFT + PAD 8 (MIDI Config)` -> `B2 (Settings)` -> **Dev Enhancements (Beta)**.
   - Turn **Dev Enhancements (Beta)** -> **On**.
   - Turn **Developer Mode** -> **On** (confirm every warning).
   - Turn **Custom Plug-In Support** -> **On**.
3. **Shut down cleanly with the physical power button -> Yes.**
   Do not skip this. On firmware 1.4, Developer Mode is only saved after a clean power-button shutdown. Unplugging power immediately discards the setting.

## Step 2: Format your microSD card

- Use a reputable **UHS-I (V30 / A2)** microSD card (32 GB to 128 GB is plenty).
- Format it as **exFAT** with an **MBR (MS-DOS)** partition table and a short label with **no spaces** (for example `MPCSD`).
  - **Windows / macOS:** Disk Utility ("Master Boot Record" + "ExFAT") or the MPC Sample's own format option.
  - **Linux:** follow the 3-line `parted` + `mkfs.exfat` commands in [Linux setup](linux-setup.md#formatting-a-microsd-card-on-linux) (Linux desktop disk tools default to GPT, which can break booting).

## Step 3: Install the MP Selector v1.3.1 boot menu

1. Download the latest `MP-Selector-1.3.1.zip` (or newer) from [MP Selector Releases](https://github.com/fomoPhil/mpselector/releases/latest) and unzip it on your computer.
2. Open the extracted **`SD Card Files/`** folder.
3. Copy **`autorun.sh`**, the **`autorun/`** folder, and the empty **`firmware/`** folder to the top level of your microSD card.

Keep the `Add Firmware.html` file from that same zip handy on your computer for Step 4.

## Step 4: Add your operating systems (no terminal needed)

Download only the ones you want to try. All four below are verified on `1.4.0.8`:

### A. Melodee and MPC Simple (drag-and-drop in your browser)

1. Download the latest release zip of [Melodee](https://github.com/keremimo/melodee-sample/releases/latest) and/or [MPC Simple](https://sourceforge.net/projects/mpcsimple/files/).
2. Open **`Add Firmware.html`** (from the MP Selector zip) in Chrome, Brave, or Edge.
3. Select your microSD card folder and drag each `.zip` onto the page. It automatically unpacks the binaries, cover art, stem models, and checksums into `firmware/melodee/` and `firmware/mpc-simple/`.
   *(Linux terminal users can run `node importer/cli.mjs <release.zip> /mnt` instead.)*

### B. SampQOL OS (v0.5.1+)

1. Download the latest `SampQOL-OS-v0.5.1.zip` (or newer) from [SampQOL OS Releases](https://github.com/snarebes/SampQOL-OS/releases/latest) and unzip it.
2. Create a folder named `sampqol` inside `firmware/` on your SD card (`firmware/sampqol/`).
3. Copy SampQOL's **`autorun/`** folder and **`autorun.sh`** file into `firmware/sampqol/`.
4. Create a plain text file named `name` (no `.txt` extension) inside `firmware/sampqol/` containing one line: `SampQOL OS`.

### C. RHYTHMER OS (v0.3.0+)

1. Download `RHYTHMER-OS-0.3.0-SD.zip` (full SD package, not source) from [RHYTHMER OS Releases](https://github.com/jazzyrhythmer/mpc-sample-rhythmer-os/releases/latest) and unzip it.
2. Copy its **`Rhythmer/`** folder (containing `sound-catalog.json` and `Plugins/`) to the **top level** of your SD card (`<SD Root>/Rhythmer/`).
3. Create `firmware/rhythmer/` on the SD card, copy RHYTHMER's **`autorun/`** folder and **`autorun.sh`** file into it, and add a plain text file named `name` containing `RHYTHMER OS`.

> **Do not write custom `run.sh` scripts** inside `firmware/sampqol/` or `firmware/rhythmer/`. MP Selector 1.3.1 detects their unmodified `autorun/` folders and launches them automatically. Note also that **MPC SXL** cannot run from MP Selector yet and needs its own dedicated SD card.

## Step 5: Add Knob FX effects and synth plugins cleanly

Follow one golden rule so Stock 1.4.0.8 never crashes: **effects go in `VST2 Plugins/`, instruments go in `Melodee/Plugins/`.**

1. **For Stock 1.4.0.8, SampQOL, MPC Simple, and Melodee (effects only):**
   - Create a folder named exactly **`VST2 Plugins`** at the top level of the card.
   - Browse the [Open MPC Plugin Catalog](https://open-mpc.github.io/), filter for **effect** plugins, and download the **`-mpc-sdk.zip`** archive (not `-mpc-armv7.zip` and not desktop VSTs). Good first picks: PotentialHeat, PotentialPunch, PotentialPatina, VHS Vibes, Overcast, PlateauXXL, and OTTmpc.
   - Unzip each archive so `<Manufacturer> - VST - <PluginName>/` (containing `plugin.json` and `*-arm64.so`) sits directly inside `VST2 Plugins/`.
2. **For Melodee synth instruments and CLAP packs:**
   - Create **`Melodee/Plugins/`** on the card.
   - Unzip synth instruments here (for example [Melodee Poly, PD, and Chip](https://github.com/keremimo/mpc-vst-melodee-poly) `-mpc-sample.zip` builds, Dexed, OB-Xd, Profit-08, 8W8, or the [hdslave CLAP pack](https://github.com/hdslave/hdslave-Synths-and-Drum-Machines)). Always unzip `.zip` files so the `.so` or `.clap` binaries are extracted.

See [Installing plugins](installing-plugins.md) if you want to verify binary architecture on Linux before copying.

## Step 6: Safely eject and boot into Cover Flow

1. **Safely eject the microSD card** on your computer (on Linux: `sync && sudo umount /mnt`). Never pull an exFAT card without ejecting.
2. Insert the card into the MPC Sample and power it on.
3. Stock firmware starts first, then displays **"Autorun script ... Do you want to run it now?"** for about **1 second**. Press **Yes** immediately.
   *(Missed the 1-second window? Wait until stock finishes loading, pop the microSD card out, and push it back in; the prompt will appear again.)*
4. **MP Selector's Cover Flow** opens. Turn the dial to pick **Akai Stock**, **Melodee**, **SampQOL OS**, **RHYTHMER OS**, or **MPC Simple**, and press the dial to boot.

## What to read next

- **Make your first track right away:** read [Using OSes and plugins](using-oses-and-plugins.md) for button combos, where to drop WAV/SFZ/SF2 samples (including browser upload via `http://melodee.local` and `http://rhythmer.local`), and how to play RHYTHMER's 69 built-in drum kits with zero WAVs.
- **Hit a snag?** Check [Troubleshooting crashes](troubleshooting-crashes.md).
