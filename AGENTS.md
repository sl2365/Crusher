- Priority should be given to keeping the plugindesign CPU as low as possible without affecting the sound engine. ie, without poor sound quality, etc.

- All tooltips should be placed on two lines only. They should not show different/separate tips when hovering a paramaters label and control, but show one tip for each parameters label and its associated control. Tooltips are often showing garbled characters, they need to be readable/legible. If a tooltip can fit on one line then do that so its like this: PARAMETER NAME | Description of its function.

- The folder for saving the plugins data needs to be changed to: "{pluginname}_Data" for all new plugins created by default and no other name. The build should not create the folder, only the binary.

- Move version number so it aligns over the bypass button centrally.

- Add menu to the logo, same as is used with Dusk plugin, to allow Zoom to be adjusted between 75-300%. Show percentage values and a separated Set as Default action, not window sizes. See the gif. It should open below the logo, inline with its left edge. And make the click target no wider than the logo. This menu should also be sized according to the Zoom setting, not just stay at 100%.

- Sequencer should remain fully intact including all colouring, all controls, etc. The only exception here is the back panel may be designed/coloured for a specific plugin.

- Do not include the Resources folder when supplying source code, as it often updates logos or screenshots unwantedly.

- TheREADME.md file should be structured like this, replacing Dusk with the plugins name as appropriate:
```
# Title

<div align="center">

[![Release](https://img.shields.io/github/v/release/sl2365/Dusk?style=for-the-badge-square&logo=github&logoColor=white&color=orange)](https://github.com/sl2365/Dusk/releases/latest/download/Dusk.rar)
[![Release Date](https://img.shields.io/github/release-date/sl2365/Dusk?style=for-the-badge-square&logo=github&logoColor=white&color=yellow)](https://github.com/sl2365/Dusk/releases)
[![Latest Asset Downloads](https://img.shields.io/github/downloads/sl2365/Dusk/latest/Dusk.rar?style=for-the-badge-square&logo=github&logoColor=white&label=downloads-latest&displayAssetName=false&color=blue)](https://github.com/sl2365/Dusk/releases/latest)
[![Total Downloads](https://img.shields.io/github/downloads/sl2365/Dusk/total?style=for-the-badge-square&logo=github&logoColor=white&label=downloads-total&color=blue)](https://github.com/sl2365/Dusk/releases)

</div>

![Dusk](Resources/Dusk1.jpg)

![Dusk](Resources/Dusk2.jpg)

# Introduction

Short description of the plugin

Credits: Many thanks to Artvera for the logo.

## Requirements

- Windows x64
- A 64-bit VST3 host
- A writable VST3 folder if Dusk's portable settings, presets, sequences and Models are to remain beside the plugin

Instructions on usage go here...

Build instructions go here...

etc...
```

- Sort the dist types alphabetically and set the default as the first item.

- As this is a template, the top row of controls, the Mix/Out panel and the entire sequencer section should remain exactly as is, unless specifically stated otherwise.

- All panels should remain 6 pixels apart. I believe that is the current distance from the Sequencers top and bottom panels. So make sure whatever panels end up in the top section, they are all the same distance apart.

- Use Transform shared MIDI Learn vector socket, blue/yellow outlines and bottom-centred CC badges consistently. Store MIDI Learn mappings only in each DAW instance state, separate from sound presets, do not create host parameters for GUI-only functions, and capture CCs without allocation on the audio thread. Middle-click attached knobs/sliders resets Init; only left-button double-click resets saved state. Use theme-coloured menu borders, GUI Zoom title and shared yellow active button styling. Tooltip label and control text must match and appear only in the existing information strip. Resolve owning combo box before child labels.

- Use the shared SteppedComboBox for dropdown wheel handling, including WAVEFORM, USER and DIRECTION: 100 ms same-direction repeat guard, immediate reversals, first/last selection from a placeholder and retained actual selections. Restore USER selection by name when refreshing the list without reloading the sequence.

- Match Transform v1.43.25: GUI Zoom minimum width 75 px and item height 19 px; DAW instance zoom independent of presets, and only Set as Default changes global default zoom. Place the sequencer colour padlock to the right of LUM, with yellow/grey MIX-padlock styling; store default HSL separately from presets and preserve actual HSL/unlock state in DAW state. WAVEFORM and USER MIDI Learn are processor message-thread actions, not new host parameters. Reuse the GUI action handlers, avoid repeated selections, safely refresh USER files and handle empty lists.

- Match Template v0.1.28 shared interface behaviour: absolute MIDI CC STEPS/GATE nudges (one CC unit per circular cell, no nudge during learning, first restored position as baseline; coalesced events retain net rotation). Keep independent arrow-pair IDs and message-thread host notifications. Do not revert to relative tick decoding. TARGETS depth ring/arc must use the same accent as the Theme bar. LED-label and radio hitboxes must end at the drawn LED/text span; use matching renderer geometry and hand cursor, not the whole layout cell. SAVE and SAVE AS require the Template Overwrite/Cancel confirmation after final extension resolution. Preset-list context menu is Copy, Paste, separator, Delete; confirm deletion and use system Recycle Bin/Trash only, clear affected references without resetting the sound, preserve current folder/Favourites view. Keep dialogs editor-safe and cancel on teardown.

- Match Template v0.1.32 component theme engine and gear window. Keep component colours independent of presets, DAW state, THEME blend and sequencer HSL; only Set as Default changes global palette. Right gradient top controls the colour bar and target-depth rings/arcs. Preserve separately clipped artwork surrounds and Crusher red factory accent. Never expose HUE/SAT/LUM to MIDI Learn; retain HSL parameters, resets and colour lock.

- Match Template v0.1.34 Theme Editor typography: 12.5 px bold component names and RGB captions, 26 px swatch rows with vertically centred swatches and a one-pixel optical lift for the bold list text, and the standard JUCE LookAndFeel_V4 popup menu font within the Theme Editor. Preserve native colour selector controls and geometry, palette roles, and unrelated main GUI and popup typography.

- Match Template v0.1.41 ComponentThemeEditor.h and CompactRadioStyle.h: shareable `.xml` themes only, fresh recursive sorted folder submenus, associated-file Save with confirmation, separate Save As, live theme window zoom scaling, editable/pasteable six-digit RGB hex over the native preview. Retain strict existing palette schema and Crusher colours. Use the exact Template zoom popup font and header measurement/drawing, 75 px minimum and 19 px row height, current percentage in heading, tick only for matching listed zoom, logo hit bounds and explicit default action. MIDI icon uses the same palette-resolved active icon colour as the preset icon. ANIMATE/HOST SYNC/polarity LEDs are 8 px with matching hit tests; ON remains 10 px. Gate Mode uses the four headerless Template compact radio rows, shared existing parameter/MIDI ID and restricted hit bounds. Preserve existing Amp radio geometry.

- GUI Zoom section-header text uses the native JUCE headerTextColourId colour as in Template v0.1.41; do not override it with the palette value colour. Preserve the theme-controlled menu border and other menu colours.

- Match Template v0.1.49 sequencer: 46 px SEQ with independently attached 8 px green LED on left, 10 px green panel ON and orange HOST SYNC; keep separate MIDI Learn outlines for the shared sequencerEnabled ID. Depth/Offset 56 × 40 controls with unchanged 40 px height, centre arcs, one-decimal signed text except 0% at centre in GUI and host, signed MIX display only, arrow cursor, step scroll and live step-value help. Append ONCE without reordering stored direction indices; alphabetically sort the GUI via SortedChoiceAttachment. Preserve Crusher ENV processing, preset values and distortion IDs. Use Template v0.1.49 native Shift drag sensitivity latched at mouse-down (5x), relative anchored step editing and target-depth drag sensitivity, and one-fifth wheel deltas; discrete choices keep their minimum step. Retain Crusher-specific context menus and EQ fine editing. No explicit plus sign for positive bipolar readouts. Use shared CMake `_Tools/cmake/_4.5.1` and JUCE 9.0.4.

- Match Template v0.1.49 top bar exactly from preset selector through arrows, browser, theme gear, THEME/browser MIX and bypass/version; use the smaller top-bar rotary radius only for THEME/browser MIX, with a 34 × 34 bypass paint area and a circular 24 px LED hit area (exclude glow and empty corners). Keep other Crusher LEDs, knobs, DSP and preset values unchanged.

- MIDI Learn persistence is per plugin instance in DAW state only, never global or in effect presets. Serialize the `MidiLearnMappings` child on the host state copy; validate and strip it before APVTS replacement. New instances and older host states without mappings start empty. Never read, migrate or write the old global MidiLearn.ini; it cannot be attributed reliably to projects. Restore by replacement, cancel learning and discard old CC mailboxes using the lock-free producer generation handshake, so restored nudge mappings use the first new CC as baseline. Notify the host of non-parameter state changes on learn/clear. Keep capture lock-free and parameter notifications on the message thread. Verify independent instances, different hosts/projects, save/reopen, empty maps, preset independence and editor-closed control.

- While Learn mode is open, keep the standard arrow over every area outside an enabled MIDI target. Use the pointing hand only inside the visible circular or rectangular target outline (and its interactive assigned-CC badge). The overlay receives pointer movement across the panel; keep the MIDI Learn button above it so users can close the mode. Hover and click selection must use the same target geometry.
