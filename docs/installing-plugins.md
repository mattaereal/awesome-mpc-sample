# Installing and building Knob FX plugins (v1.4.0.8)

Firmware `1.4.0.8` adds official support for custom **Knob FX** plugins on the MPC Sample, but Akai loads third-party plugins in-process with zero crash isolation. A single bad binary, wrong architecture, or broken init routine crashes the entire `MPC Sample` process.

Use this checklist before copying any plugin onto your microSD card from Linux.

## Hard rules on stock MPC Sample 1.4.0.8

1. **Effects only, no instruments.** Stock MPC Sample has a 320x240 SPI screen with no GPU driver bound and no full plugin browser UI. Third-party plugins only load as **Knob FX** effects (mapped to up to 6 knob parameters). Instrument plugins with touch GUIs are for larger standalone MPCs (or for alternative OSes like Melodee that ship their own host).
2. **64-bit ARM (`aarch64`) Linux binaries only, and pick the `-mpc-sdk.zip` asset.**
   - Desktop Linux x86_64 `.so` plugins will crash or fail to load.
   - Windows `.dll` and macOS `.vst` / `.component` plugins will not work.
   - Gen 1 MPC plugins compiled for 32-bit ARM (`armv7` / `armhf`) will not load on stock MPC Sample.
   - On Open MPC releases, projects often ship three archives: `-mpc-armv7.zip`, `-mpc-aarch64.zip`, and **`-mpc-sdk.zip`**. Pick **`-mpc-sdk.zip`** for `VST2 Plugins/`: it packages `plugin.json`, `*-arm64.so`, and skins in the exact folder format expected by Stock 1.4.0.8, SampQOL 1.4.0.8, and MPC Simple.
3. **glibc 2.39 maximum.** The MPC Sample runs embedded Linux with **glibc 2.39**. If you compile on a rolling Linux distro (Arch, Fedora, Tumbleweed) using a host cross-compiler instead of the SDK's pinned Zig toolchain, the binary can pull newer `glibc` or `libmvec` symbols and fail or crash on load.
4. **CPU budget: four Cortex-A55 cores.** The MPC Sample has the *little* cores of an MPC Live III (~1/3 single-thread speed of an A76). Heavy amp sims or reverbs tuned on a Live III can cause dropouts or watchdog resets on the Sample. Watch the **Usage Monitor** inside `MIDI Config` while testing.

## Exact SD card folder layout

The host is strict about directory structure. On your microSD card:

```text
<SD card root>/
└── VST2 Plugins/
    └── <Manufacturer> - VST - <PluginName>/
        ├── <plugin>.so
        └── (any preset / metadata files shipped in that plugin folder)
```

Common mistakes that break loading on Linux:

- **Loose `.so` files** dropped directly inside `VST2 Plugins/` without their enclosing plugin folder.
- **Double-nested folders** created by `unzip` (for example `VST2 Plugins/my-plugin-aarch64/Brand - VST - Name/...`). Move the inner plugin folder directly under `VST2 Plugins/`.
- **Wrong folder name or casing.** On Linux-formatted or case-aware setups, the root directory must be spelled `VST2 Plugins` with exact capitalization and a single space.

## Keep effects and instruments separate (two-folder layout)

If you dual-boot Stock 1.4.0.8 / SampQOL alongside Melodee or MPC Simple on the same microSD card, split plugins by type so Stock 1.4.0.8 never scans an instrument binary:

- **`<SD root>/VST2 Plugins/` (effects only):** official `-mpc-sdk.zip` effect folders containing `plugin.json` and `*-arm64.so`. Shared across Stock 1.4.0.8, SampQOL 1.4.0.8, MPC Simple, and Melodee.
- **`<SD root>/Melodee/Plugins/` (synth instruments and CLAP packs):** place Open MPC `aarch64` instrument folders (Dexed, OB-Xd, Profit-08, Clementine-XT, 8W8, OxZygen), Ellic Studio's dedicated `-mpc-sample.zip` synths (Melodee Poly, PD, Chip), and extracted `.clap` packs (such as hdslave) here. Always unzip `.clap` archives so the `.clap` binaries sit inside a subfolder rather than staying zipped.

### Tested 1.4.0.8 starter set

All binaries below are `ARM aarch64` with `GLIBC <= 2.35` and verified on MPC Sample 1.4.0.8:

- **Knob FX (`VST2 Plugins/`, `-mpc-sdk.zip`):** PotentialHeat, PotentialPunch, PotentialPatina, PotentialGrit, PotentialWarp, VHS Vibes, Overcast, PlateauXXL, OTTmpc.
- **Synths (`Melodee/Plugins/`):** Melodee Poly, Melodee PD, Melodee Chip, Dexed (DX7), OB-Xd, Profit-08, Clementine-XT, 8W8, OxZygen, plus extracted `hdslave` `.clap` plugins.

## Verify a plugin binary on Linux before copying it

Before putting a `.so` onto your SD card, verify its architecture and glibc symbol versions on Linux:

```bash
# 1. Confirm it is 64-bit ARM (ELF 64-bit LSB shared object, ARM aarch64)
file path/to/plugin.so

# 2. Check the highest GLIBC symbol required (must be <= 2.39)
readelf -V path/to/plugin.so | grep -oE 'GLIBC_[0-9]+\.[0-9]+(\.[0-9]+)?' | sort -Vu | tail -n 5
```

If `file` reports `ARM, EABI5` (32-bit) or `x86-64`, do not install it on stock MPC Sample. If `readelf` reports `GLIBC_2.40` or newer, rebuild it with the pinned SDK toolchain.

## Enabling and loading plugins on the hardware

1. Save your current project and back up the microSD card.
2. Copy the verified plugin folder into `<SD root>/VST2 Plugins/`, run `sync`, and unmount the card cleanly.
3. Boot the MPC Sample, press `SHIFT + PAD 8 (MIDI Config)` -> `B2 (Settings)` -> **Dev Enhancements (Beta)**.
4. Turn on **Dev Enhancements (Beta)** and **Custom Plug-In Support**.
5. **Power off cleanly (power button -> Yes) and turn the unit back on.** Plugins are only scanned at boot, and Beta toggles only persist after a clean shutdown.
6. Open the **Knob FX** list. Loaded custom effects appear at the bottom of the list.

## Building custom Knob FX plugins on Linux

The official [MPC Plugin Builder SDK](https://github.com/inmusic-software/mpc-plugin-builder-sdk) runs natively on Linux:

- **Requirements:** `git` and Python 3.9+.
- **Toolchain:** `python3 tools/build.py` downloads the pinned Zig cross-compiler automatically on first run (GNU cross-compilers and Docker are also documented in the SDK's `docs/building.md`). Using Zig avoids host `glibc` symbol leaks.
- **Target flags:** build for `aarch64` (`-mcpu=cortex-a55` recommended when tuning manually) and validate with the SDK desktop validator before copying to hardware so `VSTPluginMain` init bugs are caught before they crash the MPC.

For community porting patterns, benchmarks, and `knob_fx` parameter mapping details, read Open MPC's [MPC Sample platform brief](https://github.com/open-mpc/mpc-vst-plugins/blob/main/docs/MPC_SAMPLE.md).
