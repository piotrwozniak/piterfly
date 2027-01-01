#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
cd "$(dirname "$0")/.."
mkdir -p build/host build/sr
python3 tools/gen_words.py firmware/words.tsv web/words build/gen/ann_words.h
host=build/host/reader
${CC:-cc} -O1 -g -w -fsanitize=address,undefined -fno-sanitize=shift-base,signed-integer-overflow \
    -fno-sanitize-recover=all -Ibuild/gen -Ifirmware/src -Ifirmware/hal -o "$host" tests/reader_test.c -lm
"$host" --test
"$host" --audio >build/sr/off.pcm
"$host" --audio-listen >build/sr/on.pcm
cmp build/sr/off.pcm build/sr/on.pcm
echo "reader on/off audio identical"
printf 'listen\nspeakdump\n' | "$host" >build/sr/dump.tsv
: >build/sr/said.tsv
python3 tests/reader_toasts.py >build/sr/toasts.sr
for file in tests/scenarios/*.sr build/sr/toasts.sr; do
    PITERFLY_SAID_LOG="$PWD/build/sr/said.tsv" "$host" "$file"
done
LC_ALL=C sort -u build/sr/dump.tsv build/sr/said.tsv >build/sr/all.tsv
if [ "${1:-}" = --audit ]; then
    reader=${FM1_READER:-../fm1-reader}
    sh "$reader/tools/sync_announce.sh" --check .
    node tests/reader_link.mjs "$reader"
    words=$(sed -n 's|^#define ANN_WORDS_URL ".*/\([^/]*\.json\)"|\1|p' build/gen/ann_words.h)
    node "$reader/tools/audit.mjs" build/sr/all.tsv --words "web/words/$words" --allow tests/reader-allow.txt
fi
