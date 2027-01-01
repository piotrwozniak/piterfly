// SPDX-License-Identifier: GPL-3.0-only
// Feed the firmware's actual outgoing frames through the upstream reader.
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import assert from 'node:assert/strict';
const web = resolve(process.argv[2], 'web');
const { findReaders } = await import(web + '/reader.js');
const { spoken, wordsOf } = await import(web + '/words.js');
const page = new EventTarget();
globalThis.addEventListener = page.addEventListener.bind(page);
globalThis.removeEventListener = page.removeEventListener.bind(page);
const input = Object.assign(new EventTarget(), { id: 'in', name: 'FM-1', state: 'connected' });
const sent = [];
const output = { id: 'out', name: input.name, state: 'connected', send: bytes => sent.push(bytes[4]) };
const midi = Object.assign(new EventTarget(), { inputs: [input], outputs: [output] });
let words;
const messages = [];
const reader = findReaders(midi, {
    onFound(name, device) {
        assert.match(name, /^piterfly /);
        assert.match(device.words, /^https:\/\/piotrwozniak\.github\.io\/piterfly\/words\/[0-9a-f]{10}\.json$/);
        words = wordsOf(JSON.parse(readFileSync('web/words/' + device.words.split('/').pop())));
    },
    onSay(name, text, now, keep) { messages.push([spoken(text, words), now, keep]); }
});
try {
    const wire = execFileSync('build/host/reader', ['--wire']);
    let start = 0;
    for (let i = 0; i < wire.length; i++) if (wire[i] === 247) {
        input.dispatchEvent(Object.assign(new Event('midimessage'), { data: wire.subarray(start, i+1) }));
        start = i+1;
    }
    assert.equal(start, wire.length);
    assert.equal(messages.length, 3);
    assert.match(messages[0][0], /tracks 1 to 4.*knob 4/i);
    assert.match(messages[1][0], /tempo 120 beats per minute/i);
    assert.match(messages[2][0], /no space.*export or delete/i);
    assert.deepEqual(messages[2].slice(1), [true, true]);
    reader.where();
} finally { reader.close(); }
assert.deepEqual(sent, [1,3,2]);
console.log('Upstream reader decoded firmware identity, dictionary, screen, status and warning');
