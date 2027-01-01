# piterfly 1.3.0 — USB screen reader support

Blind and low-vision players can now hear English descriptions of the FM-1 controls through [FM-1 Screen Reader by Charles Vestal](https://charlesvestal.github.io/fm1-reader/). Thank you to João Duraes for suggesting this integration.

1. Back up your work before updating with the [installer](https://piotrwozniak.github.io/piterfly/webapp/installer/).
2. Connect your FM-1 to a computer with USB Host off. Open the reader in desktop Chrome or Edge, choose **Connect** and allow MIDI access including SysEx.
3. Choose **My own screen reader** for VoiceOver or NVDA, or **This page’s voice**. Use **Read the whole screen** or W to hear the current controls.

The reader announces tracks, instruments, drum kits, knob values, step edits, transport, song operations and warnings. Your computer speaks. The FM-1 audio outputs continue to carry music. The reader is unavailable in USB Host mode and during updates. MIDI instruments can be routed through the computer.

The firmware retains six synths, two drums, GRANUL, DUCK, six USB Host destinations, 24 patterns and 128 arrangement entries. Projects and settings from 1.2.9 keep their FUNB and PER4 formats. Editor protocol 19 and updater identity FM-1_1120101 are unchanged.

Automated tests used simulated MIDI and the upstream reader. Testing with a physical FM-1 and VoiceOver or NVDA is pending.

[English guide](ACCESSIBILITY.md) · [Instrukcja po polsku](ACCESSIBILITY-PL.md) · [Accessibility audit](ACCESSIBILITY-AUDIT.md) · [Dictionary fallback](https://piotrwozniak.github.io/piterfly/words/4b5ae9a6f8.json)
