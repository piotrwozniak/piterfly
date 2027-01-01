# piterfly accessibility audit

## Baseline before integration

Local 51d6dfd, 1.2.9, FM-1_1120101, default build with pinned SDK and Pillow 13.
Artifacts and logs under build/sr (clean.tests runs against a git archive). GitHub
issue 1 requested an external reader and, space permitting, autonomous speech.
There were no comments when fetched.

Measured from the app build and ELF sections, in bytes.

|Region|Capacity|Used|Free|
|---|---:|---:|---:|
|App including initializers|581564|581344|220|
|Data and BSS|98304|97896|408|
|Low RAM after RAM code|29384|29344|40|
|Pool|344064|335756|8308|
|Retained RAM|15696|15660|36|

Loader 8196 bytes before packing, 6915 after. Stack reservations from linker
symbols are 24320 and 7936 bytes on core 0 and 2816 and 256 on core 1.
Runtime high water and cycle counts require hardware. Core 0 runs the UI,
USB and interrupt-driven audio. Core 1 takes render jobs from the mixer.
The USB union overlays six host links with device audio, MIDI, 640 bytes RX
and 64 TX packets. Host handover clears configuration and queue state before
reuse. Both editor polls run in the main loop, one before OTA and one inside
the frame wait. Editor sends complete frames synchronously, backup also
holds the project stage. OTA sessions own the main loop.

UI inventory from params.c and ui_draw.c in display order includes the HOME
track banks, engine-dependent EDIT, envelopes, LFO, FX sends, filter and duck,
slicer, inserts including granular pairs, scale, voice, global, clock, MIDI
routing, learn, thru, texture, browser and favourites, user slots, sections,
tools, arp, notes and pattern. Special views include menu and About,
calibration, hold progress, punch, erase, roll, steps and locks, key, mix,
song bank and chain, record arm, free take and count-in, arrangement,
named library and name editing, visualizer, drum grid, kit, sound, and both
edit sheets. Transient status uses ui_say. Boot, recovery, update and panel
setup include independent blocking displays.

## Pre-release measurements

The default 1.3.0-rc1 build uses the same Pi32v2 toolchain and flash layout.

|Region in bytes|1.2.9 used|RC used|Change|RC free|
|---|---:|---:|---:|---:|
|App including initializers|581344|581204|−140|360|
|Data and BSS|97896|98216|+320|88|
|Low RAM|29344|29344|0|40|
|Pool|335756|335856|+100|8208|
|Retained RAM|15660|15660|0|36|

The pool includes a mandatory 8192-byte reserve. Spendable headroom there fell from 116 to 16 bytes. The regions are separate. No stack or guard was moved. The upstream sender has two local byte arrays totaling 330 bytes before compiler allocation. Runtime stack use, interrupt nesting and remaining headroom must be measured on target. RAM code still has 925 instructions without calls and the second core loop occupies 160 bytes. Loader sizes are unchanged. The packed candidate is 610071 bytes including the update layout. The application limit is the one relevant to feature size.

The original 220-byte flash margin could not accommodate the reader. The app keeps -Os and reduces automatic inlining and jump threading. Two short hot helpers in granular.c and slicer.c are explicitly inline. The net flash delta includes code generation changes across the app. It does not measure the isolated size of the reader. All music storage, sample assets, note limits and effects remain enabled. The global -Oz experiment failed the target performance checks and was discarded.

### Audio and timing evidence

- The baseline full host run passed. Optional Playwright was absent in that run. On the candidate, installing Playwright exposed six outdated PWA expectations for SLOOP. Inspection confirmed the actual product and title were piterfly and piterfly editor. The corrected offline test passed, including a changed build at the same URL.
- The host audio regression checked 182 golden renders with zero changes, zero missing results, zero health failures, zero voice or routing failures, zero CPU budget overruns and 27 notes. No baseline file changed. The reader harness compared 512 non-silent stereo blocks as one stream with and without a reader, driving six synths and both drum tracks and requesting a screen every 16 blocks. The two streams were byte-identical.
- Target disassembly checks passed under the existing tolerances. The static loop scores for drums_mix, fm1_alnk0_irq, gf_insert and gf_layout went from 3627, 305, 1218 and 568 to 3536, 283, 1209 and 432. Loop call counts went from 1, 3, 3 and 0 to 5, 5, 4 and 5. The scores do not bound callee latency or flash cache stalls. No on-device speedup is inferred.
- Host timing sample on macOS, cc -O2, median of three runs of 100000 simulated Home frames with playback set. Process CPU time per frame was 0.559 microseconds inactive, 0.711 listening with no UI change, 0.798 moving pan and 1.026 requesting a full screen each frame. This measures the host UI double, comparison, queue and drain, without physical LCD, USB or audio timing. The inactive path skips formatting. No conversion to AC79 load is justified.
- Regression scope includes stress and soak, ASan and UBSan, editor fuzz, dual-core splits and timeout fallback, ThreadSanitizer, project migration, power loss, eight named songs, dual drums, granular, ducking, MIDI, six host ports, host/device handover, installer, backup, update loader and recovery, editor, PWA and native versus WASM preview. The legacy golden set is complemented by explicit 6+2 tests. The last vocabulary change was verified by a separate rebuild, reader audit, release identity, target budgets, OTA and loader tests.

## Speech and web audit

Reference revisions were [fm1-base 2598136](https://github.com/charlesvestal/fm1-base/tree/2598136), [fm1-reader c7cbd40](https://github.com/charlesvestal/fm1-reader/tree/c7cbd40), [fm1-x0x 713d908](https://github.com/charlesvestal/fm1-x0x/tree/713d908) and [Tonitor 894d053](https://github.com/nzimas/tonitor/tree/894d053). The integration follows the reader skill, rules, protocol and sync script. Charles Vestal's two MPL-2.0 files are unchanged with notices and source retained. The MIT reader is external. The GPLv3 x0x integration is a reference. No Tonitor source, dictionary or voice data is shipped.

The upstream sync check, announce C tests and 38 reader words tests passed. The official audit on 1903 distinct tagged records reported **0 errors and 0 warnings**. The RC words file uses 334 firmware entries and 51 shared entries. The allow list contains names and intended terms such as kibibytes. The corpus includes real screen and knob text, the preset and kit inventory, insert modes, held controls, punch effects, menu rows, library, sheets, A1–F4, scripted changes and literal UI messages extracted from the source. Literal replay tests wording. A separate test exercises actual empty save, named save, delete confirmation, deletion and USB menu readback through the firmware. User names, arbitrary edits and every simultaneous event are outside exhaustive coverage.

HELLO, repeated HELLO, first screen, WHERE, BYE, timeout, reset and reconnect, a busy or suspended port, 0–55 free queue slots, a 56-packet maximum SAY, quick parameter and page changes, step events, quiet playback, editor INFO and DUMP, backup, export holdoff and forwarding to OTA are covered. The upstream web reader decoded real host-build frames through simulated MIDI ports, including the words URL and NOW and KEEP bits. No physical MIDI or human speech acceptance is implied.

The upstream axe-core checker exercised seven local pages, desktop and phone, light and dark, plus the expanded installer instructions. 32 checks yielded zero serious or critical findings after improving link names, contrast and target size. A separate Chromium keyboard test expanded the badge with Enter and reached the reader link with Tab in English, Polish and Spanish. This does not constitute a WCAG certification.

### Known limits and hardware acceptance

- Test real USB MIDI SysEx discovery, repeat reads, voice interruption, warning completion, screen changes during transfers and reconnection with both VoiceOver and NVDA. Follow the [blind setup guide](ACCESSIBILITY.md). Ask blind players to check the length, timing, note pronunciation and usefulness of the cues.
- Confirm real knob detents, long holds, layer locks, step chords, both drum lanes, simultaneous mute and solo, record arm, count-in, free recording, saving, renaming, deleting and power-cycle restore using disposable projects. Verify that announcements reflect selected values. Long generated or user text is bounded by the 160-character protocol payload. Dials are limited to 27 characters and transient prompts to 63. Closely spaced changes can replace earlier pending feedback. WHERE reads the active selection and context, not every unselected list item or pixel.
- Verify panel calibration on an already configured USB link. The power-on logo, early boot, recovery, update loader, animated meters and visualizer frames have no independent spoken equivalent. No reader is available while in USB Host. A full transmit queue can drop a transient action. Backup reserves the project stage and export has a one-second inactivity window because there is no explicit end frame.
- Check stage switching with six physical USB MIDI devices, editor and backup traffic, sustained MIDI and USB Audio, interrupted update and recovery on authorized test hardware. Measure both cores, guard bands and stack high water at worst-case polyphony, GRANUL, DUCK and drum load. Compare underruns, clipping, timing and audio captures with 1.2.9. No device was flashed.

## Autonomous speech feasibility

Tonitor implements a fixed-point Klatt-style formant voice. A glottal source and noise drive cascade and parallel resonators. It has no recorded samples. English text is tokenized, lowercased and looked up in a packed pronunciation table. Numbers, signs and units are expanded and unknown names are spelled. Each byte holds six bits of ARPAbet phoneme and two stress bits. The 160-byte producer ring feeds one to three segments per phoneme. Targets change every 64 synthesis samples at 22050 Hz, then speech is interpolated to 44100 Hz. Rate settings scale duration to 130, 100, 80, 65 or 52 percent. Screen capture waits 150 ms with a 700 ms maximum. The piterfly implementation could reuse its own message producer instead.

Reproduce with the pinned toolchain and the sibling checkout.

```sh
python3 tools/measure_tonitor.py ../tonitor
```

Measured Pi32v2 relocatable object sections including small callable wrappers, in bytes. Flash sums text, read-only data and initializers. RAM includes data, BSS and pool.

|Probe|Text|Read-only|Data|BSS|Pool|Flash|RAM|
|---|---:|---:|---:|---:|---:|---:|---:|
|Voice and words|3736|6892|1|396|160|10629|557|
|Voice, words and Tonitor screen capture|4636|6909|1|748|160|11546|909|

The generated 418-word table occupies 5337 bytes within the figures. Tonitor's own check spoke all 418 words and 16 lines with peak 24038 out of 32767, no silent or clipped output. The host benchmark rendered the same phrase 200 times at each speed. In one run the five costs were 3.06, 3.06, 3.07, 3.09 and 3.13 ns per 44100 Hz output sample, about 0.013–0.014 percent of one host core. Actual AC79 cycle cost remains unknown. These measurements exclude linking, alignment, integration, extra vocabulary, control UI and audio staging.

Tonitor layers.c calls vo_block on the audio path. It copies clean music to usb_blk before ducking music by up to 6 dB and adding mono speech to both local channels, followed by master scaling and limiting. main.c taps the clean block for USB. piterfly would need foreground synthesis and a separate ready-to-mix PCM queue to keep synthesis outside interrupts. An illustrative 20 ms, 16-bit mono queue at 44100 Hz would cost 1764 additional bytes. This is a design estimate.

The measured voice alone exceeds current flash headroom by 10269 bytes before integration. Four identifiable 1.2.9 granular functions total 2800 bytes of text. That is a symbol sum, not a removable feature estimate. There is no justification for sacrificing GRANUL. The upstream voice and generator carry GPL-3.0-only, compatible with the project's GPLv3 distribution if notices and corresponding source are retained. The word list identifies CMU-style notation. Confirm its provenance before redistribution. The decision to stop at a probe follows the measured memory limits.

Tonitor's Shift plus black key 8 has no direct equivalent. piterfly uses held FX, SEQ, EDIT, ARP, scale, global and save layers for key actions. HOME opens settings, REC clears a track and the octave pair has boot and UBOOT functions. No untested shortcut, internal mode, voice mixer or experimental branch was added.

## Accessibility changes in the development tree

- `README.md`
- `THIRD_PARTY_NOTICES.md`
- `docs/ACCESSIBILITY-AUDIT.md`
- `docs/ACCESSIBILITY-PL.md`
- `docs/ACCESSIBILITY.md`
- `docs/RELEASE-1.3.0.md`
- `firmware/src/accessibility.c`
- `firmware/src/announce.c`
- `firmware/src/editor.c`
- `firmware/src/felucca.c`
- `firmware/src/granular.c`
- `firmware/src/main.c`
- `firmware/src/reader_usb.c`
- `firmware/src/scratch.h`
- `firmware/src/slicer.c`
- `firmware/src/ui.c`
- `firmware/src/ui_draw.c`
- `firmware/src/ui_input.c`
- `firmware/src/ui_layers.c`
- `firmware/src/ui_studio.c`
- `firmware/src/version.h`
- `firmware/words.tsv`
- `tests/editor_host.c`
- `tests/pwa_test.mjs`
- `tests/reader-allow.txt`
- `tests/reader_link.mjs`
- `tests/reader_test.c`
- `tests/reader_toasts.py`
- `tests/run_reader.sh`
- `tests/run_tests.sh`
- `tests/scenarios/reader.sr`
- `tests/usb_host_output_test.c`
- `tools/build.py`
- `tools/build_preview.py`
- `tools/gen_words.py`
- `tools/measure_tonitor.py`
- `tools/prepare_release.py`
- `web/changes.html`
- `web/editor.html`
- `web/index_pkg.html`
- `web/make_site.py`
- `web/words/4b5ae9a6f8.json`
