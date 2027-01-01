# Third-party notices — piterfly 1.0.1

Modified from SLOOP 2.8.5 (`bac9c05ea7627449405aa10e48da21d75b6c8c56`),
based on Felucca by Leo Kuroshita (@kurogedelic), Hügelton Instruments.
SLOOP upstream: <https://github.com/isod89/sloop-fm1>.
Changes include 24 patterns, 128 song entries, MIDI THRU, live granular inserts,
navigation and piterfly branding. Version/build/licensing preparation changes
dated 2026-11-08 are identified in the source manifest; inherited notices remain.

piterfly arcade artwork is GPL-3.0-only by the owner’s choice on 2026-11-08;
see `assets/piterfly/LICENSE.txt`.

This index does not replace the full licence texts. The active 86-icon device atlas is original piterfly geometry under GPL-3.0-only
(`tools/gen_pixel_icons.py`, `assets/icons-LICENSE.txt`). The restriction on
the older atlas and inherited screenshots remains unresolved; those materials and
the inherited Git history are excluded from this distribution tree. See PROVENANCE.md.

| Material / authors | Notice to retain |
| --- | --- |
| Felucca / Leo Kuroshita / Hügelton; SLOOP/isod89; local modifications | GPL-3.0-only, `LICENSE`; original headers; historical additional permission in `LICENSES/Felucca-legacy-notice.txt` |
| msfa / Google 2012 / Pascal Gauthier 2016–2025 / Leo's C port 2026 | `LICENSES/Apache-2.0-msfa.txt`; `firmware/src/fm6_core.c` |
| DaisySP / Electrosmith 2020 / Plaits, Emilie Gillet 2016 / Leo's fixed-point port | `LICENSES/MIT-DaisySP.txt`; `phys_dsp.c` |
| Rings / Emilie Gillet 2015 / Leo's port | `LICENSES/MIT-Rings.txt`; `phys_symp.c` |
| Fukiai / Hügelton 2026; upstream Leo Kuroshita 2024 | `LICENSES/MIT-Fukiai.txt`; original `web/FUKIAI-LICENSE.txt` |
| Terminus 4.48 / Dimitar Toshkov Zhekov 2020 | `LICENSES/OFL-1.1-Terminus.txt`; converted font data stays OFL |
| JieLi AC79 SDK, Zhuhai Jieli Technology | `LICENSES/Apache-2.0-JieLi.txt`; tag `AC79NN_SDK_V1.2.1_2023-12-13`; `uboot.boot`, `cfg_tool.bin`, `cfg/eq_cfg_hw.bin` only |
| VSCO-2 CE / VCSL, Versilian Studios | `LICENSES/CC0-1.0.txt`; `assets/samples-cc0/ATTRIBUTION.txt` and CREDITS |
| Sonic Pi scratch sources / hello_flowers, il112, TasmanianPower; optional snap by SoundCollectah | CC0 for the specified recordings; sample/pack credits |
| Hügelton Sample Pack / Leo Kuroshita 2026 | Explicit CC0 dedication for `gen_waves.py` AND its sounds; commit `5738617968a22b5d4c0d3470cfcc95559052f446` |
| Optional EPIANO / Greg Sullivan; mapped by kinwie | Wurlitzer EP200 v1.1 (1999-05-16), <http://www.sullivang.net/>, <https://github.com/sfzinstruments/GregSullivan.E-Pianos>; CC BY 3.0 <https://creativecommons.org/licenses/by/3.0/>; retuned, cut and processed by SLOOP; `LICENSES/CC-BY-3.0.txt` |

USB MIDI host control, hub enumeration, descriptor parsing, OUT transfers and the
USB0 host PHY sequence were adapted from [Felucca BSP at fdd709f](https://github.com/hugelton/felucca-bsp/tree/fdd709fd0066b878b03c144776404d63811db13e),
originally from Melodee. Copyright (C) 2026 Kerem Kilic (Ellic Studio) and Adrien
Tibi (Recursive Field Instruments). The imported portions retain MPL-2.0 as
documented in the [upstream notice](https://github.com/hugelton/felucca-bsp/blob/fdd709fd0066b878b03c144776404d63811db13e/NOTICE).
See `LICENSES/MPL-2.0.txt`, `firmware/src/usb_host.c`,
`firmware/src/usb_host_desc.h` and the host PHY notice in `firmware/hal/fm1_usb.h`.

CC0 sources are credited for provenance. EPIANO attribution and licence identification
are mandatory when sharing those samples. The optional hip-hop pack is not embedded
in the default firmware and must not be labelled entirely CC0.

The local release bundle carries full licence texts and sample credits. The site
has a licences/source page; its standalone editor includes full font notices.
The local preparation tool does not publish anything.

## FM-1 screen reader

firmware/src/announce.c and tools/gen_words.py are unmodified files from
[fm1-base](https://github.com/charlesvestal/fm1-base), copyright 2026 Charles
Vestal, under [MPL 2.0](LICENSES/MPL-2.0.txt). Their source accompanies this
distribution at those paths. The combined firmware is distributed under GPLv3.
