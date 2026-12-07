# Practical guide to using OSes and plugins on the MPC Sample

Feature tables tell you what exists, not how to make a beat with it. This guide is written for musicians sitting in front of a `1.4.0.8` MPC Sample who want to know which OS to boot, where samples go, what buttons to press, and how to get the best sound out of each plugin without running out of CPU.

## Which OS should I boot today?

If you run a multi-boot menu like [MP Selector](https://github.com/fomoPhil/mpselector) or [SampleBoot](https://github.com/pxcm/SampleBoot), pick the OS that fits the session you want:

- **Stock 1.4.0.8:** fastest for sketching ideas, quick chopping, live looping (auto-play after sequence-length recording), and resampling a pad through custom Knob FX.
- **SampQOL OS:** best if you already have muscle memory for the stock MPC Sample and do not want to relearn the UI, but you want 16 drum tracks, a real mixer with pad/track/submix inserts, sidechain (Mother Ducker), 128-slice chopping, stem separation, and 16 USB audio outputs into a DAW.
- **Melodee:** best when you want a full 16-track standalone groovebox. Every pad is its own track (drum kit, multisampled keygroup, VST2/VST3/CLAP/LV2 synth, MIDI out, or audio track), and it exports WAV mixdowns, stems, MIDI, or Ableton Live Sets.
- **RHYTHMER OS:** best when you want instant electronic grooves (jungle, techno, house, IDM) with zero sample hunting. It ships 69 synthesized drum kits, 24 synth/drum engines, an Acid bassline generator, and a live Break Engine for chopping and rolling loops.
- **MPC Simple:** best when you want a classic MPC workflow with HTDemucs/Spleeter stems, VST2/CLAP hosting, and MPC 2.0 project loading.

## Where each OS looks for samples and plugins

The single most common "nothing shows up" surprise is putting samples or plugins in the wrong OS's folder. Each OS keeps its own tree on the SD card:

| OS | Put your samples here | Put plugins here | Fast file transfer over USB-C |
| --- | --- | --- | --- |
| **Stock 1.4.0.8 / SampQOL** | `MPC-Sample/Samples/` | `VST2 Plugins/` (effects only) | `SHIFT + PAD 16` -> **SD Card Access** |
| **Melodee** | `Melodee/Samples/` | `Melodee/Plugins/` (synths, CLAP/VST3/LV2) and `VST2 Plugins/` | Open `http://melodee.local` while running |
| **RHYTHMER OS** | `Rhythmer/Samples/` (expansions in `Rhythmer/Samples/Expansions/`) | `Rhythmer/Plugins/` (bundled engines) | Open `http://rhythmer.local` while running, or `SHIFT + PAD 16` -> `B2 OPEN` -> **SD card access** |
| **MPC Simple** | `MPC-Sample/Samples/` or `MPC-Simple/` | `VST2 Plugins/` (with `plugin.json`) and `MPC-Simple/Plugins/` (`.clap`) | SD Card Access |

*Tip for Linux users:* in Melodee and RHYTHMER OS, uploading WAV/FLAC/MP3 files through `http://melodee.local` or `http://rhythmer.local` (or `http://192.168.155.1` if mDNS does not resolve) saves you from unmounting and re-entering SD Card Access every time you want to drop in a few loops.

---

## Getting the most out of each OS

### RHYTHMER OS

RHYTHMER does not bundle WAV samples or breakbeat recordings, which catches new users off guard when they open a Sample Kit and see empty folders. Its strength is that its 69 drum kits and 24 instruments are **synthesized plugins** already sitting in `Rhythmer/Plugins/`.

- **Play the 69 built-in drum kits right away (no WAVs needed):**
  1. Hold `PAD BANK` + tap a pad (for example Pad 1) to pick a track.
  2. On an empty track, choose **Plugin** -> **Rhythmer Kit** and push the encoder.
  3. Press `SAMPLE` and turn the encoder to flip through all 69 kits. You can also replace individual pads inside a kit without rebuilding the other 15.
  *(If a track is already a Sample Kit, change it via `MIXER` -> hold encoder -> `HERE` -> `TRACK SETUP` -> `TRACK TYPE` -> `Plugin`.)*
- **Generate an instant 303 bassline:** pick an empty track -> **Plugin** -> **Acid Engine**. Choose one of the 12 Hortator/Aphex voices, then open the Acid Generator to roll density, accent, slide, octave, and auto-mutation.
- **Chop and mangle your own breakbeat:**
  1. Drop a clean 1-, 2-, or 4-bar WAV loop into `Rhythmer/Samples/` (via `http://rhythmer.local` or SD Card Access).
  2. Pick an empty track -> **Plugin** -> **Break Engine**.
  3. In the browser, check **LOAD A** and set **`K1 LOAD BARS`** to match the loop's exact bar count (for example `2` for a 2-bar break) *before* pressing the encoder. If it plays at half or double speed, `K1 LOAD BARS` was off.
  4. Open **BRK PERF**: page 1 (`1 ROLLS / HOLD PADS`) gives held rolls, pitch bends, and live stretch; turn the encoder to page 2 (`2 CHOPS`) to play the 16 slices by hand. All performance moves can be recorded into the sequence.
- **Panic / rescue shortcuts:** press `SAMPLE` if you lose the sound page; press `STOP` twice within 400 ms if a note or effect sticks; reopen Break setup via `SEQ` -> `B1 PATTERNS` -> `SHIFT + B3 GEN` -> `BREAK GEN`.

### Melodee

Melodee turns the MPC Sample into a 16-track workstation with its own synth host, sampler, and song arranger.

- **Switch tracks fast from anywhere:** hold `PAD BANK` + tap pads 1 through 16.
- **Play synths in key without knowing piano:** load a synth on an empty track (**Plugin** -> pick a synth from `Melodee/Plugins/`), press `SAMPLE` to play pads, then hold `SAMPLE` to open **Keys** (`K1` = root note, `K2` = scale, `K3` = pad layout, `-`/`+` = octave). Press `SAMPLE` again for **PRESETS**; `K1` to `K3` give instant Filter, Echo, and Space macros on every plugin.
- **Beat the 4-core A55 CPU limit with Freeze and Auto Sampler:** the MPC Sample has four small Cortex-A55 cores, so stacking four heavy polysynths live will eventually crackle. Two built-in features solve this completely:
  - **Deep Freeze:** print a heavy synth track to audio and unload its plugin while keeping the sequence intact. Unfreeze whenever you want to edit notes again.
  - **Auto Sampler:** sample a heavy VST synth (or external MIDI hardware) into a lightweight MPC keygroup program on a new track, then delete the synth plugin.
- **Load sampled instruments:** Melodee streams SFZ, SoundFont (`.sf2`), DecentSampler (`.dspreset`), Logic EXS24, and MPC `.xpm`/`.xpn` expansions straight from the card on any **Keygroup** track.
- **Start in Basic mode if Full feels crowded:** Basic mode mirrors the stock MPC pages plus tracks, plugins, mixer, and Song. Hold the encoder on any screen for the context menu and shortcuts, or run the four built-in lessons (`LEARN` on Pad 16).
- **Clean exit back to MP Selector:** press Power -> **MPC APP** (saves and returns cleanly to Cover Flow).

### SampQOL OS

SampQOL enhances the stock app rather than replacing its feel, so every Akai shortcut still works.

- **Build a real drum mix on the device:** use the Mixer (`PAD FX`) to drop a 3-band kill EQ on each pad, route drums and bass to the 8 submixes, and use **Mother Ducker** to sidechain your sample chops or chords against the kick.
- **Track out stems to your Linux DAW in one pass:** enable 16 USB outputs in SampQOL so each track or submix lands on its own PipeWire/ALSA channel in Reaper, Bitwig, or Ardour.
- **Stack Knob FX and Insert FX on 1.4.0.8:** SampQOL lets you load your `/VST2 Plugins/` effects both as Knob FX and as mixer insert effects, then **Resample Pad** to bake the sound down when you want to free CPU.
- **Use Chop guard and Auto Key:** Chop guard asks before overwriting manual slice edits, and the Tuner detects a new sample's key automatically so basslines and 16-Level tuned chops lock together faster.

### Stock 1.4.0.8 (fast sketching + live looper)

Even with four custom OSes on the card, Stock 1.4.0.8 has a super tight workflow for quick sampling:

- **Live looper workflow:** record a sample to sequence length and 1.4.0.8 triggers playback automatically the moment recording finishes.
- **Effect stacking with Resample Pad:** stock firmware only gives you one active Knob FX per pad at a time, *unless* you resample. Dial in a transient shaper or filter, run **Resample Pad** to print it into the WAV, then load a saturator or tape plugin on the printed pad and resample again. You get multi-stage sound design with near-zero live CPU load.
- **Play melodies with 16-Level Tune Scale Modes:** pick a one-shot bass or synth stab and constrain all 16 pads to a musical scale instead of chromatic steps.
- **Watch Usage Monitor** (`SHIFT + PAD 8` -> MIDI Config) whenever testing a new third-party Knob FX plugin.

---

## Plugin cheat sheet: what each plugin is actually good for

### Knob FX effects (`VST2 Plugins/`, `-mpc-sdk.zip`)

These run in Stock 1.4.0.8, SampQOL 1.4.0.8, MPC Simple, and Melodee. Keep CPU light by resampling heavily processed pads once you like the tone.

| Plugin | What it does | Best musical uses |
| --- | --- | --- |
| **PotentialPunch** | Transient shaper (attack and sustain) | Make flat drum breaks snap harder, or pull sustain down to tighten muddy snares and hi-hats. |
| **PotentialHeat** | Soft clipper and bus saturator | Glue a drum bus together, add harmonic weight to 808s/kicks, or shave sharp peaks before sampling. |
| **PotentialPatina** | Vinyl/tape noise, wow, and flutter | Age clean synth recordings or digital piano chords so they sit like sampled records. |
| **PotentialGrit** | Seven switchable lo-fi pad colors (dust, hiss, wobble, crunch) | Quick per-pad texture; dial a different grit mode onto a chop, resample, and layer. |
| **PotentialWarp** | Tempo-locked mangler (16 patterns: half-time, tape stop, stutter) | End-of-bar transitions, half-time drops on melodies, or instant turnaround fills. |
| **VHS Vibes** | Worn VHS pitch wobble and tape saturation | Lo-fi hip-hop chords, hazy vocal chops, and detuned pad atmospheres. |
| **Overcast** | Mutable Instruments Clouds (Parasites firmware, 6 modes) | Turn a single snare hit or vocal snippet into a frozen ambient pad or grainy shimmer tail; print with Resample Pad and chop the tail. |
| **PlateauXXL** | Lush algorithmic reverb (Valley Audio / VCV Rack port) | Big spacious rooms and long ambient tails on synths, rimshots, and melodic chops. |
| **OTTmpc** | Multiband upward/downward compressor | Aggressive modern drum bus punch, bringing out room noise in breaks, or making quiet synth textures huge (keep depth moderate to avoid pumping). |

*Combo recipes to try with Resample Pad:*
- **Boom-bap drum bus:** `PotentialPunch` (boost attack) -> resample -> `PotentialHeat` (soft clip) -> resample -> light `PotentialPatina`.
- **Ambient texture generator:** hit one chord or vocal chop -> `Overcast` (high feedback/texture) or `PlateauXXL` (long decay) -> resample the wash -> load the printed WAV into a Keygroup or 16-Level Scale Mode.

### Synth instruments (`Melodee/Plugins/`)

Keep synth instruments inside `Melodee/Plugins/` (never inside `VST2 Plugins/`) so Stock 1.4.0.8 only scans effects.

| Plugin | Sound engine | Best musical uses |
| --- | --- | --- |
| **Melodee Poly** | Lightweight analog-style polysynth (dedicated MPC Sample build) | Workhorse pads, brassy chords, and warm leads with very low CPU usage. |
| **Melodee PD** | Phase distortion synth (CZ-style, dedicated MPC Sample build) | Glassy plucks, punchy resonant basses, and metallic 80s keys. |
| **Melodee Chip** | Chiptune voice (dedicated MPC Sample build) | Crisp arps, retro game leads, and gritty sub-layers. |
| **Dexed (DX7)** | 6-operator FM synthesizer | Iconic electric pianos, woody FM basses, bells, and sharp percussive plucks. |
| **OB-Xd** | Oberheim OB-X analog polysynth emulation | Wide detuned pads, lush synthwave chords, and fat filter-swept brass. |
| **Profit-08** | 8-voice two-layer analog polysynth | Stacked bass/pad splits, modern analog chords, and expressive leads. |
| **Clementine-XT** | 10-voice Microwave XT wavetable synth | Evolving digital pads, gritty wavetable basses, and sci-fi motion textures. |
| **8W8** | Analog-modeled TR-808 drum synth | Long tuned 808 subs, snappy claps, and crisp hats without hunting drum packs. |
| **OxZygen** | Cinematic multi-engine instrument (choirs, strings, brass, bells) | Dark film-score beds, dramatic intros, and layered orchestral stabs (deep-freeze after recording to save RAM/CPU). |
| **hdslave CLAP pack** | 11 native `aarch64` CLAP synths and filters (`TB-MPC-3-P-0`, `MoonBass`, `Cortex Filter`, `Reverie`, etc.) | Acid lines, heavy sub-basses, creative filtering, and dark experimental textures tailored to the MPC Sample screen. |

## Three habits that keep every session smooth

1. **Print or freeze early.** On 4 Cortex-A55 cores, resampling a finished pad (Stock/SampQOL) or using Deep Freeze / Auto Sampler (Melodee) turns a 35% CPU synth chain into 1% audio streaming.
2. **Keep one clean folder for your favorite drum breaks and one-shots.** Drop WAV loops into both `MPC-Sample/Samples/` and `Rhythmer/Samples/` (or `Melodee/Samples/`) so whichever OS you boot in Cover Flow has your go-to sounds immediately.
3. **Save and shut down cleanly.** Always save inside the OS and power off via the power button -> **Yes** rather than pulling USB power, especially after changing Developer Mode or saving new projects to exFAT.
