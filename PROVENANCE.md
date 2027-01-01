# piterfly — distribution-tree provenance

Piterfly 1.3.0 public source export prepared on 2027-01-01. It includes the 6+2 track layout, FUNB projects, a named-song library and USB MIDI routing to six ports of a powered hub.

This tree derives from `piotrwozniak/fm1-piterfly`, private source commit
`b920aaf380bdfe80b822773099f91861a2d32aed`. That project modifies SLOOP 2.8.5,
upstream commit `bac9c05ea7627449405aa10e48da21d75b6c8c56` from
<https://github.com/isod89/sloop-fm1>, based on Felucca by Leo Kuroshita
(@kurogedelic), Hügelton Instruments. The initial export was a plain source directory, without a Git repository or copied .git.
No inherited Git objects, branches, remotes, tags or reflogs are included. This does
not change authorship or erase the origin of the code.

`PUBLIC_EXPORT.json` records every excluded path and hash, the original hashes
and executable bits of retained files, and the exact private origin commit.
It contains metadata, not the excluded artwork. The finished release archive's
`SOURCE_MANIFEST.json` identifies the final build inputs after the changes below.
SOURCE_INPUTS.json records the reviewed source inventory independently of Git.

## Initial distribution adaptations (1.0.0)

- Exclude 46 historical artwork/proposal files: inherited SLOOP logos, upstream
  screenshots, pre-replacement granular proposals and two historical comparisons.
- Exclude 15 generated upstream site/firmware files. Rebuild the site from `web/`
  and firmware from this tree. Do not reuse the old precompiled browser preview.
- Keep the dated audit and its raw captures private. Current licence conclusions
  and the primary evidence links below replace references to those captures.
- Replace the two documentation comparisons with schematic legacy layouts rendered
  by `tools/render_ui_docs.c` using only the current GPL icon atlas. They illustrate
  step visibility, not an authentic historical device screenshot. Captions in
  English, Polish and Spanish identify this distinction.
- Remove links to excluded artwork without removing feature explanations or credits.
- Seal preferred source paths, hashes and executable bits in SOURCE_INPUTS.json,
  independently of Git. Reject changed/unlisted sources, nested Git metadata, excluded paths and
  known historical image hashes. Copy only listed documentation images.
- Update the distribution notices to distinguish this clean tree from the private
  historical repository. No licence for excluded material is inferred or granted.

The original 1.0.0 export kept firmware, HAL, loader, DSP algorithms, sounds and
their build generators unchanged from the origin commit. The 1.0.1 identity-only
changes are recorded below; DSP, sound data and flash layout remain unchanged. The GPL SLOOP logo-generation code remains in
`tools/gen_logo.py`; the default build uses only its piterfly splash compiler and
`assets/piterfly/arcade-source.png`. Old artwork outputs are not shipped.

## Evidence and rights retained

- New atlas: commit `27cc86fe8f8bb43a35a6a987d70029515748e743` in the private
  project; `tools/gen_pixel_icons.py`, `assets/icons-LICENSE.txt`, and
  `tests/pixel_icons_test.py` provide editable source and reproducibility checks.
- piterfly artwork: owner declaration and GPL-3.0-only choice of 2026-11-08 in
  `assets/piterfly/LICENSE.txt`; `arcade-source.png` is retained.
- Historical reservation: `LICENSES/Felucca-legacy-notice.txt`, unchanged. It is
  preserved as an original notice, not applied to the replacement icon atlas.
- Old atlas removal: <https://github.com/hugelton/Felucca/commit/727f272015da26eb2d0291bd652eba28ff57cb37>.
- Explicit CC0 dedication for the wave generator AND generated sounds:
  <https://github.com/hugelton/Felucca/commit/5738617968a22b5d4c0d3470cfcc95559052f446>.
- Sample sources: `assets/samples-cc0/ATTRIBUTION.txt`, both sample-pack CREDITS
  files, `THIRD_PARTY_NOTICES.md` and the full licence texts in `LICENSES/`.
- The optional EPIANO files remain CC-BY-3.0, with the Greg Sullivan / kinwie
  attribution and adaptation information. They are not relabelled CC0 or GPL.
- Three Apache-2.0 JieLi SDK package inputs are included in release sources with
  the pinned tag, hashes and licence. The proprietary-toolchain distribution
  status remains unestablished; the toolchain itself is not bundled.

## Verification boundary

A local clean build, archive inventory and host tests establish technical checks,
not hardware timing, power-cut recovery or a new grant from any third-party author.
The selected public site base URL is `https://piotrwozniak.github.io/piterfly/`.
The offline editor points to that destination. Selecting this URL does not enable
GitHub Pages, upload files or change repository visibility. Deployment still
requires a separate instruction; see docs/DEPLOYMENT.md. The original private
repository is not modified.

## New private source repository

On 2026-11-09 the owner requested a new private repository at
<https://github.com/piotrwozniak/piterfly>, initialized on `main` with one fresh
root commit. No inherited Git objects or history are imported. `PUBLIC_EXPORT.json`
records the earlier export operation, before this new repository was initialized.
The browser-preview correction is included (also recorded as `dec83e9` in the
original private project); all original authorship and licence notices remain.

The inventory tool excludes the new root `.git` directory from source archives,
and still rejects nested Git metadata and symlinks. `build/`, caches, virtual
environments and local dependency directories are ignored by Git.
Existing validated firmware/source/licence bundles and checksums stay unchanged
under `build/releases/piterfly-1.0.0-validated/` for a later Release; they predate
the repository housekeeping changes and are not committed. Re-seal the current
sources and rebuild browser audio before preparing any future release bundle.
No Release, GitHub Pages deployment or public visibility is enabled by this step.

## Piterfly 1.0.1 identity candidate — 2026-11-09

The local 1.0.1 candidate replaces the shared `FM-1_910` identity with
`FM-1_1120101`, checked free using the Firmware Hub submit-page checker. The
application, package and `ota-` loader share the product defined in version.h.
Updater resume filters now recognize this exact long identity as well as legacy
Felucca loaders. Tests cover the 1.0.0/new-loader transition and the reverse path.
No storage/data-layout change or audio-engine change accompanies the identity
change. See [the 1.0.1 notes](docs/RELEASE-1.0.1.md) for format limits and device
qualification still required. Published 1.0.0 tags and assets stay unchanged.

## Piterfly 1.1.0

Seven synth tracks plus drums, FUN9/protocol 17, selective DUCK, measured dual-core granular balancing and native FM-1 documentation are carried from the current development tree. The public identity, updater compatibility, sealed source inventory and exact-release Pages pipeline introduced in 1.0.1 are retained. The USB MIDI names are piterfly and piterfly Update. Promotional media and private development history remain outside the public source export.

## Version 1.2.2

Adds the approved HOME sound identity/position rail, retains LEVEL/STEPS/PAN through live and ordinary pattern selection, and respects the longest LEN/DIV loop. The FUNB/PER4/protocol-19 formats and 6+2 layout are unchanged. Control/render functions are outlined for flash fit. Current 1.2.2 screenshots are rendered by tools/preview_home_sound.c; historical images remain. Physical FM-1 acceptance remains pending.

## Version 1.2.3

Replaces the HOME instrument outline with the approved full-width central line and raises the marker three pixels clear of the first track frame. Audio, control and storage code is unchanged. Targeted ASan/UBSan UI/persistence checks and exact pixel comparison cover this visual patch.

## Version 1.2.5

Restores the complete original HOME geometry from 1.2.0: 36-pixel rows at y=40, original step sizes, text positions and footer. Removes the 24-pixel strip introduced in 1.2.2 and retained in 1.2.3. Adds only the instrument line/block in empty header rows 35–37. Exact pixel comparison covers the rest of the screen across eight tracks, two palettes and four play/record states. Parameter recall fixes remain.

## Version 1.2.6

The working loop is saved after track clears. NEW SONG clears the working project and keeps the named library available. The SONG order shows a pattern-coloured outline around the selected row. The release includes two examples captured from the firmware renderer.

## Version 1.2.7

Adds USB MIDI Host output and the USB menu. The host implementation includes MPL-2.0 portions from the Felucca BSP and Melodee. Attribution and source references are in THIRD_PARTY_NOTICES.md and LICENSING.md. Duplicate factory SYN drum definitions share storage. The limits and formats for projects and the song library are retained.

## Version 1.2.9

Adds six-port USB MIDI Host routing and shares USB payload memory between host and device modes. The icon atlas shares identical pixel rows. The release includes firmware-rendered USB menu screenshots and retains the project and editor formats.

## Version 1.3.0

Adds English screen descriptions over USB MIDI. The two unmodified fm1-base files by Charles Vestal are covered by MPL-2.0. See THIRD_PARTY_NOTICES.md and docs/ACCESSIBILITY-AUDIT.md for attribution, revisions, host measurements and outstanding device tests. The browser reader runs separately. The Tonitor measurement script requires an external checkout and ships no Tonitor assets.
