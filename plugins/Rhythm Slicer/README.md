# Rhythm Slicer v2.0.0 (Knob FX for Akai MPC Sample 1.4.0.8)

Automated rhythmic slicer for turning sustained vocals, Rhodes chords, synth pads, or loops into bouncing stereo grooves while the live audio keeps moving forward. Features a continuous live **Speed** knob (with a hands-free 2-bar `1/8 -> 1/128` Auto-Prog riser at max), resonant state-variable **Cutoff** & **Reso** filter envelope, 6 stereo **Pan Modes** (including `Random`), and a built-in tempo-synced **Space** stereo ping-pong echo + diffused reverb wash.

## Quick install (no compiling needed)

1. Download **`rhythm-slicer-2.0.0-mpc.zip`** from the [Rhythm Slicer v2.0.0 release](https://github.com/mattaereal/awesome-mpc-sample/releases/tag/rhythm-slicer-v2.0.0) and unzip it.
2. Copy the `mattaereal - VST - Rhythm Slicer` folder into `VST2 Plugins/` at the top level of your MPC Sample microSD card.
3. Safely eject, reboot the MPC Sample (with **Dev Enhancements (Beta)** -> **Custom Plug-In Support** on), and pick **Rhythm Slicer** at the bottom of Knob FX.

## 6-knob layout

| Knob | Normal (live performance) | With `SHIFT` (vibe & sculpting) |
| --- | --- | --- |
| **K1** | **Speed** (`0%` off/bypass, `1%..97%` smooth `1 Hz..36 Hz` slice rate, `98%..100%` hands-free 2-bar `1/8 -> 1/128` Auto-Prog riser) | **Pan Mode** (`Auto L/R`, `Random`, `Wave`, `Center`, `Left`, `Right`) |
| **K2** | **Cutoff** (`120 Hz` dark underwater to `18 kHz` wide open resonant low-pass) | **Reso** (`0%` smooth filter to `100%` resonant filter-envelope pluck on every slice) |
| **K3** | **Space** (`0%` tight dry chops to `100%` tempo-synced stereo ping-pong echo + lush diffuse reverb cloud) | **Shape** (`15%` razor-sharp choppy stabs to `100%` smooth breathing swells) |

## Build and install on Linux

```bash
# 1. Clone Akai's official MPC Plugin Builder SDK (if you do not have it yet)
git clone https://github.com/inmusic-software/mpc-plugin-builder-sdk.git

# 2. Copy this plugin into the SDK and build (downloads pinned Zig automatically on first run)
cp -r "plugins/Rhythm Slicer" mpc-plugin-builder-sdk/plugins/
cd mpc-plugin-builder-sdk
python3 tools/build.py "plugins/Rhythm Slicer" --no-ui

# 3. Optional: run the SDK audio stress test
.sdk-tools/host_sim "plugins/Rhythm Slicer/build/native/rhythm-slicer.so" test --playing

# 4. Copy the built folder onto your MPC Sample SD card (mounted via SD Card Access)
cp -r "plugins/Rhythm Slicer/build/mattaereal - VST - Rhythm Slicer" "/mnt/VST2 Plugins/"
sync && sudo umount /mnt
```

Exit **SD Card Access**, reboot the MPC Sample, and select **Rhythm Slicer** at the bottom of the Knob FX list.
