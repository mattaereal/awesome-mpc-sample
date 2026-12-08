# Rhythm Slicer v1.1.0 (Knob FX for Akai MPC Sample 1.4.0.8)

BPM-synced rhythmic slicer, trance gate, and progressive `1/8 -> 1/16 -> 1/32 -> 1/64 -> 1/128` stutter riser with alternating Left/Right stereo auto-pan and a resonant state-variable filter envelope. Keeps your live audio moving forward while turning chords, vocals, synth pads, or loops into bouncing stereo grooves.

## 6-knob layout

| Knob | Normal | With `SHIFT` |
| --- | --- | --- |
| **K1** | **Pattern** (14 grooves: **Progressive** 2-bar `1/8 -> 1/128` default, **Prog 4-Bar** `1/4 -> 1/128`, Trance Gate, 1/8, 1/16, 1/32, 1/64, 1/8T, House Pump, UKG Skip, Tresillo, Broken Beat, Swell Pump, Auto-Pan) | **Pan** (0% center to 100% alternating L/R stereo bounce) |
| **K2** | **Cutoff** (120 Hz to 18 kHz resonant low-pass filter) | **Shape** (10% crisp plucks to 100% smooth swells) |
| **K3** | **Depth** (0% dry original to 100% full effect) | **Reso** (0% to 100% filter resonance + rhythmic filter-envelope snap) |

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
