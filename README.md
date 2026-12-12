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

**Crusher** is a Windows x64 VST3 distortion plugin by Dead Channel Audio. It combines 24 selectable distortion algorithms, a seven-band graphical EQ, a switchable LP/BP/HP filter, the Hump compressor, a 32-step sequencer and a global envelope follower. The original HumpCrusher MECH/TUBE signal path is selectable as **Hump**, with optional neutral-by-default enhancements.

## Signal flow and panel controls

The interface panels run from left to right: **DISTORTION → OUTPUT/MODE → EQ → FILTER → COMP → MIX/OUT**. The OUTPUT/MODE panel is the same 66-pixel width as FILTER, COMP and MIX/OUT. All six top-level effect panels retain uniform 6-pixel gaps (matching the sequencer panel divider). The DISTORTION panel is 264 pixels wide and the EQ panel is 332 pixels wide. MIX/OUT remains in its original position.

- **EQ / ENV:** Switch the enlarged centre panel between **EQ** and **ENV**. Each EQ/ENV selector contains its own amber power LED: click the small LED to enable or bypass that processor, or click the muted-red-highlighted button text to switch views. Both LEDs stay visible in either view; changing views never changes either processor's on/off state. In EQ view, use the shared seven-band graphical EQ with PRE, EMPH (emphasis plus complementary post-EQ) and POST modes. Seven draggable points span low bass to high treble. Toggle its amber LED to bypass. Drag points to set frequency and gain; use the mouse wheel to adjust bandwidth/Q, right-click for filter shape, and use RESET to restore all seven bands to neutral settings.
- **DISTORTION:** Select one of 24 types from the alphabetical menu. Its amber LED bypasses the selected distortion; knobs change contextually. Six-knob types use an evenly spaced **3 × 2** grid (81-pixel columns), with the first lower-row control below DRIVE; Hump places TONE below its first control, MECH. Asym uses five knobs, with TONE below DRIVE. Amp uses DRIVE, SOFT CLIP and TOP BOOST above its smaller CAB dropdown and BIAS. The CAB dropdown is **120 × 20 pixels**, with the same proportions as before and the same height as the sequencer dropdowns.
- **OUTPUT:** Shared **±12 dB distortion-wet level**, neutral at **0 dB**. It is *not* the final master OUT. It is processed after the Hump filter/TUBE stages (where used) and before the EQ's post stage and compressor. The knob can be dragged to a sequencer target.
- **STEREO/MONO:** Shared *pre-distortion input* selector, default **STEREO**. STEREO keeps the original independent left/right inputs. MONO averages the two input channels before the selected distortion (after any pre-EQ). This can change the distortion character because nonlinear waveshaping reacts differently to the sum. For Amp, MONO retains the pre-distortion summing behaviour of the previous Amp selector. Mono input does **not** promise identical stereo output: effects with internal stereo offsets or independent state, notably Comb, may generate differences later in the path.
- **FILTER:** Shared resonant filtering after distortion, with CUT and RES, an amber power LED, and three miniature filter-response buttons between the knobs: **LP**, **BP**, **HP**. The highlighted icon is the selected filter mode. LP runs the original Hump low-pass and fat-limiter unchanged; BP and HP use newly modelled resonant biquads. The shape is host-automatable and saved. The selected mode applies to all 24 distortion models.
- **ENV:** In ENV view, its own amber power LED enables the global incoming-audio envelope follower. **SENS** (-24..+24 dB) sets detector sensitivity, **ATTACK** (1..200 ms) sets its rise time, **RELEASE** (20..1500 ms) sets its fall time and **DEPTH** (-100..+100%) scales or inverts modulation. A live meter shows detected level and the panel shows the assignment count. The follower measures stereo-linked pre-distortion input level, so it responds to signal dynamics, not pitch. It is available with any distortion type, and its detector runs only when enabled and at least one target is assigned.
- **ENV target assignments:** Right-click any distortion/effect knob or its caption and choose **Set Env Target**. Use **Remove Env Target** or **Clear All Env Targets** to undo assignments. Up to **eight independent ENV targets** are supported; they do **not** consume the sequencer's 16 target slots. In EQ view, right-click a graph point and use **Set Env Target Gain** and **Set Env Target Freq** (or their Remove options). Frequency and gain use different slots. The follower shifts each parameter from its current setting towards the top of its range for positive DEPTH, or towards the bottom for negative DEPTH. It combines with sequencer modulation without overwriting the saved parameter values. Both EQ/ENV view and icon selection are independent of the distortion type.
- **COMP:** Original HumpCrusher compressor with COMP and PHAT, plus an amber power LED. PHAT now matches the filter-selector artwork: yellow text, outline and translucent yellow fill when enabled. Its DSP is unchanged.
- **MIX / OUT:** The pre-existing final dry/wet MIX and master OUT remain unchanged. Output trim in the new shared panel changes only the wet effect path; final OUT changes the mixed signal.

At **STEREO** and **distortion OUTPUT 0 dB**, the new signal path preserves the previous processing response at otherwise unchanged settings. The individual distortion-type OUTPUT knobs/parameters have been removed; the model DSP's neutral unity-gain paths are retained internally for accurate neutral sound. All other model-specific control defaults remain unchanged.

## Distortion types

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
| Lo-Fi | DRIVE, RATE, BITS / CLIP, RECTIFY, NOISE |
| Fresh | DRIVE, FREQ, EXCITE, AIR, SAT, TONE |
| Fuzz | DRIVE, GATE, BIAS, CLIP, BODY, TONE |
| Hard Clip | DRIVE, THRESH, BIAS, KNEE, FOLD, TONE |
| Hump | MECH, TUBE, BODY, BIAS, FOLD, TONE |
| Lightning | DRIVE, SPARK, REACT, CLIP, EDGE, TONE |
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

**Cascade:** An original multi-stage saturation model, designed for drum loops, vocals and full-mix coloration. **STAGES** continuously blends from 1 to 16 cascaded shaping stages (shown as stage counts); **VARIATION** morphs combinations of soft, rounded and clipped transfer curves; **EMPH** applies a pre-distortion spectral tilt; **BIAS** introduces asymmetric harmonics (50% neutral); **PUNCH** restores dry attacks to preserve transients. The shared **DRIVE** adjusts saturation intensity and wet blend; OUTPUT controls final effect gain in dB. A small post-stage low-pass and DC blocker are built into the model. No noise generator or external DSP libraries are used. Cascade processes only when active or during the outgoing model crossfade, and costs more CPU with higher STAGES settings; aliasing at extreme drive is not eliminated by oversampling. The five parameters are saved, host-automatable and assignable to the existing sequencer or ENV follower, using appended target IDs **140–144**. All prior model IDs, targets and DSP remain unchanged. Start with DRIVE 35–60%, STAGES 35–55%, VARIATION 35–65% and PUNCH 65–85% for drums. This is not an exact Voxengo PowerShaper implementation.

**Sampler:** Original vintage converter modelling, with six continuously morphing families (Warm, Punch, Dark, Groove, Pocket, Arcade; readout shows nearest family). Unlike Lo-Fi, Sampler models analogue input headroom/loading, converter aperture, deterministic code-dependent DAC ladder mismatch and converter-dependent reconstruction. RATE shows the converter clock (4 kHz to the lesser of host rate or 48 kHz); BITS continuously blends 4–16 bits; COLOUR changes analogue loading and mismatch; PUNCH restores attacks. DRIVE is wet blend; shared OUTPUT adjusts gain. No random noise or idle static. Start with MODEL Warm, RATE around 20 kHz, BITS 12, COLOUR 50%, PUNCH 60%. Models are original approximations, not hardware-accurate emulations. Targets 145–149 are appended for sequencer/ENV.

**Codec:** A dedicated original digital-codec-inspired model using five algorithms selected by the **CODEC** dial: PCM (0-19%), mu-law (20-39%), A-law (40-59%), predictive speech-like quantisation (60-79%), and adaptive four-band spectral-loss processing (80-100%). **RATE** sets capture rate (host rate down to roughly 800 Hz); **BITS** sets 2-12 encoded bits; **DAMAGE** adds frame faults and signal-dependent digital grain, and increases spectral masking/noise fill in the spectral mode. Generated noise fades to silence when the incoming audio ends, rather than continuing as static. **TONE** darkens or brightens, and is neutral at 50%. Shared **DRIVE** blends processed and clean audio. The five new controls are saved, host-automatable, and can be assigned to the 32-step sequencer or global ENV follower using target IDs 130-134. Existing distortion type IDs 1-20, target IDs 1-129, 16 sequencer target slots and eight ENV slots remain unchanged. Codec is a creative approximation, not a binary-equivalent MP3, AAC, GSM or ToneBoosters algorithm. No new external libraries or latency are introduced.

**Lo-Fi:** A dedicated combined processor, separate from Pixelated, with independent RATE (host rate to approximately 180 Hz capture), BITS (true 1–16-bit quantisation), CLIP (hard saturation), RECTIFY (polarity-to-full-wave morph), and NOISE (deterministic degradation). DRIVE controls the blend of the complete Lo-Fi processing chain. Its optional two-stage **PRE** and **POST anti-alias filters** are independently adjustable: while Lo-Fi is selected, **right-click RATE** and choose **PRE Anti-Alias** or **POST Anti-Alias**, then OFF, 25%, 50%, 75% or 100%. PRE filtering acts after CLIP/RECTIFY/NOISE but before sample-rate reduction, and POST filters the held/quantised result. Both AA settings are saved and host-automatable (0–100%). Their two sequencer targets can be selected in the target-slot dropdown; the RATE right-click menu also allows assigning/removing either AA parameter as a global ENV target. Lo-Fi's main five knobs are saved, automated and draggable to the sequencer. The new target choices are 123–129, appended after the 14 EQ targets; the 32 steps, 16 sequencer target slots and eight ENV slots are unchanged. This is an original effect, not an AIR algorithm or a measured recreation.

Diode Clip is an independently implemented, diode-inspired distortion: IN HP shapes the input before clipping, ENV changes the speed of the transient-following clipping threshold (a subtle effect on sustained sounds), DIODE changes the asymmetric transfer curve, and OUT HP / OUT LP shape the output. These are not AIR Music Technology algorithms or modelled copies. The five Diode Clip controls are automatable and draggable to sequencer targets.

Each existing model's original sound remains available at its neutral control settings. The independently developed Amp cabinet models use original filter/resonance responses, not AIR proprietary code or impulse responses. Hump's optional BODY/BIAS/TONE are neutral at 50%, FOLD at 0%; the upstream Mech/Tube DSP remains byte-for-byte unchanged.


## Vocal distortion (vocals, drums and percussion)

**Vocal** is distortion type 22, with its own original multi-band saturation, three character regions and dynamic high-frequency taming. It is designed for voices, drum loops, snares and percussion. Select Vocal to show DRIVE / CHARACTER / PRESENCE on the top row and BODY / BITE / SMOOTH on the lower row. The existing shared OUTPUT control remains in the next panel.

- **DRIVE**: Blend frequency-selective saturation from a dry signal to the fully processed sound. At 0% the source is passed through without alteration by Vocal.
- **CHARACTER**: Move continuously from warm rounded saturation, through denser gritty waveshaping, to harder clipped transients.
- **BODY**: Cut or boost bass and low-mid weight (centred at 0 dB, approximately -15 to +15 dB). Away from centre, the low-band crossover expands from 220 Hz towards 600 Hz for better control of vocal warmth and drum body.
- **PRESENCE**: Cut or boost the upper-mid intelligibility and snare attack band. A post-distortion presence adjustment remains effective even with heavily saturated input.
- **BITE**: Sweep the upper-band transition from about 8.5 to 2.9 kHz while changing the processed edge blend, making consonants, snare snap and hi-hats more or less aggressive.
- **SMOOTH**: Darken and soften the processed top end using a progressively lower post-filter cutoff and stronger signal-dependent high-band attenuation; 0% is open, 100% is markedly smoother. It does not add noise and is not a gate.

**v1.43.4 control rebalancing:** At 50% for BODY, PRESENCE, BITE and SMOOTH, the v1.43.3 tonal engine is unchanged for any CHARACTER/DRIVE setting. Moving those controls away from 50% has a stronger effect than before, so existing Vocal presets that use non-centre settings can sound different. On a combined drum/vocal bus, begin with DRIVE around 25–50%, then use BODY for kick/voice weight, PRESENCE for snare/voice clarity, BITE for edge and SMOOTH for harsh cymbals/sibilance. Compare at matched loudness using the existing OUTPUT control.

All five new controls are saved, automated and available to the existing sequencer and ENV target menus (choices 135–139). Existing preset IDs, earlier distortion types and target choices are unchanged. This is **not** an AIR Music Technology algorithm or a reproduction of proprietary DSP. At very high settings, nonlinear harmonics can still alias: use a suitable source sample rate and adjust BITE/SMOOTH by ear.

## THEME and optional background artwork

- THEME is bipolar: **0%** shows the background graphic, **50%** shows the centre gradient, and **100%** shows the right gradient. Both gradients have independently editable endpoints. The horizontal colour strip uses the right-gradient top colour, fully opaque at 50% and fading towards either endpoint. Menu borders use the separate effect-accent colour (factory muted red #8e414b). Double-click THEME to return to 50%.
- To use custom artwork, place a JPEG named **`crusher_background.jpg`** in `_Projects\Crusher\Resources` beside your existing `logo.png`, then rebuild by double-clicking `- Build.bat`. The image is optional; if missing, the plugin still builds and the left half of THEME uses the centre gradient. The selected image is embedded into the VST3 at build time, so changing the JPG requires another build.
- The artwork appears **only in the coloured surround** behind the main effect controls and sequencer. The dark control panels remain opaque, and the gap between the two sections is never covered. One image coordinate system spans both sections; a roughly **910 × 470** pixel artwork suits the reference layout (other image sizes are proportionally cropped to fill).
- The development source ZIP deliberately excludes the entire `Resources` folder. Keep your own logo, background and screenshots in place. The required logo must be named `logo.png`; the background JPEG is optional.

### Component theme editor

The gear next to the preset browser opens the Template v0.1.41 floating theme editor, scaled with the main GUI zoom. Select a component swatch, edit its colour using the picker or click the native hex preview and type/paste a six-digit RGB value (`RRGGBB` or `#RRGGBB`), copy/paste colours with the right-click menu, or reset a colour or all colours. **Load** displays XML themes recursively from `Themes`, with subfolders shown as submenus. **Save** confirms saving the associated theme, or opens Save As if none is associated. **Save As** chooses a new `.xml` file and confirms overwrites. Existing shareable `.theme` files use the same XML content; rename them to `.xml` to display them in Load. Set as Default writes `Crusher_Data/Settings/Theme.xml` for new instances. A writable AppData settings folder is used as a theme-only fallback. The 40-role palette uses the same strict schema; all roles must be present. The live palette survives editor closure but is independent of DAW state and effect presets. THEME blends the artwork, centre gradient and right gradient; the right gradient top also controls the colour bar and target depth rings/arcs. HUE/SAT/LUM remain independent, including their resets and colour lock, and are not MIDI Learn targets.

## Control resets and MIDI Learn

- Middle-click a rotary or slider (including individual sequencer target depths) to restore its factory Init value. Left-button double-click restores the current saved preset/state value, falling back to Init if unavailable. THEME is a GUI-only setting; both gestures restore 50%. On an EQ point, the gestures restore that band's frequency, gain, Q and shape together.
- Click the vector MIDI socket button immediately left of Randomise to show MIDI Learn. The cursor remains an arrow outside Learn targets and changes to a pointing hand inside the outlined circles, boxes or assigned CC badges. Click a blue outlined control and move a MIDI CC controller; the armed outline is yellow and the assigned CC number appears on a bottom-centred blue badge. Right-click an outlined control to remove its assignment. Click the MIDI button again to leave Learn mode. MIDI CC assignments continue working with the interface closed; the host must route MIDI CCs into Crusher.
- Learn supports visible attached parameter knobs, sliders, dropdowns, section power/bypass buttons, shared stereo/mono and filter-shape selectors, and sequencer controls, WAVEFORM, USER and target depths. UI-only buttons, sequencer grid cells, the multi-axis EQ graph and hidden context-menu-only parameters are not separate overlay targets.
- CCs 0–119 are supported across all MIDI channels; one CC maps to one parameter and one parameter to one CC. Assignment replaces an existing conflicting mapping. Mappings are saved in each plugin instance’s DAW project state, independently of sound presets. New instances start unassigned; loading a project restores only its own assignments. Projects saved before this change require MIDI Learn assignments to be made again. The former global `MidiLearn.ini` is no longer read or written.
- Click the logo to toggle the **GUI Zoom** menu (75–300%). The heading shows the current percentage, including intermediate drag-resize values; a tick marks a matching listed size. The hand cursor marks the logo’s clickable area. Click outside the menu to dismiss it. Zoom is saved with the DAW instance, independently of effect presets. Choose **Set as Default** below the zoom choices to store the current size for new instances in `Settings.ini`; ordinary resizing and zoom selection do not change that default. Preset, MIDI Learn, SEQ and Start/End Link use the common theme-configurable active styling.

## Sequencer and presets

- **Colour lock:** The padlock to the right of LUM saves the current HUE, SAT and LUM values as the default in `Crusher_Data/Settings/SequencerColour.xml`. Yellow means the default is locked and overrides colours when loading effect presets. Click a yellow lock to unlock; grey allows presets to supply their own colours. Adjusting away from the default extinguishes the lock; returning to the default lights it again. Click a grey lock to save the current colour as the new default. DAW state retains the actual colour and explicit unlock state. New instances read the stored default; other existing instances retain their loaded default until recreated or explicitly changed.
- **Waveform MIDI Learn:** WAVEFORM and USER have rectangular Learn outlines and bottom-centred CC badges. Incoming CC values select from the 14 built-in waves or the naturally sorted user sequence files. Empty USER lists do nothing; the file list is refreshed when required by MIDI selection. Repeated selections do not reload the pattern. Actions run on the processor's message-thread timer, including with the editor closed. Dropdown text and step graph update when the editor is visible. One 7-bit CC can address at most 128 distinct selections. The shared stepped mouse-wheel behaviour is retained.
- **STEPS / GATE MIDI nudges:** In MIDI Learn, select either arrow of the STEPS or GATE pair and turn an absolute CC encoder or knob. Each pair shares one independent assignment. Learning establishes the starting position without moving the pattern; each subsequent CC unit rotates its 32 cells by one position, wrapping around the ends. The first received CC position establishes the baseline for a restored mapping. Assignments work with the editor closed; relative/endless 1/127 encoders must be configured to send absolute positions. Mouse arrows continue to move one cell.
- **Preset browser:** SAVE and SAVE AS ask for confirmation before overwriting an existing preset. Right-click a preset for Copy, Paste, separator and Delete. Delete requires confirmation and moves the file to the system Recycle Bin or Trash; it does not reset the current sound.
- **Gate Mode:** Select INPUT, EFFECT, OUTPUT or OFF directly with the four compact radio buttons. They share the original Gate Mode parameter and MIDI Learn assignment. HOST SYNC, ANIMATE and polarity LEDs are 8 px, while ON remains 10 px.
- **Sequencer targets:** The depth ring and amount arc use the same right-gradient top colour as the THEME colour bar. LED-label and Amp radio hit areas end at the visible LED/text span.

- Expand/collapse the 32-step sequencer by clicking SEQ text. Its green LED (also the panel ON LED) independently toggles sequencer processing, including when collapsed. HOST SYNC is orange. Both ON controls share the same MIDI Learn assignment. It retains 16 modulated parameter-target slots, drag-to-target assignment, Gate controls and host-sync options.
- Hover a step to see its value in the information strip; drag or scroll to adjust it. Hold Shift for fine drag/scroll adjustments. Scroll up to move the bar edge up and down to move it down in every polarity mode. The Depth and Offset knobs have signed one-decimal values (exactly 0% at centre) and arcs starting at the centre. Hold Shift before starting a drag for fine adjustment; Shift+scroll also provides finer adjustment.
- **Sequencer DEPTH:** 0% restores the original pattern; -100% contracts it to neutral; 100% expands every step toward its full-scale endpoint before OFFSET. Bipolar steps retain their sign (exactly neutral steps expand positive). Both unipolar modes share the same magnitude behaviour. The original stored steps are not changed. OFFSET shifts the transformed pattern within its available range.
- DIRECTION is alphabetically arranged. ONCE waits for a host-delivered MIDI note-on, plays the selected Start/End range once, then returns modulation to the unsequenced values and opens the gate. A subsequent note retriggers it. Like the Template, target modulation runs at host-block control rate; the last note-on in a block establishes the one-shot phase, and the gate uses sample positions. With HOST SYNC active, ONCE uses host tempo but not absolute host song position. Existing stored choice indices are unchanged; old DAW automation of the normalized direction parameter may need remapping because the list has six choices instead of five.
- Drag the name of a contextual control, the shared distortion OUTPUT label, or an existing supported parameter label to a target slot. The shared STEREO/MONO choice is host-automatable but is not a sequencer target.
- **EQ sequencer assignment:** Right-click any of the seven coloured EQ points. Select **Set Seq Target Gain** to modulate the point's **gain (up/down, dB)**, or **Set Seq Target Freq** to modulate its **frequency (left/right, Hz)**. Either direction adds or re-enables that parameter in the first available of the existing **16 target slots**. Both directions can be assigned independently, and each uses the usual target-depth control. If all slots are occupied, free a slot in the sequencer first. The other right-click options still change the point's filter shape.
- When an assigned EQ point is sequenced, its displayed position and response curve animate without overwriting the saved EQ parameters. The EQ section must be switched on to hear the modulation; PRE/EMPH/POST, wheel-adjusted Q, RESET and manual point-dragging remain available, with Shift fine adjustment. EQ parameter modulation is evaluated once per audio block, with the existing coefficient smoothing preventing abrupt filter jumps; extremely fast movement is limited by host buffer size.
- There is no processing of all 24 distortion engines simultaneously. Only the selected engine, plus a brief outgoing model during a type change, runs.
- Presets and sequences can be saved to the plugin's portable data folder. Earlier development presets and stored target assignments are intentionally incompatible because model-specific OUTPUT parameters were removed and target IDs compacted. Existing `.crusherseq` files contain only step values and gates (not target choices), so those sequence patterns can still be loaded.

## Identity and storage

- Project/output: `Crusher`, VST3 binary `Crusher.vst3`
- Version: `1.51.5`; manufacturer `sl23`; plugin code `cru1`; bundle ID `com.sl23.crusher`
- State root: `CrusherParameters`, schema version **3**
- Presets: `.crusherpreset`; sequences: `.crusherseq` (`CrusherSequence` state root)
- Portable data: **`Crusher_Data`** beside the installed VST3 when needed; the build does not create this directory.

## Parameter readouts

Crusher retains its original host parameter ranges and preset behaviour. MIX displays -100% (dry), 0% (equal dry/wet), and 100% (wet) without changing stored values or audio processing. Hold Shift while dragging or scrolling continuous knobs, EQ coordinates/Q, or target depths for finer adjustment; discrete choices retain their minimum step. Controls with defined physical mappings now display Hz/kHz, milliseconds, Q, bits, relative multiplier or algorithm name in their knob value fields and (where the host supports parameter text) host readouts. Codec/Lo-Fi RATE uses the host sample rate. Other controls such as DRIVE, DAMAGE, and Pixelated RATE retain percentage displays because their values are relative or algorithm-dependent. Text entry in a converted field accepts the shown engineering value (include `kHz` for kilohertz); entering values does not create new parameter IDs.

## Requirements and build instructions

- Windows x64 and a 64-bit VST3 host.
- Visual Studio Community 2026 x64, shared CMake at `_Tools\cmake\_4.5.1` and JUCE 9.0.4 at `_Tools\JUCE\_9.0.4`.
- A writable VST3/data location for portable settings and presets.

1. Extract the `Crusher` folder into `_Projects` beside `_Tools`, giving `_Projects\Crusher`.
2. **Keep your own `Resources` folder.** This development source ZIP deliberately excludes Resources. Make sure `_Projects\Crusher\Resources\logo.png` exists. To test another logo, replace that PNG with the desired artwork using the same filename, then double-click `- Build.bat` again. The logo is embedded in the VST3 during the build; PNG transparency and aspect ratio are preserved. Screenshots and `crusher_background.jpg` are optional at build time.
3. Double-click `_Projects\Crusher\- Build.bat`.
4. Check `Results.log` for PASS/FAIL. The compiled portable Windows VST3 binary is `_Projects\Crusher\dist\Crusher.vst3`; the script does not install the plugin.

## Validation in your DAW

1. Select Amp, leave OUTPUT at **0 dB** and mode at **STEREO**; verify the original stereo result. Set **MONO**, feed different material to left and right, and check that the distorted wet signal changes. Check the CAB selection remains Amp-only.
2. Change to Hump, set optional controls neutral, and confirm original MECH/TUBE, FILTER and COMP behaviour. The original filter/compressor source is not modified.
3. Switch between several distortion types and verify their contextual knobs appear without shifting; check no hidden model's DSP continues running outside the short crossfade.
4. Turn shared distortion OUTPUT up/down and confirm it changes wet level without moving the final MIX/OUT knob. Verify the sequencer can modulate shared OUTPUT.
5. Check the 32 sequencer steps, all five Diode Clip targets, the 14 EQ Gain/Freq targets, the seven Lo-Fi targets, the five Vocal targets, the five Cascade targets and the five Sampler targets. Assign EQ 1 Gain and Frequency separately, set individual target depths, enable EQ, and confirm the EQ points animate and the sound changes. Check zoom menu sizing at 75%, 100%, 150% and 200%, amber LEDs, section dimming and preset browser. Compare a clean stereo file with the earlier version using **STEREO**, OUTPUT 0 dB and other controls unchanged.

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

Crusher is an independent plugin and is **not affiliated with or endorsed by** Camel Audio, Apple or the HumpCrusher project.
