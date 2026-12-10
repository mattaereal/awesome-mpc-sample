# Awesome MPC Sample [![Awesome](https://awesome.re/badge.svg)](https://awesome.re)

> Curated list of custom operating systems, multi-boot launchers, Knob FX plugins, developer tools, and Linux setup guides for the Akai Professional MPC Sample (AC50).

## Choose your path first

New to modding the MPC Sample? Start with **[Start here: 10-minute 1.4.0.8 SD card setup guide](docs/quickstart-sd-setup.md)** for a plain-English glossary, the exact SD card folder map, and drag-and-drop multi-boot instructions for Windows, macOS, and Linux (no terminal required).

Most crashes on the MPC Sample happen because of a mismatch between firmware **1.3.0.12** and **1.4.0.8**, or because of SD card mount rules (`noexec`, GPT vs. MBR, nested folders).

- **On firmware 1.4.0.8** (current Akai release): start with [Melodee](https://github.com/keremimo/melodee-sample), [SampQOL OS](https://github.com/snarebes/SampQOL-OS), [Rhythmer OS](https://github.com/jazzyrhythmer/mpc-sample-rhythmer-os), or a 1.4-ready launcher like [SampleBoot](https://github.com/pxcm/SampleBoot) or [MP Selector](https://github.com/fomoPhil/mpselector). Read [Troubleshooting crashes](docs/troubleshooting-crashes.md) first: Developer Mode is only saved after a clean shutdown, and the boot prompt stays on screen for about one second.
- **Want stock 1.4.0.8 + custom Knob FX plugins**: read [Installing plugins](docs/installing-plugins.md) before copying anything into `VST2 Plugins/`. Only 64-bit ARM (`aarch64`) effect plugins work on stock firmware.
- **Want 1.3-only OSes** (Am MOD, MaiaOS, MPC 600 S, MPCTRACKER, DFOS, GRIDZILLA): stay on or roll back to **1.3.0.12** until those projects publish 1.4.0.8 builds.
- **Using Linux**: read [Linux setup](docs/linux-setup.md) for MBR formatting, manual `.img` updates, fixing `mpc-sample.local`, and SSH debugging.
- **Once everything boots**: read [Using OSes and plugins](docs/using-oses-and-plugins.md) for practical, human-friendly workflows (where each OS looks for samples, loading RHYTHMER's 69 built-in kits, Melodee Freeze/Auto Sampler tricks, and musical recipes for each Knob FX and synth).

## Contents

- [Featured original project: MPC Quest OS](#featured-original-project-mpc-quest-os)
- [Official resources](#official-resources)
- [Custom operating systems](#custom-operating-systems)
- [Multi-OS bootloaders](#multi-os-bootloaders)
- [Plugins, catalogs, and SDK](#plugins-catalogs-and-sdk)
- [Developer frameworks, emulators, and tools](#developer-frameworks-emulators-and-tools)
- [Free legal samples, breaks, and instruments](#free-legal-samples-breaks-and-instruments)
- [Guides](#guides)
- [Hardware reference](#hardware-reference)
- [Communities](#communities)
- [Contributing](#contributing)
- [License](#license)

## Featured original project: MPC Quest OS

<p align="center">
  <a href="https://mattaereal.github.io/mpc-quest/">
    <img src="docs/images/mpc-quest-coverflow.png" alt="MPC Quest OS Cover Flow Mode Picker" width="460" />
  </a>
</p>

**[MPC Quest OS](https://github.com/mattaereal/mpc-quest)** ([try it live in your browser](https://mattaereal.github.io/mpc-quest/)) is an original, free, MIT-licensed standalone learning OS built specifically for the Akai MPC Sample (`1.4.0.8`, standalone or via MP Selector). Rather than replacing your studio DAW, it turns the MPC itself into a hands-on beatmaking coach with 8 Day-1 quests:

- **Beat Highway & Ear Detective** - 4-lane x 4-row-color finger drumming (Standard Akai/Melodics or two-hand Mirrored layout) plus a listen-and-mimic ear trainer with a 4-level Hint Ladder.
- **Beat Builder & Posture Lab** - 4-layer Drum-First/Sample-First step sequencer with Live Mute Jam and an animated 2-hand piano-finger diagram (`1` Thumb to `5` Pinky).
- **Shortcut Dojo & Knob FX Lab** - Plain-English Study Cards for 12 MPC `1.4.0.8` shortcuts, plus a live FX Sandbox (with real-time LPF/HPF/Resonance/Pan/Gate visualizers) and anti-brute-force Blind Ear `B3: LOCK IN!` challenges.
- **Chop Lab & 16-Levels Scale Lab** - Zoomed zero-crossing waveform chopping with Clean vs. Sloppy A/B comparison, Flip Highway, 16-Levels in-key bass/melody playing, and offline WAV + Akai `.xpm` export straight to your SD card.
- **Open Cartridge ecosystem & Browser Simulator** - Add new beat packs or labs in plain JSON (`cartridge.json`) without writing C++, test everything in the [hosted WASM Browser Simulator](https://mattaereal.github.io/mpc-quest/), and switch between 6 live themes and 3 fonts via `SHIFT + Pad 16`.

## Official resources

- [Akai Pro MPC Sample Downloads](https://www.akaipro.com/downloads-and-support/downloads/?product=MPC%20Sample) - Official hub for firmware `.img` files, Windows/macOS updaters, drivers, and manuals.
- [MPC Sample Firmware Downloads](https://www.akaipro.com/downloads-and-support/downloads/firmware/mpc/sample/) - Direct firmware download page.
- [Akai Updater Manifest (JSON)](https://imb-web-az0x-updates.s3.amazonaws.com/mpc-sample/mpc-sample.version.json) - Machine-readable manifest pointing to the current official `.img` release (useful on Linux when the web updater misses an update).
- [MPC Sample 1.4.0 Release Notes (PDF)](https://cdn.inmusicbrands.com/akai/sample/MPC%20Sample%201.4.0%20Release%20Notes.pdf) - Full changelog, known issues, and developer notes for v1.4.0.
- [MPC Sample Firmware Update Guide](https://support.akaipro.com/en/support/solutions/articles/69000877649-mpc-sample-firmware-update) - Official desktop updater and manual browser upload instructions.
- [MPC Sample 1.4 Dev Enhancements (Beta) FAQ](https://support.inmusicstore.com/en/support/solutions/articles/69000885361-mpc-sample-1-4-dev-enhancements-beta-frequently-asked-questions) - Official docs for custom Knob FX plugins, Developer Mode, USB SSH, screenshots, and Remote Screen.

## Custom operating systems

All projects below run from the microSD card without modifying internal eMMC flash. Removing the card or renaming `autorun` / `autorun.sh` returns the unit to stock firmware.

### Compatibility matrix

| Project | Focus | 1.3.0.12 | 1.4.0.8 | Cost | Notes |
| --- | --- | :---: | :---: | --- | --- |
| [Melodee](https://github.com/keremimo/melodee-sample) | 16-track groovebox + plugin host | Yes | Yes | Free (OSS) | Verified on 1.4.0.8 (v0.13.1 + MP Selector 1.3.1); 44.1 kHz, no Screen Mirror |
| [SampQOL OS](https://github.com/snarebes/SampQOL-OS) | Stock-based QOL expansion | Yes | Yes | Free | Verified on 1.4.0.8 (v0.5.1); works standalone or in MP Selector 1.3.1 |
| [Rhythmer OS](https://github.com/jazzyrhythmer/mpc-sample-rhythmer-os) | Electronic groovebox (24 engines) | Yes | Yes | Free (OSS) | Verified on 1.4.0.8 (v0.3.0); keep `Rhythmer/` at card root |
| [MPC Simple](https://sourceforge.net/projects/mpcsimple/) | Classic MPC workflow in JUCE | Yes | Yes | Free | Verified on 1.4.0.8 (1.0 Beta 15 via MP Selector 1.3.1 importer) |
| [MPC SXL](https://github.com/jsensurreal/mpc-sxl-releases) | 32-track mod, CLAP, NAM, USB host | Yes | Yes | Free (alpha) | Needs its own SD card (runs from root `autorun/`, not inside MP Selector) |
| [ArpeggiGator](https://github.com/OSCILLUNE/ArpeggiGator) | Dual-firmware arpeggiator mod | Yes | Yes | Free | Works on 1.3.0.12 and 1.4.0.8 |
| [MPC Sample MINIMOD](https://github.com/ioma8/mpc-minimod) | Lightweight stock QOL mod | Yes | Yes | Free | AutoTrim, octave shift, stock workflow on 1.3.0.12 and 1.4.0.8 |
| [EPICYCLE](https://github.com/tubedigga/EPICYCLE) | Tombola physics looping app | Yes | Yes | Free | Standalone looping environment targeting 1.4.x |
| [SampleTERM](https://github.com/OSCILLUNE/SampleTERM) | On-device Bash Linux terminal | No | Yes | Free | Type shell commands directly with the pads on 1.4.0.8 |
| [MPC Quest OS](https://github.com/mattaereal/mpc-quest) | Gamified beatmaking learning OS | Not tested | Yes | Free (MIT) | Verified on 1.4.0.8 (v0.5.0); 8 quests, Cover Flow, Study Cards, FX Sandbox, Chop/Scale Labs, WAV+`.xpm` export, [Browser Simulator](https://mattaereal.github.io/mpc-quest/) |
| [DFOS](https://getdfos.com/) | 16-track sampler OS + synths | Yes | Not yet | Free (beta) | Targets 1.3.0.12 (v0.2.0); verify releases for 1.4 builds |
| [GRIDZILLA](https://www.thesoundfactorynj.com/gridzilla) | Grid editor, piano roll, arranger | Yes | Not yet | Free | Targets 1.3.0.12 |
| [Am MOD](https://github.com/AlekseyMalykh/am-mod) | Arranger, mixer, synth, HS FX | Yes | Not yet | Free | Patches 1.3.0.12 stock app; includes Python Linux installer |
| [MaiaOS](https://github.com/rosen-wav/MaiaOS---Mpc-Sample-CFW) | Timeline DAW + 2-deck DJ mode | Yes | No | Free (OSS) | Anchored to 1.3.0.12 |
| [MPC 600 S](https://github.com/LA-2500/MPC-600-S) | MPC 3000 style OS + stems | Yes | Not yet | Free | Verifies `autorun.check` SHA-256 on boot |
| [MPCTRACKER](https://github.com/jeffwebb-to/mpc-sample-tracker) | 8-track ProTracker `.mod` tracker | Yes | Not yet | Free (MIT) | Developed on 1.3.0.12; early hardware testing |
| [FM1EXXLSAMPLE](https://github.com/sunskiefer/FM1EXXLSAMPLE) | 190 M-VAVE FM-1 synth engines | Yes | Not yet | Free (OSS) | Runs open-source FM-1 engines on 1.3.0.12 |
| [FM-STEP](https://github.com/DarrenAlexanderCole/fm-step) | 8-track FM/wavetable groovebox | Yes | Not yet | Free | Targets 1.3.0.12 |
| [LoopPad](https://github.com/larsoholm/LoopPad) | 4- or 8-track live looper app | Yes | Not yet | Free | Synced loop layouts with waveforms on 1.3.0.12 |
| [KAOSAMPLE](https://github.com/omarhuertasllc-ops/kaosample-beta) | Stems, looper, scale/chord add-on | Yes | Not yet | Free (beta) | Targets 1.3.0.12 |

### Works on firmware 1.4.0.8 and 1.3.0.12

- [Melodee](https://github.com/keremimo/melodee-sample) - Full 16-track groovebox built on `sample-base` with VST3/LV2/CLAP/VST2 hosting (including 32-bit ARM bridge), 3 built-in synths, SFZ/SF2/XPM/XPN/DecentSampler playback, auto-sampler, on-device stems, 41 effects, and a USB web UI at `http://melodee.local`.
- [SampQOL OS](https://github.com/snarebes/SampQOL-OS) - Free SD-card expansion for the stock app adding 16 drum tracks, step sequencer and Track View, mixer with pad/track/submix inserts and sidechain, 128-slice chop, on-device stem separation, 16 USB audio outputs, and VST2 Knob/Insert FX on 1.4.0.8.
- [Rhythmer OS](https://github.com/jazzyrhythmer/mpc-sample-rhythmer-os) - Electronic groovebox built on Melodee v0.11.0 for jungle, techno, house, and IDM, shipping 24 synth/drum engine entries, 69 kits, Acid generator, and a live Break Engine ([website and manual](https://jazzyrhythmer.github.io/mpc-sample/)).
- [MPC Simple](https://sourceforge.net/projects/mpcsimple/) - JUCE-based alternative OS focused on a classic MPC workflow, HTDemucs/Spleeter stem separation, VST2/CLAP plugin hosting, and MPC 2.0 project loading (1.0 Beta 15 verified on 1.4.0.8 via MP Selector 1.3.1).
- [MPC SXL](https://github.com/jsensurreal/mpc-sxl-releases) - Early-alpha mod by Jsen Surreal adding up to 32 tracks, sequence launching, Sample Library, CLAP hosting, NAM amp modeling, and multi-channel USB host/audio routing (supports 1.3.0.12 and 1.4.0.8; run on its own SD card rather than inside MP Selector).
- [ArpeggiGator](https://github.com/OSCILLUNE/ArpeggiGator) - Dual-firmware (1.3.0.12 and 1.4.0.8) performance arpeggiator mod for the MPC Sample.
- [MPC Sample MINIMOD](https://github.com/ioma8/mpc-minimod) - Lightweight SD-card mod for 1.3.0.12 and 1.4.0.8 that keeps the stock MPC Sample workflow while adding AutoTrim and octave shifting.
- [EPICYCLE](https://github.com/tubedigga/EPICYCLE) - Standalone looping environment featuring a Tombola physics sequencer that triggers pads from bouncing balls (targets 1.4.x).
- [SampleTERM](https://github.com/OSCILLUNE/SampleTERM) - On-device interactive Bash Linux terminal for firmware 1.4.0.8 typed with the pads or data dial.
- [MPC Quest OS](https://github.com/mattaereal/mpc-quest) - Original open-source standalone learning OS for firmware 1.4.0.8 featuring a full-screen Cover Flow picker across 8 quests (Beat Highway, Ear Detective, Beat Builder, 2-hand Posture Lab, Shortcut Dojo Study Cards, Knob & FX Sandbox with Blind Ear Lock-In, zero-crossing Chop Lab, and 16-Levels Scale Lab), WAV + Akai `.xpm` export, 6 themes, multi-cartridge JSON packs, MP Selector support, and a zero-overhead [WASM Browser Simulator](https://mattaereal.github.io/mpc-quest/).

### Firmware 1.3.0.12 only

- [DFOS](https://getdfos.com/) - Independent 16-track sampler OS by Damon Flores with 7 built-in instruments, grid/step editor, clip matrix, mixer with LUFS mastering meters, stem splitter, 16-channel USB audio out, and MPC 2.x/3.x expansion loading.
- [GRIDZILLA](https://www.thesoundfactorynj.com/gridzilla) - Step-grid and piano-roll environment adding instruments, MIDI editing, note nudging, transposition, song arrangement, mixer, and effect automation.
- [Am MOD](https://github.com/AlekseyMalykh/am-mod) - Stock-app mod for 1.3.0.12 adding an arranger, joint MIDI/audio recording, mixer, synth, 18-channel USB audio, 4 DSP effects, and 16 bundled Henry Skillz effects, with a cross-platform Python installer for Linux.
- [MaiaOS](https://github.com/rosen-wav/MaiaOS---Mpc-Sample-CFW) - Open-source custom firmware for 1.3.0.12 adding a timeline workflow, synth engines, multisampling, two-deck DJ mode (Mixxx beat-grid), AutoTune, and Airwindows effects.
- [MPC 600 S](https://github.com/LA-2500/MPC-600-S) - Sampler and sequencer modeled after the classic MPC 3000 OS, with timing correct, swing, arpeggiator, S600 programs, and optional stem separation models.
- [MPCTRACKER](https://github.com/jeffwebb-to/mpc-sample-tracker) - Eight-track MOD tracker in the spirit of ProTracker and Impulse Tracker that loads WAV samples and plays `.mod` files directly from the SD card.
- [FM1EXXLSAMPLE](https://github.com/sunskiefer/FM1EXXLSAMPLE) - Runs 190 open-source M-VAVE FM-1 synth engines on the MPC Sample (1.3.0.12).
- [FM-STEP](https://github.com/DarrenAlexanderCole/fm-step) - Eight-track FM and wavetable synth/sampler groovebox for firmware 1.3.0.12.
- [LoopPad](https://github.com/larsoholm/LoopPad) - Synchronized 4- or 8-track live looping app with waveform displays for firmware 1.3.0.12.
- [KAOSAMPLE](https://github.com/omarhuertasllc-ops/kaosample-beta) - SD-card add-on for 1.3.0.12 adding stem export, looper, scale/chord tools, and master EQ.

## Multi-OS bootloaders

Keep stock firmware and multiple custom OSes on one microSD card and choose at power-on with the data dial.

- [SampleBoot](https://github.com/pxcm/SampleBoot) - Lightweight boot selector supporting both 1.3.0.12 and 1.4.0.8 (use v1.0.6+ for 1.4 fixes and `/dev/fb0` handling); drop each OS into `autorun/mods/`, customize colors via the [online theme editor](https://sampleboot.com/theme-editor.html), and read boot diagnostics from `autorun/sampleboot/last-boot.log`.
- [MP Selector](https://github.com/fomoPhil/mpselector) - Cover Flow and Library launcher supporting 1.3.0.12 and 1.4.0.8 (use v1.3.1+ for SampQOL on 1.4.0.8); includes a browser/CLI firmware importer (`node importer/cli.mjs`) and defines the [MP Selector Standard](https://github.com/fomoPhil/mpselector/blob/main/docs/STANDARD.md) so quitting an OS returns cleanly to the menu.

## Plugins, catalogs, and SDK

Desktop VST2/VST3 binaries will not load on the MPC Sample. Stock firmware 1.4.0.8 runs **64-bit ARM (`aarch64`) Linux VST2 effect plugins** as Knob FX only (up to 6 mapped parameters), loaded in-process without crash isolation. See [Installing plugins](docs/installing-plugins.md) before testing.

- [MPC Plugin Builder SDK](https://github.com/inmusic-software/mpc-plugin-builder-sdk) - Official MIT-licensed SDK from inMusic/Akai for building native ARM64 Knob FX effects (and instruments for larger MPCs) in C++ on Linux, macOS, or Windows using Zig or GNU toolchains (see our [Beat Stutter walkthrough](docs/building-a-knob-fx-plugin.md)).
- [Open MPC Plugin Catalog](https://open-mpc.github.io/) - Checksummed community catalog of free standalone VST2 plugins, add-ins, and device patches with MPC Sample compatibility labels.
- [open-mpc/mpc-vst-plugins](https://github.com/open-mpc/mpc-vst-plugins) - Community porting toolchain, Skin Studio, benchmarks, and the essential [MPC Sample platform brief](https://github.com/open-mpc/mpc-vst-plugins/blob/main/docs/MPC_SAMPLE.md).
- [MPC VST](https://mpcvst.com/) - Directory of free standalone MPC effect and instrument plugins.
- [RunMPC](https://runmpc.com/) - Community hub indexing standalone MPC apps, custom OS releases, plugins, and games.
- [Sample Mods](https://samplemods.com/) - Dedicated MPC Sample mod directory tracking custom OS releases, launchers, plugins, and changelogs.
- [FW//RADAR](https://fwradar.com/) - Firmware tracker covering Akai MPC Sample and other hardware music gear.
- [HenrySkillz D.S.B Mod Kit](https://github.com/Holla-Back-Entertainment/henryskillz-mpc-sample-mod-kit) - Nine free insert effects (saturator, channel strip, bus compressor, EQ, crush, pump) and workflow tools for MPC Sample.
- [Loopsy](https://github.com/GreasyCratez/Loopsy) - Free 1.4.0+ Knob FX modifier looper with up to 8 undo/redo layers and tape ageing.
- [Loopop's Free 1.4 Plugins & FM-1 Porting Guide](https://www.patreon.com/loopop/posts/v1-4-is-here-to-176262196) - Free downloads of Delay Highway and 3 Track Looper Knob FX plus the AI-assisted FM-1 app porting walkthrough featured in [Loopop's 1.4 video](https://www.youtube.com/watch?v=sA9RmpaC8bc).
- [Rhythm Slicer (in this repo)](plugins/Rhythm%20Slicer/README.md) - Open-source 6-knob automated rhythmic slicer with continuous Speed (plus 2-bar `1/8 -> 1/128` Auto-Prog riser), resonant SVF Cutoff/Reso, 6 Pan Modes (`Auto L/R`, `Random`, `Wave`, `Center`, `Left`, `Right`), and built-in stereo Space echo/reverb ([download prebuilt v2.0.0 zip](https://github.com/mattaereal/awesome-mpc-sample/releases/tag/rhythm-slicer-v2.0.0)).
- [hdslave Synths & Drum Machines](https://github.com/hdslave/hdslave-Synths-and-Drum-Machines) - Eleven free `aarch64` CLAP instruments and effects (TB-MPC-3-P-0, Reverie, Cortex Filter, MoonBass, Nexus, Necronomicon, Psychic, Foundry, Anvil, Machine, Mystik) for Melodee.
- [Melodee Synths (Poly, PD, Chip)](https://github.com/keremimo/mpc-vst-melodee-poly) - Three free Open MPC synths from Ellic Studio with dedicated `-mpc-sample.zip` builds: [Melodee Poly](https://github.com/keremimo/mpc-vst-melodee-poly), [Melodee PD](https://github.com/keremimo/mpc-vst-melodee-pd), and [Melodee Chip](https://github.com/keremimo/mpc-vst-melodee-chip) (place in `Melodee/Plugins/`).

## Developer frameworks, emulators, and tools

- [sample-base](https://github.com/keremimo/sample-base) - Open-source JUCE starter framework for building standalone MPC Sample apps targeting 1.3.0.12, 1.4.0.7, and 1.4.0.8 (powers Melodee and Rhythmer OS).
- [Virtual MPC Sample](https://github.com/orrpunk-art/virtual-mpc-sample) - Runs unmodified stock 1.3.0.12 or 1.4.0.8 firmware in QEMU with a full interactive browser front/rear panel, root SSH, `strace`, `autorun` testing, and a complete stock screen map.
- [mpc-sample-emulator](https://github.com/Phenix2417/mpc-sample-emulator) - Runs stock 1.3.0 firmware and SD-card mods (SampleBoot, SampQOL) inside the Debian Linux Terminal on Pixel/Android phones.
- [MPCTK (MPC Sample Toolkit)](https://github.com/tarikcampos/MPC-Sample-Toolkit) - Open-source Python CLI and PySide6 GUI for reading, editing, and generating hardware-validated `.xpj` projects, chromatic/scale pad banks, and WAV injections.
- [MPC Sample Kit Maker](https://github.com/WorldLinkStudio/mpcsample) - Web and desktop tool for building drum kits on a 16-pad layout and exporting `.xpj` projects for MPC Sample hardware.
- [Le Resampler](https://github.com/flug/Le-Resampler) - Desktop sample library manager that scans, tags, previews, and exports categorized WAV folders straight to your MPC Sample microSD card.
- [MPC Sample Secrets](https://github.com/c1t1zen1/MPC-Sample-Secrets) - Reference indexing hardware shortcuts, hidden menus, firmware tables, and internal FX parameters.
- [MP DOOM](https://github.com/fomoPhil/mp-doom) - Playable DOOM port for the MPC Sample (runs directly or via MP Selector).
- [Beat-Train](https://github.com/drose030/beat-train-mpc-sample) - Pad-based drum rhythm game for firmware 1.3.0.12.
- [MPC TIC-80](https://github.com/garrettjwilke/mpc-tic80) - Fantasy-console game player packaged as an SD-card app for firmware 1.3.0.12.

## Free legal samples, breaks, and instruments

Melodee and RHYTHMER OS stream `.sfz`, `.sf2`, `.dspreset`, and WAV files straight from the microSD card, so a 64–128 GB card turns the MPC Sample into a deep standalone instrument and breakbeat library:

- [SFZ Instruments (GitHub Org)](https://github.com/sfzinstruments) - Large collection of free, open-source SFZ multisampled instruments including [jRhodes3c (1977 Rhodes Mark I)](https://github.com/sfzinstruments/jlearman.jRhodes3c) and [SplendidGrandPiano (Steinway)](https://github.com/sfzinstruments/SplendidGrandPiano).
- [GeneralUser GS SoundFont](https://github.com/mrbumpy409/GeneralUser-GS) - Compact, well-balanced General MIDI / GS `.sf2` SoundFont covering 128 instruments (pianos, strings, brass, organs, basses, and drum kits) in a single ~30 MB file.
- [Dirt-Samples](https://github.com/tidalcycles/Dirt-Samples) - Open library of classic drum machine WAVs (808, 909, Linn, CR-78), breakbeats, bass one-shots, chords, and percussion used by TidalCycles.
- [Pianobook](https://www.pianobook.co.uk/) - Community library of free DecentSampler (`.dspreset`) and SFZ felt pianos, Rhodes, strings, guitars, and experimental instruments (playable on Melodee Keygroup tracks).

## Guides

Detailed step-by-step docs live outside this index so the main list stays easy to scan:

- [Start here: 10-minute 1.4.0.8 SD card setup guide](docs/quickstart-sd-setup.md) - Zero-terminal, cross-platform walkthrough (Windows, macOS, Linux) with a plain-English glossary, exact SD card folder tree, MP Selector `Add Firmware.html` drag-and-drop setup, and clean effects vs. synths plugin layout.
- [Using OSes and plugins (practical guide)](docs/using-oses-and-plugins.md) - Human-friendly field guide: which OS to boot for a given session, exact sample folders and browser upload URLs (`rhythmer.local`, `melodee.local`), button combos, Resample Pad and Deep Freeze CPU tricks, and musical cheat sheets for Knob FX and synths.
- [Building a custom Knob FX plugin (Beat Stutter walkthrough)](docs/building-a-knob-fx-plugin.md) - End-to-end Linux tutorial for building a 6-knob tempo-synced Beat Stutter effect in C++17 with the official MPC Plugin Builder SDK and Zig toolchain.
- [Linux setup and firmware updates](docs/linux-setup.md) - Formatting microSD cards with MBR + exFAT/FAT32, manual `.img` updates and downgrades without Windows/macOS, fixing `mpc-sample.local`, USB audio/MIDI under PipeWire, and SSH access.
- [Installing and building Knob FX plugins](docs/installing-plugins.md) - Exact `VST2 Plugins/` directory layout, `aarch64` vs. `armv7` checks, glibc 2.39 ABI limits, effects-only rules, and Linux SDK cross-compilation.
- [Troubleshooting crashes on 1.4.0.8 and Linux](docs/troubleshooting-crashes.md) - Fixing every common failure mode: Developer Mode not saving, the 1-second autorun prompt, `noexec` SD mounts, nested zip folders, live SSH crash logs, and instant stock recovery.

## Hardware reference

Verified device facts from hardware dumps and inMusic published source (`open-mpc/mpc-vst-plugins`):

| Component | Specification |
| --- | --- |
| SoC | Rockchip RK3566, 4x Cortex-A55 @ 1.8 GHz (`performance` governor, `aarch64`) |
| Memory and storage | 2 GB RAM, 7.6 GB eMMC (`/content` 3.9 GB, `/data` 1.7 GB), microSD at `/media/<label>` |
| OS and ABI | Embedded Linux (`az07`), PREEMPT_RT kernel (6.12 on 1.3; 6.18 + `LoadPin` on 1.4), glibc 2.39 |
| Display | 320x240 ST7796S SPI panel, 16-bit RGB565 / XR24, no GPU driver bound |
| Audio and USB | AK4558 stereo codec (44.1 kHz, period 128); USB-C gadget carries UAC2 audio + MIDI + NCM network |
| Radios | None (no Wi-Fi or Bluetooth enabled in board config) |
| SD card mount | Mounted by `edisksd` with `nodev,noexec,nosuid,nosymfollow` (binaries must run from RAM/tmpfs) |

## Communities

- [r/mpcsample](https://www.reddit.com/r/mpcsample/) - Dedicated subreddit for MPC Sample workflows, firmware updates, and custom OS releases.
- [r/mpcdev](https://www.reddit.com/r/mpcdev/) - Developer community for MPC Plugin SDK, Open MPC, and firmware research.
- [r/mpcusers](https://www.reddit.com/r/mpcusers/) - General Akai MPC community for sampling tips, kits, and hardware troubleshooting.

## Contributing

Contributions are welcome. Read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request so every new entry includes verified firmware compatibility, pricing/license status, and a working link.

## License

[![CC0](https://mirrors.creativecommons.org/presskit/buttons/88x31/svg/cc-zero.svg)](LICENSE)

To the extent possible under law, the contributors have waived all copyright and related or neighboring rights to this work. See [LICENSE](LICENSE).
