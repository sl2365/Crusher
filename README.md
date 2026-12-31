# Crusher

<div align="center">

[![Release](https://img.shields.io/github/v/release/sl2365/Crusher?style=for-the-badge-square&logo=github&logoColor=white&color=red)](https://github.com/sl2365/Crusher/releases/latest/download/Crusher.rar)
[![Release Date](https://img.shields.io/github/release-date/sl2365/Crusher?style=for-the-badge-square&logo=github&logoColor=white&color=yellow)](https://github.com/sl2365/Crusher/releases)
[![Latest Asset Downloads](https://img.shields.io/github/downloads/sl2365/Crusher/latest/Crusher.rar?style=for-the-badge-square&logo=github&logoColor=white&label=downloads-latest&displayAssetName=false&color=blue)](https://github.com/sl2365/Crusher/releases/latest)
[![Total Downloads](https://img.shields.io/github/downloads/sl2365/Crusher/total?style=for-the-badge-square&logo=github&logoColor=white&label=downloads-total&color=blue)](https://github.com/sl2365/Crusher/releases)

</div>

![Crusher](Resources/Crusher1.jpg)

![Crusher](Resources/Crusher2.jpg)

# Introduction

**Crusher** is a Windows x64 VST3 distortion plugin by Dead Channel Audio. It combines 25 selectable distortion algorithms, a seven-band graphical EQ, a switchable LP/BP/HP filter, the Hump compressor, three independent 32-step sequencers, a shared Gate and a global envelope follower. The original upstream MECH/TUBE signal path is selectable as **Hump**, with optional neutral-by-default enhancements.

Credits: Many thanks to Artvera for the logo and background graphics.

## Requirements

- Windows x64
- A 64-bit VST3 host
- A writable VST3 folder for portable settings, presets and sequences.

## Usage

**Quick navigation:** [Quick start](#quick-start) · [Signal flow](#signal-flow-and-panel-controls) · [Distortion types](#distortion-types) · [Sequencer and Gate](#sequencer-and-gate) · [Presets](#presets-and-storage) · [Interface](#interface-controls) · [Build](#build) · [Testing](#testing) · [Licence](#credits-and-licence)

### Quick start

1. Load Crusher as an audio effect in your DAW.
2. Select a distortion type and enable its amber power LED.
3. Start with moderate DRIVE (or MECH/TUBE for Hump), distortion OUTPUT at 0 dB and STEREO input mode.
4. Set MIX to 0% for equal dry/wet, or 100% to hear the processed signal alone.
5. Shape the sound with EQ, FILTER and COMP. Adjust OUT to match the listening level.
6. Open SEQ for rhythmic modulation, or select ENV for input-level-driven modulation.

### Signal flow and panel controls

The following diagram shows the main processing stages. EQ placement depends on PRE, EMPH or POST mode; Gate routing is described separately below.

```mermaid
flowchart TD
    A[Audio input] --> B[Pre EQ when selected]
    B --> C[Stereo or mono input mode]
    C --> D[Selected distortion]
    D --> E[Filter / model-specific stages]
    E --> F[Distortion OUTPUT]
    F --> G[Post EQ when selected]
    G --> H[Compressor]
    A --> I[Dry / wet MIX]
    H --> I
    I --> J[Master OUT]
```

The interface panels run from left to right: **DISTORTION → OUTPUT/MODE → EQ/ENV → FILTER → COMP → MIX/OUT**. The panel order is not necessarily the DSP order.


- **EQ / ENV:** Click the button text to switch views, or its amber LED to enable/bypass the processor. Both LEDs remain visible and independent.

  EQ offers seven bands and PRE, EMPH (emphasis with complementary post-EQ) and POST modes. Drag points for frequency/gain, scroll for Q, right-click for filter shape, or use RESET to neutralise all bands.
- **DISTORTION:** Select one of 25 types from the alphabetical menu. Its amber LED bypasses the selected distortion; knobs change contextually. Hump uses MECH and TUBE instead of DRIVE; Amp includes a CAB dropdown.
- **OUTPUT:** Shared **±12 dB distortion-wet level**, neutral at **0 dB**. It is *not* the final master OUT. It is processed after the Hump filter/TUBE stages (where used) and before the EQ's post stage and compressor. The knob can be dragged to a sequencer target.
- **STEREO/MONO:** Defaults to STEREO, preserving independent channels. MONO averages the input after pre-EQ and before distortion, which can change nonlinear response. Amp retains its previous mono behaviour. Models such as Comb can still produce stereo differences.
- **FILTER:** Shared resonant filtering after distortion, with CUT and RES, an amber power LED, and three miniature filter-response buttons between the knobs: **LP**, **BP**, **HP**. The highlighted icon is the selected filter mode. LP runs the original Hump low-pass and fat-limiter unchanged; BP and HP use newly modelled resonant biquads. The shape is host-automatable and saved. The selected mode applies to all 25 distortion models.
- **ENV:** The amber LED enables the stereo-linked input envelope follower. SENS (-24 to 24 dB) adjusts sensitivity, ATTACK (1–200 ms) and RELEASE (20–1500 ms) shape response, and DEPTH (-100 to 100%) scales or inverts modulation. The meter shows input level; the panel also shows the assignment count. The detector runs when ENV is enabled and has an assigned target or an active Env Played/Env Step sequencer clock.
- **ENV targets:** Right-click a knob or caption for **Set Env Target**, **Remove Env Target** or **Clear All Env Targets**. EQ points offer separate Gain and Freq assignments.

  Eight independent ENV targets are available without consuming sequencer slots. Positive DEPTH moves parameters towards their maximum; negative DEPTH towards their minimum. ENV combines with sequencer modulation without changing saved values.
- **COMP:** Original Hump compressor with COMP and PHAT, plus an amber power LED. PHAT is highlighted in yellow when enabled.
- **MIX / OUT:** The pre-existing final dry/wet MIX and master OUT remain unchanged. Output trim in the new shared panel changes only the wet effect path; final OUT changes the mixed signal.

### Distortion types

Choose a model from the distortion menu. Only the selected engine runs, apart from a brief outgoing crossfade when switching models. The shared OUTPUT and input MODE controls remain available for every model.

| Type | Contextual controls (shared OUTPUT and input MODE are in their own panel) |
|---|---|
| Amp | DRIVE, SOFT CLIP, TOP BOOST, BIAS; CAB dropdown with 16 modelled cabinet choices |
| Asym | DRIVE, BIAS, SKEW, SHAPE, TONE |
| Bumpy | DRIVE, RIPPLE, RATE, CONTOUR, BIAS, TONE |
| Cascade | DRIVE, STAGES, VARIATION / EMPH, BIAS, PUNCH |
| Codec | DRIVE, CODEC, RATE / TONE, BITS, DAMAGE |
| Comb | DRIVE, TIME, FEEDBACK, DAMP, SPREAD, TONE |
| Crackle | DRIVE, DENSITY, BURST, DECAY, GRIT, TONE |
| Diode Clip | DRIVE, DIODE, ENV / IN HP, OUT HP, OUT LP |
| Fresh | DRIVE, FREQ, EXCITE, AIR, SAT, TONE |
| Fuzz | DRIVE, GATE, BIAS, CLIP, BODY, TONE |
| Hard Clip | DRIVE, THRESH, BIAS, KNEE, FOLD, TONE |
| Hump | MECH, TUBE, BODY, BIAS, FOLD, TONE |
| Lightning | DRIVE, SPARK, REACT, CLIP, EDGE, TONE |
| Lo-Fi | DRIVE, RATE, BITS / CLIP, RECTIFY, NOISE |
| Noise | DRIVE, ATT, REL / DYN, TONE, WIDTH |
| Pixelated | DRIVE, RATE, BITS, DITHER, JITTER, TONE |
| Razor | DRIVE, EDGE, FREQ, RING, BITE, TONE |
| Rectify | DRIVE, WAVE, BIAS, CURVE, FOLD, TONE |
| Sampler | DRIVE, MODEL, RATE / BITS, COLOUR, PUNCH |
| Samurai | DRIVE, EDGE, GATE, BLADE, RING, TONE |
| Saturation | DRIVE, CURVE, BIAS, WARM, BODY, TONE |
| Soft Clip | DRIVE, THRESH, KNEE, BIAS, BODY, TONE |
| Stressed | DRIVE, PRESS, FOLD, TENSION, BIAS, TONE |
| Tube | DRIVE, BIAS, HEAT, SAG, BODY, TONE |
| Vocal | DRIVE, CHARACTER, PRESENCE / BODY, BITE, SMOOTH |

#### Detailed model guides

**Cascade:** Multi-stage saturation for drums, vocals and mixes. STAGES blends 1–16 stages; VARIATION morphs shaping curves; EMPH applies pre-distortion tilt; BIAS adds asymmetry (50% neutral); PUNCH restores attacks. DRIVE controls intensity/blend.

Start with DRIVE 35–60%, STAGES 35–55%, VARIATION 35–65% and PUNCH 65–85% for drums. Higher stage counts cost more CPU; extreme drive can alias.

**Noise:** Adds a dynamic noise layer derived from eight frequency bands of the input rather than adding constant hiss. Rhythmic transients excite short noise bursts; sustained sounds acquire a controllable textured background. The clean input remains present, DRIVE 0% is transparent and the generated noise fades to silence when the source stops.

| Control | Function |
|---|---|
| DRIVE | Level of the generated noise layer, 0–100%. |
| ATT | Attack, 0.2–100 ms. Short settings respond quickly to transients; long settings soften the entry. |
| REL | Release, 5–800 ms. Short settings produce tight rhythmic bursts; long settings produce sustained textures. |
| DYN | Compress or expand the noise envelope, -100% to 100%; 0% is neutral. |
| TONE | Dark-to-bright spectral tilt, -100% to 100%; 0% is neutral. |
| WIDTH | Stereo width of the added noise only, 0% mono to 100% independent stereo noise. |

For rhythmic drums, try DRIVE 35–65%, ATT 0.2–3 ms, REL 10–40 ms and DYN 25–60%. For sustained synths, try DRIVE 20–45%, ATT 10–40 ms, REL 100–300 ms and DYN -20% to -50%. Use shared MIX and OUTPUT to balance the processed result. All six controls support MIDI Learn and automation; the five Noise-specific controls are also individually assignable to SEQ and ENV alongside the shared DRIVE.

**Sampler:** Vintage converter-inspired processing with six morphing families: Warm, Punch, Dark, Groove, Pocket and Arcade. It models input loading, converter aperture, DAC mismatch and reconstruction without random noise or idle static.

RATE sets the clock (4 kHz to the lower of host rate or 48 kHz), BITS blends 4–16 bits, COLOUR adjusts loading/mismatch and PUNCH restores attacks. DRIVE blends wet and dry. Try Warm, 20 kHz, 12 bits, COLOUR 50% and PUNCH 60%. These are original approximations, not hardware-accurate emulations.

**Codec:** CODEC selects PCM (0–19%), mu-law (20–39%), A-law (40–59%), predictive speech-like quantisation (60–79%) or adaptive four-band spectral loss (80–100%).

RATE sets capture rate (host rate down to roughly 800 Hz), BITS sets 2–12 bits, DAMAGE adds frame faults and signal-dependent grain or spectral masking, and TONE adjusts brightness (50% neutral). DRIVE blends wet and dry. Noise fades with the input. These are original creative digital-degradation algorithms; they add no processing latency.

**Lo-Fi:** Independent RATE (host rate down to approximately 180 Hz), BITS (1–16), CLIP, RECTIFY and deterministic NOISE controls. DRIVE blends the complete chain.

Right-click RATE to set **PRE Anti-Alias** or **POST Anti-Alias** to OFF, 25%, 50%, 75% or 100%. PRE filters after CLIP/RECTIFY/NOISE but before rate reduction; POST filters the held/quantised signal. Both settings are saved and automatable. Select their sequencer targets from the slot dropdown or assign ENV targets from the RATE menu.

Diode Clip is an independently implemented, diode-inspired distortion: IN HP shapes the input before clipping, ENV changes the speed of the transient-following clipping threshold (a subtle effect on sustained sounds), DIODE changes the asymmetric transfer curve, and OUT HP / OUT LP shape the output. The five Diode Clip controls are automatable and draggable to sequencer targets.

Each existing model's original sound remains available at its neutral control settings. The Amp cabinet models use original filter/resonance responses rather than captured impulse responses. Hump's optional BODY/BIAS/TONE are neutral at 50%, FOLD at 0%; the upstream Mech/Tube DSP remains byte-for-byte unchanged.

#### Vocal distortion (vocals, drums and percussion)

**Vocal** is distortion type 22, with its own original multi-band saturation, three character regions and dynamic high-frequency taming. It is designed for voices, drum loops, snares and percussion. Select Vocal to show DRIVE / CHARACTER / PRESENCE on the top row and BODY / BITE / SMOOTH on the lower row. The existing shared OUTPUT control remains in the next panel.

- **DRIVE**: Blend frequency-selective saturation from a dry signal to the fully processed sound. At 0% the source is passed through without alteration by Vocal.
- **CHARACTER**: Move continuously from warm rounded saturation, through denser gritty waveshaping, to harder clipped transients.
- **BODY**: Cut or boost bass and low-mid weight (centred at 0 dB, approximately -15 to +15 dB). Away from centre, the low-band crossover expands from 220 Hz towards 600 Hz for better control of vocal warmth and drum body.
- **PRESENCE**: Cut or boost the upper-mid intelligibility and snare attack band. A post-distortion presence adjustment remains effective even with heavily saturated input.
- **BITE**: Sweep the upper-band transition from about 8.5 to 2.9 kHz while changing the processed edge blend, making consonants, snare snap and hi-hats more or less aggressive.
- **SMOOTH**: Darken and soften the processed top end using a progressively lower post-filter cutoff and stronger signal-dependent high-band attenuation; 0% is open, 100% is markedly smoother. It does not add noise and is not a gate.

**Practical settings:** Existing Vocal presets from earlier builds may sound different when BODY, PRESENCE, BITE or SMOOTH are away from centre. On a combined drum/vocal bus, begin with DRIVE around 25–50%, then use BODY for kick/voice weight, PRESENCE for snare/voice clarity, BITE for edge and SMOOTH for harsh cymbals/sibilance. Compare at matched loudness using the existing OUTPUT control.

All five Vocal controls are saved, automatable and available to SEQ and ENV. Extreme nonlinear settings can alias; use a suitable sample rate and adjust BITE/SMOOTH by ear.

### Sequencer and Gate

Crusher provides three independent modulation banks and one shared Gate.

| Feature | Capacity |
|---|---|
| Modulation banks | 3 |
| Steps per bank | 32 |
| Targets per bank | 16 |
| Total sequencer targets at once | 48 |
| Independent envelope follower targets | 8 |

#### Getting started with modulation

1. Open SEQ and select a bank. Enable its LED and the master LED.
2. Draw a pattern or choose a waveform.
3. Drag a parameter label or effect power LED into a target slot.
4. Set target Depth and Phase, then adjust timing and direction.
5. Enable another bank for independent movement if needed.

- **Three modulation banks:** Click SEQ text to expand/collapse the panel; the separate 8 px green master LED enables/disables all modulation banks. Select SEQ 1, SEQ 2 or SEQ 3 to edit it; their independent green LEDs are always accessible. All enabled banks play together. Init has master and SEQ 1 on, SEQ 2/3 off, and Sine selected in every bank. Each bank has 32 steps, independent timing, waveform, polarity, depth/offset and 16 target slots. The shared Gate runs independently.

- **Sequencer targets:** Each destination belongs to only one bank, even when disabled. Dropping it onto another bank prompts Keep or Move; Move preserves Depth, Phase and enabled state. Depth controls modulation amount; Phase offsets the pattern by 0–360° (360° equals zero). Randomisation excludes other banks’ assignments.
- **Shared dropdowns:** Dropdowns support guarded, stepped mouse-wheel selection.
- Hover a step to see its value in the information strip; drag or scroll to adjust it. Hold Shift for fine drag/scroll adjustments. Scroll up to move the bar edge up and down to move it down in every polarity mode. The Depth and Offset knobs have signed one-decimal values (exactly 0% at centre) and arcs starting at the centre. Hold Shift before starting a drag for fine adjustment; Shift+scroll also provides finer adjustment.
- **Sequencer DEPTH:** 0% restores the original pattern; -100% contracts it to neutral; 100% expands every step toward its full-scale endpoint before OFFSET. Bipolar steps retain their sign (exactly neutral steps expand positive). Both unipolar modes share the same magnitude behaviour. The original stored steps are not changed. OFFSET shifts the transformed pattern within its available range.
- **DIRECTION MODE:** Normal (default) runs continuously. Played restarts the chosen traversal when the first MIDI key is pressed and runs until the phrase ends. Step advances once per MIDI phrase/chord and holds the step until the next phrase. Env Played and Env Step use the existing enabled ENV detector, triggering at 50% and rearming at 45%; no ENV target assignment is required. ENV triggers are consumed in the next audio block.
- **DIRECTION:** Bounce, Forward, Once, Random and Reverse. Once plays the range once; in Normal it waits for MIDI note-on, and in Step/Env Step it holds the last step. HOST SYNC uses song position for Normal except Once, and tempo for the triggered modes. Previous Played presets/projects migrate to Forward + Played; the legacy automation index remains reserved.
- **Hard steps:** With sequencer ATT and REL both at zero, or in Step/Env Step, active destinations with nonzero target depth bypass ordinary parameter ramps. This allows abrupt modulation, including possible clicks. Nonzero ATT/REL in continuous modes, manual controls and effect-specific transitions retain their normal smoothing. Modulation is still evaluated per host block; Gate uses sample positions.

- Drag the name of a contextual control, the shared distortion OUTPUT label, or an existing supported parameter label to a target slot. The shared STEREO/MONO choice is host-automatable but is not a sequencer target.
- **Switch targets:** Drag the Distortion, Filter, Compressor, EQ or ENV ON/OFF LED, or the global Power/Bypass LED, directly into TARGETS. ANIM shows the effective sequenced state without changing the saved value. At target Depth of 50% or above the switch activates when the shaped sequence magnitude reaches 50%, in all three polarity modes; below 50% target Depth retains the saved state. For the global Bypass target, sequence magnitude below 50% turns Power off (bypassed), and 50% or above turns Power on (processing). The saved host Bypass parameter retains its original inverse meaning. The Envelope Follower can also drive the sequencer trigger modes without its own assignments; when ENV itself is sequenced, feedback into sequencer timing/shape uses the previous block.
- **EQ sequencer assignment:** Right-click any of the seven coloured EQ points. Select **Set Seq Target Gain** to modulate the point's **gain (up/down, dB)**, or **Set Seq Target Freq** to modulate its **frequency (left/right, Hz)**. Both directions can be assigned independently to the currently edited bank and use the same exclusive-target Add/Keep/Move workflow, including the normal Depth and Phase dials.

  If all 16 slots in that bank are occupied, free a slot in the sequencer first. The other right-click options still change the point's filter shape.
- When an assigned EQ point is sequenced, its displayed position and response curve animate without overwriting the saved EQ parameters. The EQ section must be switched on to hear the modulation; PRE/EMPH/POST, wheel-adjusted Q, RESET and manual point-dragging remain available, with Shift fine adjustment. EQ parameter modulation is evaluated once per audio block, with coefficient smoothing retained except for a band with a hard-step sequenced frequency or gain; extremely fast movement is limited by host buffer size.

#### Gate routing

| Mode | Signal affected |
|---|---|
| INPUT | Wet input |
| EFFECT | Processed wet signal before MIX |
| OUTPUT | Mixed output after MIX/OUT |
| OFF | No gating |

- **Gate Mode:** Select INPUT, EFFECT, OUTPUT or OFF using the compact orange radios. The shared 32-step Gate pattern runs from SEQ 1's RATE, HOST SYNC, START, LINK, END and DIRECTION, independently of master/bank modulation power. Those timing controls remain available whenever SEQ 1 or Gate is active. Gate OFF dims its row, arrows and controls but leaves Gate editing available. The four step modes are Off (closed), Short (10–60% of the step), Long (65–95%) and Rest (open).
- **Gate envelopes:** GT ATT and GT REL independently control the rise/fall time constants from 0–100 ms, in 0.1 ms increments, default 2 ms. At zero, both stages of the corresponding edge are bypassed for an instantaneous transition. The two-stage S-shaped smoothing uses separate route envelopes for INPUT (wet input), EFFECT (processed wet before MIX) and OUTPUT (mixed output after MIX/OUT). Route changes and OFF return outgoing gains to unity using GT ATT, instantly at zero. Very short pulses may overlap at longer times. Gate attack/release are shared host parameters and MIDI Learn/SEQ destinations, saved in presets, DAW state and user sequences.

### Presets and storage

- **Factory INIT:** On instance creation, Crusher creates `Crusher_Data/Presets/Default/INIT.crusherpreset` if missing, using the current factory parameter defaults (including all three Sine sequences and the Gate). Load **Default → INIT** in the normal preset browser to reset the sound; unlock MIX first if you want its factory value too. Existing INIT files are never automatically overwritten. Creation does not select a preset, change the current sound, or store MIDI Learn, zoom or theme settings. The portable data location must be writable.
- **Preset browser:** SAVE and SAVE AS ask for confirmation before overwriting an existing preset. Right-click a preset for Copy, Paste, separator and Delete. Delete requires confirmation and moves the file to the system Recycle Bin or Trash; it does not reset the current sound.

Crusher stores portable data in `Crusher_Data` beside the installed VST3. The folder is created when needed, not by the build script.

- Sound presets: `.crusherpreset`
- User sequences: `.crusherseq`
- Themes: `.xml`

#### File compatibility

Crusher accepts schemas 3 and 4 with valid product identity and known choices. Older or schema-less states restore recognised parameter values; unverified sequencer target assignments default to None rather than guessing the old catalogue. Missing parameters, missing or blank value attributes and missing or blank waveform metadata use factory defaults. Finite values are retained or clamped; obsolete parameters are ignored. Saved steps are retained.

Legacy duplicate targets retain the first bank/slot; current-schema conflicts, malformed values and unsupported files are rejected. Loading never modifies files; saving writes the current format.

Zoom and MIDI Learn remain instance-only; themes are separate. Newer DSP, Gate and target ownership may sound different from older builds. Host automation is not migrated.

Existing `.crusherseq` files retain their step values and gates. If gateAttack/gateRelease attributes are absent, current times are retained. Target choice indices 1–168 are retained; the six switch targets use choices 169–174. The separate ENV catalogue preserves choices 1–149 and appends the five Noise controls at 150–154.

### Interface controls

MIX displays -100% dry, 0% equal blend and 100% wet without changing stored values. Hold Shift for fine knob, EQ and target-depth adjustment. Bipolar knobs have a centre detent at their actual zero/neutral value during drag and scrolling; other knobs have no detents or endpoint snapping. Discrete choices retain their minimum step.

Mapped controls display engineering units (Hz/kHz, ms, Q, bits, multipliers or algorithm names). Codec/Lo-Fi RATE follows host sample rate; relative controls such as DRIVE, DAMAGE and Pixelated RATE retain percentages. Typed values accept the displayed units, including `kHz`.

- Middle-click a rotary or slider (including individual sequencer target Depth and Phase dials) to restore its factory Init value. Left-button double-click restores the current saved preset/state value, falling back to Init if unavailable. THEME is a GUI-only setting; both gestures restore 50%. On an EQ point, the gestures restore that band's frequency, gain, Q and shape together.

- Click the logo for **GUI Zoom** (75–300%), or drag to resize. Zoom belongs to the DAW instance, not the preset. **Set as Default** saves the current size for new instances in `Settings.ini`; ordinary resizing does not change it.

#### MIDI Learn

- Click the MIDI socket beside Randomise. Click a blue outlined control (yellow when armed), then move a MIDI CC controller. Its CC number appears on the outline. Right-click to remove a mapping; click the socket again to exit Learn. The host must route MIDI CCs to Crusher, including when the editor is closed.
- Learn supports visible attached parameter knobs, sliders, dropdowns, section power/bypass buttons, shared stereo/mono and filter-shape selectors, and sequencer controls, bank powers, WAVEFORM, USER and target Depth/Phase dials. Structural target assignments are not MIDI Learn or automatable parameters. UI-only buttons, sequencer grid cells, the multi-axis EQ graph and hidden context-menu-only parameters are not separate overlay targets.
- CCs 0–119 are supported across all MIDI channels; one CC maps to one parameter and one parameter to one CC. Assignment replaces an existing conflicting mapping. Mappings are saved in each plugin instance’s DAW project state, independently of sound presets. New instances start unassigned; loading a project restores only its own assignments. Projects saved before this change require MIDI Learn assignments to be made again. The former global `MidiLearn.ini` is no longer read or written.

- **Waveform MIDI Learn:** WAVEFORM selects from 14 shapes; USER selects naturally sorted sequence files. Empty lists do nothing and repeated selections do not reload patterns. Selection works with the editor closed and updates the display when reopened. A 7-bit CC addresses at most 128 choices.
- **STEPS / GATE MIDI nudges:** Learn either arrow using an absolute CC encoder. Each bank has its own STEPS mapping; GATE is shared. Learning (or the first CC after restoration) establishes a baseline without moving the pattern. Each subsequent CC unit rotates one cell with wraparound. Configure relative encoders for absolute output. Mouse arrows still move one cell.

### Theme and background artwork

- THEME is a single continuous artwork-to-gradient blend: **0%** fully shows the background artwork, **50%** blends artwork and gradient equally, and **100%** displays the gradient alone. Factory Right gradient top / colour bar is **#802B36**, Right gradient bottom is **#29080C**; the separate effect-accent/menu border remains #8e414b. Double-click or middle-click THEME to return to 50%. The bar is fully opaque at every knob position unless Hide Bar is ticked; the bar has no outline and blends naturally into the matching gradient top as THEME increases.
- Place **`background.png`** in `_Projects\Crusher\Resources` beside your existing `logo.png`, then rebuild using `- Build.bat`. If the PNG is absent, the existing `crusher_background.jpg` is still supported. Missing or invalid artwork uses the selected gradient at every knob position. The chosen image is embedded at build time; rebuild after changing it.
- The artwork appears **only in the coloured surround** behind the main effect controls and sequencer. The dark control panels remain opaque, and the gap between the two sections is never covered. One image coordinate system spans both sections; a roughly **910 × 470** pixel artwork suits the reference layout (other image sizes are scaled to the same fixed surround mapping).
- The development source ZIP deliberately excludes the entire `Resources` folder. Keep your own logo, background and screenshots in place. The required logo must be named `logo.png`; the background PNG or existing JPEG is optional.

#### Component theme editor

The gear beside the preset browser opens the zoom-scaled Theme Editor. Edit any of its 41 colour swatches with the picker or six-digit RGB hex value. Right-click to copy/paste colours; reset one role or all roles.

**Load** lists XML themes in `Themes` and subfolders. Rename older `.theme` files to `.xml` to list them. **Save** updates the associated file (with confirmation), or opens Save As; **Save As** chooses a new file. **Set as Default** writes `Crusher_Data/Settings/Theme.xml` as the explicit fallback default, with an AppData fallback for themes only.

Select **Right gradient top / colour bar** for **Hide Bar**. This hides only the bar, not the gradient or target rings. Hide Bar, the THEME knob position and all 41 component colours are saved together. Older themes default to showing the bar and 50% THEME; missing colour roles use factory defaults and obsolete centre-gradient roles are ignored. Reset all restores factory colours, 50% THEME and a visible bar.

All instances share the complete active theme. Loading or editing a theme updates all open instances and new instances; restarting the host restores the last-used theme from `Crusher_Data/Settings/ActiveTheme.xml` (or the AppData theme settings fallback). Effect presets and DAW projects cannot override it. Named theme files are independent and are only written by an explicit Save or Save As; the active theme snapshot is saved automatically. Each sequencer has a global theme colour; Gate cells follow Sequencer 1.

## Build

### Build requirements

- Visual Studio Community 2026 x64, shared CMake at `_Tools\cmake\_4.5.1` and JUCE 9.0.4 at `_Tools\JUCE\_9.0.4`.

### Building from source

1. Extract the `Crusher` folder into `_Projects` beside `_Tools`, giving `_Projects\Crusher`.
2. **Keep your own `Resources` folder.** This development source ZIP deliberately excludes Resources. Make sure `_Projects\Crusher\Resources\logo.png` exists. To test another logo, replace that PNG with the desired artwork using the same filename, then double-click `- Build.bat` again. The logo is embedded in the VST3 during the build; PNG transparency and aspect ratio are preserved. Screenshots, `background.png` and the legacy `crusher_background.jpg` fallback are optional at build time.
3. Double-click `_Projects\Crusher\- Build.bat`.
4. Check `Results.log` for PASS/FAIL. The compiled portable Windows VST3 binary is `_Projects\Crusher\dist\Crusher.vst3`; the script does not install the plugin.

### Technical details

- Project/output: `Crusher`, VST3 binary `Crusher.vst3`
- Version: `1.54.0`; manufacturer `sl23`; plugin code `cru1`; bundle ID `com.sl23.crusher`
- State root: `CrusherParameters`, schema version **4**
- Presets: `.crusherpreset`; sequences: `.crusherseq` (`CrusherSequence` state root)
- Portable data: **`Crusher_Data`** beside the installed VST3 when needed; the build does not create this directory.

## Testing

### DAW validation

1. Select Amp, leave OUTPUT at **0 dB** and mode at **STEREO**; verify the original stereo result. Set **MONO**, feed different material to left and right, and check that the distorted wet signal changes. Check the CAB selection remains Amp-only.
2. Change to Hump, set optional controls neutral, and confirm original MECH/TUBE, FILTER and COMP behaviour. The original filter/compressor source is not modified.
3. Switch between several distortion types and verify their contextual knobs appear without shifting; check no hidden model's DSP continues running outside the short crossfade.
4. Turn shared distortion OUTPUT up/down and confirm it changes wet level without moving the final MIX/OUT knob. Verify the sequencer can modulate shared OUTPUT.
5. Test all three banks, exclusive targets, Phase, host/free sync and ONCE. With SEQ off, test all Gate routes at 1, 2 and 100 ms and switch routes during playback.
6. Test model-specific targets and all 14 EQ targets. Assign EQ gain and frequency separately; enable EQ and confirm audible modulation and graph animation.
7. Check zoom at 75%, 100%, 150% and 200%, LEDs, dimming and preset browsing. Compare clean stereo audio with the earlier version using STEREO, OUTPUT 0 dB and otherwise identical settings.

8. Select Noise and test a kick, hi-hat and sustained synth. Confirm fast ATT/REL produces rhythmic noise bursts, long REL produces a fading texture, WIDTH changes only the noise, and DRIVE 0% returns the unmodified input at the Noise stage. Verify all five model-specific controls save, restore and modulate normally.

**Development status:** Source checks and standalone DSP compilation do not replace full Windows JUCE/VST3 compilation, DAW listening and actual CPU benchmarking. Send `Results.log` if the build fails.

## Credits and licence

Crusher is a free, open-source Windows VST3 plugin from **Dead Channel Audio** (`sl23`).

- **HumpCrusher:** The Mech and Tube waveshapers, resonant low-pass filter, compressor and supporting DSP utilities originate from the [HumpCrusher project by elDoof and its contributors](https://github.com/elDoof/HumpCrusher). This code is licensed under the **GNU Affero General Public License version 3 (AGPLv3)**. Crusher incorporates these components in a different plugin engine and signal chain; changes were made for the Crusher integration on **20 November 2026**. Copyright notices and upstream attribution must be preserved.
- **Template / original Crusher development:** The interface framework, preset workflow, 32-step sequencer and 17 distortion types derive from the supplied Afterglow/Dusk template, developed as part of the Dead Channel Audio plugin projects.
- **Artwork:** Thanks to **Artvera** for the original logo artwork where used. Before public release, ensure permission to redistribute any third-party artwork included in your `Resources` folder.
- **JUCE:** The plugin uses the [JUCE framework](https://juce.com/), supplied separately as a build dependency. Respect JUCE's applicable licence conditions when distributing the plugin.

**Crusher's combined source and binary are intended for distribution under GNU AGPLv3.** The full licence text is in the root `LICENSE` file; `LICENSE-HumpCrusher-AGPL-3.0.txt` retains an additional copy for clarity about the upstream DSP. Crusher is provided **without warranty**, to the extent permitted by applicable law. Users may study, modify and redistribute AGPL-covered code under that licence, including commercially.

### Public GitHub release checklist

1. Publish the **matching complete source code for each released VST3 binary**, together with build scripts and any required distributable assets. The development ZIP omits `Resources` deliberately; a public source release must provide the build-required assets or suitably licensed replacements.
2. Include `LICENSE`, retain all original copyright and licence notices, and identify modifications and their dates. Keep the HumpCrusher credits and original project link above.
3. Make the source easy to locate alongside the downloadable plugin; label the source and VST3 with the **same version/release tag**. Do not add restrictions that conflict with AGPLv3.
4. Verify any other incorporated code or graphics can be redistributed on these terms, including JUCE and the logo. Review whether the plugin GUI needs an accessible **legal notices/source** entry under AGPLv3 section 5(d) before release; the present documentation update does not add a GUI control.
5. Keep release notes and change history in [`Changelog.md`](Changelog.md), not in this README. The README is for installation, operation, build instructions, attribution and licensing information.

Crusher is an independent plugin.
