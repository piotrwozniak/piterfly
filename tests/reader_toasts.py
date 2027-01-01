# SPDX-License-Identifier: GPL-3.0-only
"""Replay literal UI feedback through ui_message, including ternary branches."""
import re
from pathlib import Path

messages = set()
for source in Path("firmware/src").glob("*.c"):
    for call in re.finditer(r'\bui_message\(([^;]+)\);', source.read_text()):
        messages.update(re.findall(r'"([^"]+)"', call[1]))
library = Path("firmware/src/song_library.c").read_text()
table = library.split("void song_library_message(", 1)[1].split("};", 1)[0]
messages.update(re.findall(r'"([^"]+)"', table))
for message in sorted(messages):
    print("toast", message)
    print("said", message)
