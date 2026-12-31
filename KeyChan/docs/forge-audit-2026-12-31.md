# KeyChan Forge audit — 31 December 2026

## Hardware is not ready for release

Electrical and mechanical checks remain incomplete. Firmware has been integrated and tested off-device: [source and instructions](../firmware/README.md), [build/test report](../validation/firmware-build.md). The design has no manufacturing release, purchasing quote, fit-validated enclosure or physical firmware validation. Do not connect or charge a LiPo.

Audited hardware: published main `189a015661a85ac8eb8ef63388d75853963c7e81`, integrated into local main by merge `a56bbb4411107213521297a7a8d392b2294f4fa6`. No hardware source changes were made.

Manufacturer web references were accessed 31 December 2026. Seeed evidence uses Pin Map, Strapping Pins and Specifications; Waveshare evidence uses Specifications and Precautions. Web pages are unversioned; the driver reference below is commit-pinned.

## Actual board connections

| Signal | XIAO label | GPIO | Destination |
|---|---|---:|---|
| EPD_PWR | D0 | 2 | J1.9; R4 10k pull-up to 3V3 |
| BAT_SENSE | D1 | 3 | R2/R3 midpoint; C1 to ground |
| MODE_BTN | D2 | 4 | SW2 to ground |
| ACTION_BTN | D3 | 5 | SW1 to ground |
| EPD_BUSY | D4 | 6 | J1.8 |
| EPD_RST | D5 | 7 | J1.7 |
| EPD_DC | D6 | 21 | J1.6 |
| EPD_CS | D7 | 20 | J1.5 |
| EPD_SCK | D8 | 8 | J1.4; R1 10k pull-down |
| Unconnected | D9 | 9 | Intentional NC |
| EPD_DIN | D10 | 10 | J1.3 |

J1.1=3V3; J1.2=GND. J2.1 connects to XIAO B+ and R2; J2.2 connects to ground/B−. R2/R3 are 200k/200k; C1 is 100nF. Nominal divider output is half battery voltage, with 10.5µA drain at 4.2V. This is not calibrated ADC or runtime validation. Buttons have no external pull-ups; the firmware configures internal pull-ups.

Evidence: [PCB](../hardware/KeyChan_v1_redesign.kicad_pcb), lines 1480–1622, 2615–2694, 3510–3529; [schematic](../hardware/KeyChan_v1_Schematic_Complete.kicad_sch), labels 2779–2948 and U1 4247–4381. GPIO labels checked against [Seeed pin map](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/). GPIO2/8/9 are strapping pins: attached circuitry requires reset/boot testing; a boot failure has not been demonstrated. EPD_PWR is a GPIO control, not a proven supply switch; display VCC is directly on 3V3.

## Contradictions and reproducibility issues

- J1 retains a through-hole-header library identifier, but the PCB implements nine 2×1.5mm SMD exposed pads at 2.54mm pitch, without paste apertures. The BOM now identifies J1 as a non-purchased PCB feature, not a header. Cable attachment, mapping and strain relief are unspecified.
- DS1 has `on_board yes` and no footprint/value/datasheet in the schematic, while the PCB has no DS1 footprint. The BOM now uses a single DS1 purchase row; the former duplicate EXT-DISPLAY row has been removed.
- R2, R3, R4 and C1 have reversed schematic pin/PCB pad numbering. These are nonpolar parts, so this is not a demonstrated electrical fault, but source parity is not clean.
- XIAO footprint library identifiers differ in case. Project metadata references missing `my epaper display pcb.kicad_sch`; schematic and project basenames differ. Native schematic/PCB parity is not established.
- No separate TP4056 exists in the current design. Obsolete local/generated SuperMini/TP4056 libraries are not validated parts and must not be reused.
- The [BOM sourcing pass](bom-sourcing.md) adds exact product links for seven of eight purchased component types, with proposed MPNs clearly distinguished from qualified fits. BAT1 now has an owner-selected WLY402035 seller link, replacing the former 253030 target; battery qualification remains incomplete. USD costs, PCB and enclosure fabrication quotes are absent.
- At the audited hardware revision, firmware and manufacturing/mechanical exports were absent. Firmware and a [user-supplied Gerber/drill set](../manufacturing/gerbers/README.md) are now included. The export source PCB differs from the repository PCB; source parity and fabrication release remain unverified. A native mechanical assembly and validated STEP exports are still absent.

## Verified geometry and missing fit data

PCB: two copper layers, 1.6mm thickness; 48×33mm rectangular Edge.Cuts from (134,87) to (182,120). Four 2.1mm NPTH centres: (136.3,89.2), (179.7,89.2), (136.3,117.8), (179.7,117.8); spacing 43.4×28.6mm. See PCB lines 10103–10112 and mounting footprints. No explicit stackup/material/copper-weight/finish specification was established. Switch actuator drawings extend 0.75mm beyond the top board edge; enclosure access must account for this. J2 is back-mounted and needs a verified mated connector/lead envelope. The XIAO STEP model uses an absolute Downloads path, so component-model portability/alignment is not established. CAD import and STEP round-trip have not been tested.

[Waveshare documentation](https://docs.waveshare.com/1.54inch_e-Paper_E) confirms SKU35486 module outline 48×33mm, 240×240 Spectra 6, and 27s advertised full refresh. The raw panel is 37.32×31.8×0.85mm: 0.85mm is NOT the assembled module thickness. Matching outer dimensions do not establish mounting compatibility.

The [official ESP32 driver](https://github.com/waveshareteam/1.54inch_e-Paper_E/tree/c47e06cfe0e156e765216183837ad49ad8538c02/example/ESP32) exists; its default GPIOs are not the XIAO map. Its DEV_Config drives PWR high at initialization and low at exit. Controller model was not established. Manufacturer guidance recommends a minimum 180-second refresh interval and sleeping/power removal between updates. Do not promise partial refresh, instant button updates or assembled-device current from panel figures.

## Required before hardware release

1. Exact protected battery manufacturer/part and datasheet: finished pack dimensions including PCM/tabs/leads, connector polarity, charge voltage/current/temperature, discharge limits and protection thresholds. The target code/capacity is not a verified product or dimensional drawing. Seeed documents 380mA fast/40mA trickle charging; suitability for this pack is unknown.
2. Exact XIAO board revision and underside battery-pad drawing; verify custom B+/B− land geometry, solder access and power path.
3. Authoritative display connector cavity-to-signal mapping, orientation and cable termination onto J1, plus PWR function and boot-loading check. Logical signal names alone do not validate the cable.
4. Dimensioned module mounting drawing or measured sample: hole centres/diameters, full Z envelope, connector/cable exit and clearances; final battery envelope and enclosure stack arrangement.
5. Exact switch/passive/connector choices and supplier listings; fabrication specification and actual PCB/printing quotes.

## Validation status

Netlist export succeeded with KiCad CLI 10.0.2. The retained [ERC report](../validation/kicad-erc.rpt) and [DRC report](../validation/kicad-drc.rpt) record the following results.

- ERC: **0 errors, 2 warnings**: missing `XIAO_ESP32C3` footprint library and an unconnected wire endpoint at (172.72,93.98), on the EPD_DIN/U1 D10 connection. This warning requires investigation; schematic connectivity is not fully validated.
- DRC: **0 errors, 2 warnings, 0 unconnected pads**: U1 and J1 differ from their library footprints; both marked local overrides.
- Both commands used `--exit-code-violations` and exited **5**, because warnings were included. These are not clean checks. Reports also enumerate ignored checks; the result covers configured checks, not every possible rule.
- Reproduce in PowerShell from the repository root (KiCad libraries/configuration may affect library warnings):

```powershell
$kicad = "C:\Program Files\KiCad\10.0\bin\kicad-cli.exe"
& $kicad version
& $kicad sch erc --exit-code-violations -o KeyChan/validation/kicad-erc.rpt KeyChan/hardware/KeyChan_v1_Schematic_Complete.kicad_sch
# Record $LASTEXITCODE immediately; observed 5.
& $kicad pcb drc --exit-code-violations -o KeyChan/validation/kicad-drc.rpt KeyChan/hardware/KeyChan_v1_redesign.kicad_pcb
# Record $LASTEXITCODE immediately; observed 5.
```

No hardware source was edited to suppress warnings. Manual net extraction establishes intended mappings, not an all-clear or native schematic/PCB parity.

Firmware target compilation and native debounce/scheduling/framebuffer/driver tests passed; see the [build report](../validation/firmware-build.md) for versions, sizes, warning and limitations. Flashing, physical display/button/ADC tests, Gerber export/alignment/drill verification, CAD interference/fit checks, and physical power/charging/boot/thermal/battery tests have not been run.

## Forge checklist

| Requirement | Status | Evidence / gap |
|---|---|---|
| 1 Functional firmware in repository | Not hardware-tested | Firmware source integrated and target-build tested; physical operation not validated |
| 2 Direct purchase link for every BOM item | Incomplete | All eight electronic component types have assigned links, including the owner-selected BAT1; battery qualification remains incomplete. Fabrication/mechanical/termination purchases remain undefined; see [sourcing notes](bom-sourcing.md) |
| 3 Quantities, unit and total USD costs | FAIL | Verified costs/totals absent |
| 4 PCB and applicable printing costs | FAIL | Quotes absent; enclosure undefined |
| 5 Committed Gerbers and drills | Files present; source parity unverified | Seven supplied Gerbers, two drill files and job metadata imported; see [CAM checks and source drift](../manufacturing/gerbers/README.md). Not a manufacturing release |
| 6 Editable complete mechanical CAD | FAIL | No native assembly |
| 7 Accurate PCB/display/battery integration | Not validated | Required geometry/pack missing |
| 8 README motivation, assembly and flashing | FAIL | Motivation/build/conditional flashing documented; final safe assembly remains blocked |
| 9 Authentic project cover photograph/render | PASS | Existing tracked PCB render inspected against project layout and linked at README top; not a physical prototype or full assembly; Forge acceptance not adjudicated |

The project does not yet meet all Forge requirements; this audit is not Forge approval.
