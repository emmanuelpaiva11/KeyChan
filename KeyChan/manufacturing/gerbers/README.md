# User-supplied Gerber and drill set — NOT a manufacturing release

Imported 31 December 2026 from `C:\Users\emman\Documents\KiCad\10.0\my epaper display pcb\Gerber`. Seven existing Gerbers and their job file were added; the two earlier drills were replaced by the supplied newer drill exports after their hashes differed. All ten destination files passed SHA-256 comparison against their supplied originals. Originals were not moved, deleted or modified; no files were re-exported and no hardware source was changed. Local `.gitattributes` disables text conversion for `.gbr`, `.gbrjob` and `.drl` files.

## Supplied inventory and SHA-256

All filenames start with `KeyChan_v1_redesign-`. This is the required basic two-layer bare-board layer inventory, not an approved fabrication specification.

| Filename suffix | Bytes | SHA-256 |
|---|---:|---|
| B_Cu.gbr | 3994 | `7815CCA0A98B87120DD0274AB9D7A549AD5B0C972EEE6336FC418353726D54F7` |
| B_Mask.gbr | 1709 | `91317C03D9F1DFAAED355B351DF9DB81129D0C24348EACE13CC3C54D94861A36` |
| B_Silkscreen.gbr | 591722 | `C283C5E7E5826B39274DF79882D183ED51F41F8D400A14C598D9D02FF2608B2F` |
| Edge_Cuts.gbr | 644 | `BB7E0CFF9781FF44382508AC6C879D7593E70DBCA025354194753669AE225712` |
| F_Cu.gbr | 12891 | `C41C5CF50D1D39E8293498452128CBBC8248BCD26C85F503FE2559A0F2F9E2FC` |
| F_Mask.gbr | 3367 | `08137E57FF8DF92208E1CB5D642EAD7D393D1B8BB947300B5D07E5E59750AD93` |
| F_Silkscreen.gbr | 32352 | `24FD85E9FBE3BBD7CE666A3F2C545AD43D1829D222971DE49EF49B1CB14D5F1C` |
| job.gbrjob | 2584 | `D9D05558EFC4408D2BF65D29FD941ABAC4AFE0C09C3DD74EC5A3ABF6E4F930EC` |
| NPTH.drl | 532 | `2D8C5274A2534CFCBDA09506CF80CCC3A9E2758AA52224D52EECD8CE26A9E1E3` |
| PTH.drl | 829 | `8DA1071A129DDF970241B6EB582B3681692E8E148C2E94DEE3EA880996CD240E` |

## Bounded CAM checks

- All seven Gerbers identify KiCad 10.0.2, the same ProjectId, `SameCoordinates,Original`, metric absolute 4.6 format and creation time `2026-12-31T18:58:42+05:30`; all end in M02. Header layer functions agree with the job inventory (job omits the profile header NP qualifier and capitalizes SolderMask differently). Copper/legend polarity is positive; solder-mask file polarity is negative.
- Job JSON references exactly the seven present Gerbers, two copper layers and 1.6mm thickness. It records default-like FR4/35um copper stackup values and `Finish: None`; these are metadata, not manufacturer-approved requirements. Paste layer names occur in stackup metadata but no paste Gerbers are supplied; stencil/assembly outputs remain absent.
- Edge.Cuts contains four connected straight segments returning to the starting point: `(134,-87)` → `(182,-87)` → `(182,-120)` → `(134,-120)` → `(134,-87)` mm. Centreline outline is closed, 48×33mm. Its 0.05mm stroke explains the job size 48.05×33.05mm; do not interpret that as a different routed board dimension.
- Explicit XY command positions on all seven layers share the same coordinate range/origin and lie inside the outline bounds. This checks command positions only, not aperture extents, mask slivers, clipping or visual artwork quality.
- Both drills identify KiCad 10.0.2, created `2026-12-31T18:58:49+05:30` (seven seconds after Gerbers), absolute metric decimal Excellon, G90/G05, layers 1–2, with separate plated/nonplated attributes. There is no cryptographic binding of drill files to the job.
- PTH: 25 round 0.300mm via hits + 2 round 0.750mm component hits = 27. All 27 centres match flashes on BOTH copper layers within 0.001mm (drills round coordinates to 0.001mm). Only the two component holes match mask flashes on both sides; this is consistent with tented vias, not an independent tenting specification.
- NPTH: 4 round 0.750mm + 4 round 2.100mm = 8 hits; all eight centres match BOTH mask layers within 0.001mm and none match copper flash centres. Four mounting centres are `(136.3,-89.2)`, `(136.3,-117.8)`, `(179.7,-89.2)`, `(179.7,-117.8)`, spacing 43.4×28.6mm. All drill centres lie within the outline. No slot/routing commands observed.
- Coordinates agree with PCB X / negative PCB Y. These checks do not validate annular ring dimensions, every aperture/macro, electrical connectivity or CAM rendering/DFM.

## Unresolved source drift and release limits

Supplied parent-folder PCB SHA-256 at this import: `2F5EFDB15A38892F27F106EB7FBA2058CFF9DA19079E7C198E00FD249334853F`. Repository `../../hardware/KeyChan_v1_redesign.kicad_pcb`: `2F5B6DC0A7482882DED2B3248B1B1F2EFA0C44915D7EEA039ED8227C8A54A402`. **They differ.** These are user-supplied exports, not certified exports of the repository PCB. Full drift extent and source-to-Gerber parity are unverified; source files were not synchronized.

No new ERC/DRC was run for this bounded CAM refresh. Earlier repository schematic netlist export succeeded; ERC had 0 errors / 2 warnings (missing XIAO footprint library and EPD_DIN wire endpoint), exit 5 with `--exit-code-violations`. Retained DRC had 0 errors / 2 U1/J1 footprint warnings / 0 unconnected pads, with ignored checks. Those reports do not certify the differing supplied PCB or these exports.

See [hardware release audit](../../docs/forge-audit-2026-12-31.md) for unresolved battery, connector, mechanical and electrical qualification. The former missing-Gerber inventory gap is now filled by this import, but this does not resolve source drift or authorize fabrication. **Not order-ready.**
