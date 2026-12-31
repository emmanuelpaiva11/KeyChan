# Partial fabrication import — NOT a manufacturing release

Imported 31 December 2026 from `C:\Users\emman\Documents\KiCad\10.0\my epaper display pcb`. Originals remain unchanged. Only the two existing drill exports were copied, preserving filenames and bytes; SHA-256 source/destination comparisons passed. No Gerbers were generated and no hardware source was changed.

## Inventory

| File | Bytes | SHA-256 |
|---|---:|---|
| KeyChan_v1_redesign-PTH.drl | 829 | `43B9D33836DA263393E6A85031EAF1DAF921709E91F435E7AD2251B089B1BC00` |
| KeyChan_v1_redesign-NPTH.drl | 532 | `0ACF21DECEDD4D27B22EDFACA7CF92C042391E09CDE8B06D5FC6D9247D8CDADC` |

Both headers identify KiCad 10.0.2, created `2026-12-31T18:33:15+05:30`, absolute metric decimal Excellon, G90/G05, layers 1–2; separate plated/nonplated FileFunction attributes. Original/preserved modification times: PTH `2026-12-31T18:33:15.6994286+05:30`; NPTH `2026-12-31T18:33:15.7014298+05:30`.

- PTH: 25 round 0.300mm via hits, 2 round 0.750mm component hits (27 total).
- NPTH: 4 round 0.750mm component hits, 4 round 2.100mm mounting hits (8 total). No slot/routing commands observed.
- Drill coordinates use X=PCB X, Y=negative PCB Y. Sample source via `(158.75,89.75)` agrees with PTH `(158.75,-89.75)`. Mounting centres `(136.3,-89.2)`, `(136.3,-117.8)`, `(179.7,-89.2)`, `(179.7,-117.8)` agree with audited PCB geometry under that transform: 43.4×28.6mm spacing.
- Source PCB Edge.Cuts rectangle is `(134,87)`–`(182,120)`, 48×33mm; all drill centres lie within those bounds after the Y transform. This is a numeric sanity check, not a complete pad-by-pad drill/annular-ring or CAM overlay validation.

## Missing / blocked

A recursive filename/extension inventory of the supplied folder (including the `.history` working files, excluding Git object storage) found only these two fabrication files; no Gerber, Gerber job or fabrication archive was present. Missing: F.Cu, B.Cu, F.Mask, B.Mask, Edge.Cuts, and intended silkscreen Gerbers. Paste layers are also absent if a stencil is wanted. There is no complete fabrication set or layer-to-drill overlay to inspect.

Source PCB SHA-256: `807612C8E67128368C28D796021F4F2B4327780481BE90E74E8F0CCD4799EC2C`. Repository `../../hardware/KeyChan_v1_redesign.kicad_pcb` SHA-256 at import: `2F5B6DC0A7482882DED2B3248B1B1F2EFA0C44915D7EEA039ED8227C8A54A402`. **They differ.** Text diff shows changed B.SilkS polygon geometry/UUIDs, but the full extent of drift was not certified. These exports must not be represented as verified exports of the repository PCB. The supplied PCB was not copied.

## Validation limits

Repository schematic netlist export succeeded (exit 0). ERC rerun: 0 errors, 2 warnings, exit 5 with `--exit-code-violations`: missing XIAO_ESP32C3 footprint library and an unconnected wire endpoint at `(172.72,93.98)` on EPD_DIN. Netlist existence is not complete MCU connectivity verification. Existing retained DRC report (not rerun for this import): 0 errors, 2 footprint-mismatch warnings (U1/J1), 0 unconnected pads; configured ignored checks still apply. No electrical changes were made; no new connectivity or source parity certification is claimed.

See [hardware release audit](../../docs/forge-audit-2026-12-31.md) for unresolved battery, connector, mechanical and electrical qualification issues. This partial import does not supersede those findings and is **not order-ready**.
