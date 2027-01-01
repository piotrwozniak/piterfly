# piterfly 1.3.0 and FM-1 Screen Reader

## Start without looking at the screen

Piterfly sends English descriptions over USB MIDI. Speech comes from your computer. The FM-1 audio outputs carry music. The browser reader needs the FM-1 in USB Device mode.

1. With piterfly 1.3.0 installed, use a USB data cable to connect the FM-1 directly to the computer. Disconnect any USB hub used for external synths first.
2. Open [FM-1 Screen Reader by Charles Vestal](https://charlesvestal.github.io/fm1-reader/) in desktop Chrome or Edge. Use Tab to move between controls and Enter or Space to activate them.
3. Choose **My own screen reader** for VoiceOver or NVDA. Keep the reader window in front. Alternatively select **This page's voice** and choose an English voice.
4. Activate **Connect**. Allow MIDI access including SysEx. The first announcement should identify the current screen. On Home expect the track group, selected track, instrument and four knobs, followed by transport, pattern, tempo and octave.
5. The reader automatically requests the word list for this firmware. If the download fails, [download the dictionary](https://piotrwozniak.github.io/piterfly/words/4b5ae9a6f8.json) and select it with **Use a words file**. Without the dictionary some labels may be spelled as displayed.
6. Activate **Read the whole screen**. With single-letter shortcuts enabled and focus away from settings or text fields, W reads the screen, A repeats the last message, S stops speech and V toggles voice. If a screen reader intercepts keys, use the named buttons.

If there is no response, check the data cable, MIDI permission and USB role. From normal play, hold HOME until the settings menu opens. It starts at Screen. Turn SELECT three individual clicks right, pausing between clicks, to reach USB. Turn knob 3 left to turn USB Host off. Press OCT− to close. Reconnect in the browser. Switching to Host disconnects the reader. A reader does not run in the update loader.

## Try the instrument

- Tap HOME. Turn PRESETS one click at a time to select tracks. Tracks 1 through 6 are synths. Tracks 7 and 8 are drums. ALGORITHM changes the preset or kit here. Home knobs control swing, level, steps and pan in that order.
- Use SELECT for pages. Pause after turns. W gives the control names and current values. On NOTES, PRESETS controls zoom and ALGORITHM selects the track. Knobs select the step, pitch, length and force.
- On a disposable loop, hold SEQ and tap the twelfth white key twice. Expect step 12 on and off if it was initially empty. Hold a step to edit note or sound, velocity or level, ratchet and micro timing. ALGORITHM chooses a lock and PRESETS changes its value. W reports active steps on the current group of 16. Playback does not announce each passing step.
- Hold HOME for settings. SELECT changes section, PRESETS moves between rows, the numbered knob changes its setting, OCT+ confirms and OCT− goes back. Use W to hear the other rows in that section.
- On SONG, turn ALGORITHM to open saved songs. Use knobs 1 to 3 for slot, character position and character. W includes free space. SAVE stores, OCT+ loads and OCT− deletes. Wait for the prompt before repeating a command. To test a confirmation safely, stop at the first prompt and let it expire. Holding REC can clear a track.
- If a transfer is in progress, wait for it to finish before asking for the screen again. After disconnection, reconnect with Connect and request W.

## VoiceOver and NVDA acceptance tests

On macOS enable VoiceOver with Command-F5 or in Accessibility settings. Use Control-Option-Right Arrow to find Connect and Control-Option-Space to activate it. With Chrome in front, use the reader's own-screen-reader option. On Windows start NVDA, open Chrome or Edge, Tab to Connect and press Enter. NVDA+Space switches browse and focus modes. Use the named controls if navigation letters take precedence.

On each platform run the steps above without viewing the LCD. Confirm that the first screen is announced once, a quick turn ends on the displayed value, W repeats the screen, playback stays quiet between user actions and warnings finish before new speech. Disconnect and reconnect the cable. Check both the computer's screen reader and the page voice independently. Record the OS, browser, reader, firmware version, button sequence, expected words and actual words. These are instructions for hardware acceptance. Neither combination has been certified.

## Implementation and reproduction

The default build includes the reader with the USB editor and OTA plumbing. In both main-loop polls ed_service offers the one pending frame to reader_take, then the editor. The outer poll forwards an unclaimed frame to OTA. Input frames exclude F0 and F7. The shared announce.c implements protocol 1 under manufacturer 7D, family 53 52, with HELLO, BYE, WHERE and SAY. HELLO renews a five-second lease. Repeated HELLO replies do not repeat the screen.

reader_usb.c preflights the entire transmission. A 160-character SAY occupies 167 bytes or 56 of 64 USB MIDI packets. A single main-loop producer sends complete frames. The USB interrupt drains the queue. The reader never waits for space. Configuration, suspension, OTA, a busy SysEx sender and the backup stage gate access. The project stage has a 15-second inactivity limit. Library export reads have no end command, so the reader pauses for one second after each op 4 or 5. A longer gap can admit speech between separate requests. An individual SysEx frame stays intact. During congestion transient messages may be lost. WHERE refreshes current state.

accessibility.c collects the UI's dial text before clipping. It copies short-lived labels, compares context and knob hashes once per UI frame and emits through sr_emit. Steps and calibration have direct event hooks. The main scratch union is reused only for immediate formatting. No audio ISR or render worker formats or transmits descriptions. Knobs settle for 120 ms and pages for 200 ms. The upstream helper also reports progress at four times the delay. NOW interrupts obsolete speech and KEEP protects warnings. The first screen and WHERE use a second frame for status. A new action can supersede it. Logs contain compact labels, which the reader expands.

Run the normal build first. Keep fm1-reader and fm1-base beside this repository. For a deliberate upstream refresh run the sync script without --check and review the diff. gen_words.py runs in firmware, preview and reader builds. Keep older published JSON files in web/words. The site builder stages them under /piterfly/words/.

```sh
sh build.sh --release 1.3.0
sh ../fm1-reader/tools/sync_announce.sh --check .
sh tests/run_reader.sh --audit
printf 'listen\nspeakdump\n' | build/host/reader
PITERFLY_SAID_LOG=build/sr/session.tsv build/host/reader tests/scenarios/reader.sr
sh tests/run_tests.sh
```

The audit uses Node 22, real firmware frames with simulated MIDI ports, the upstream JavaScript decoder, and the sorted union of generated screens and scenario logs. The harness accepts listen, where, track, toast, wait in milliseconds, said substring and speakdump. See [measurements and limitations](ACCESSIBILITY-AUDIT.md) and [Polish instructions](ACCESSIBILITY-PL.md).
