# KeyChan

![KeyChan custom PCB render](visuals/image_4_display.png)

*Existing project CAD render, not a photograph or a fit-validated complete assembly.*

KeyChan is a compact, custom-built keychain centred around a colour e-paper display. The goal is to make a small device that can show useful information while using the display's ability to retain an image without continuous power.

I'm developing the hardware from the PCB up. The current design uses a Seeed Studio XIAO ESP32-C3, a Waveshare Spectra 6 e-paper module, two tactile buttons and a rechargeable LiPo battery.

> **Project status:** Routed; development firmware is implemented and target-build tested, but fabrication and hardware validation remain blocked. KiCad 10.0.2 reports 0 DRC errors, 2 footprint warnings and 0 unconnected pads; ERC reports 0 errors and 2 warnings, including an unconnected wire endpoint. These are not clean checks or proof of schematic/PCB parity. The board has not been manufactured or physically validated. See the retained [ERC](KeyChan/validation/kicad-erc.rpt) and [DRC](KeyChan/validation/kicad-drc.rpt) reports.

## Audit and build status

The [31 December audit and Forge checklist](KeyChan/docs/forge-audit-2026-12-31.md) records the actual GPIO map, battery divider, source discrepancies and required evidence. **Off-device firmware development has resumed; electrical and mechanical release gates remain open. Do not connect or charge a LiPo or order this PCB as a released design.**

### Assembly

A safe final assembly procedure is not available yet. J1 is nine exposed solder pads, not a fitted header; its cable termination and cavity mapping must be established first. The XIAO underside battery lands, exact protected battery charge rating/polarity, and display mounting/Z dimensions also require verification. Do not infer fit from the matching 48 × 33 mm board/module outline.

### Firmware and flashing

The [firmware project](KeyChan/firmware/README.md) integrates a pinned subset of Waveshare’s official SKU35486 driver with KeyChan’s audited GPIO map. It renders an original text page and six-color test page, reads both debounced buttons, coalesces update requests, limits refreshes to at least 180 seconds after each completed attempt, and adds finite BUSY timeouts and USB serial diagnostics. The initial page waits 180 seconds after boot. MODE selects a page; ACTION requests an update.

Build from the repository root using Arduino CLI and ESP32 core **3.3.11**:

```powershell
arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32C3:CDCOnBoot=default --warnings all --build-path KeyChan/firmware/.build/target KeyChan/firmware/KeyChanDemo
```

USB CDC must be enabled because GPIO20/21 are display pins, not available for UART logging. See the [firmware README](KeyChan/firmware/README.md) for dependencies, conditional flashing instructions and operation, [upstream attribution](KeyChan/firmware/UPSTREAM.md), and [build/test report](KeyChan/validation/firmware-build.md).

Target compilation and native logic/driver tests have passed; no flashing or physical display/button test has been performed. READY means BUSY waits completed, not proof of a visible image or even a connected display. Battery metering, BLE, MCU deep sleep and daily/storage refresh automation are not implemented.

### Manufacturing and mechanical files

The [KiCad source files](KeyChan/hardware/) are present. Gerbers, drills, editable enclosure assembly and STEP exports have not been generated or validated. The [BOM](KeyChan/BOM.csv) remains an identification list, not an approved purchasing BOM or complete USD budget.

## Project visuals

### Circuit schematic
![KeyChan circuit schematic](visuals/image_2_schematic.png)

### PCB layout
![KeyChan PCB layout](visuals/image_3_pcb.png)

### 3D board render
![KeyChan 3D board render](visuals/image_4_display.png)

### Reverse-side 3D render
![KeyChan reverse-side 3D render](visuals/image_5_schematic.png)

## Current hardware

| Part | Current choice |
|---|---|
| Main controller | Seeed Studio XIAO ESP32-C3 |
| Display | Waveshare 1.54-inch E-Paper Module (E), Spectra 6, SKU 35486 |
| Display resolution | 240 × 240 |
| Display module size | Approximately 48 × 33 mm |
| Battery target | 1S LiPo, 3.7 V nominal, 4.2 V fully charged, 500 mAh, 253030 target; finished pack dimensions unverified |
| Battery connector | JST-PH 2.0 mm, 2-pin |
| Controls | Two SMD tactile switches |
| PCB | Custom two-layer board designed in KiCad |

The battery details are the current design target, not a confirmed purchased part. The exact battery part number, protection details and maximum permitted charge current must be checked against its datasheet. The charging and power circuitry also need to be verified against the final schematic before connecting a battery.

## PCB design and progress

The board is being kept compact while making room for the display connection, battery and controls.

- The XIAO ESP32-C3 is integrated into the custom PCB.
- J1 implements the nine-pad external display interface as exposed solder pads, despite its inherited header library name. Cable mapping, attachment and strain relief remain unverified.
- The battery connector is placed on the back of the PCB so the battery can sit inside the enclosure.
- Two tactile switches are positioned near the board edge.
- Four mounting holes have been added provisionally. Their positions and diameter still need to be checked against the display's dimensioned mechanical drawing.
- The board is routed on two copper layers.
- Custom KeyChan lettering is present on the silkscreen.

A clean DRC report is useful, but it does not prove that the board is electrically safe, mechanically compatible or ready to manufacture. The custom footprints, display wiring, power path, battery clearances and mounting geometry all need separate review.

## Repository contents

- [Audit and validation status](KeyChan/docs/forge-audit-2026-12-31.md) — verified connections, discrepancies, resume conditions and all nine Forge criteria.
- [Hardware folder](KeyChan/hardware/) — KiCad-related project files and hardware resources currently in the repository.
- [BOM](KeyChan/BOM.csv) — an older parts list; it is not yet the authoritative purchasing BOM for the current revision.
- Earlier build-guide and BLE-protocol documents are absent from current main; BLE has not been implemented or hardware-tested.

## Earlier design choices

Some older project notes refer to a GoodDisplay 400 × 400 panel, an ESP32-C3 SuperMini, a 50 mAh battery and a TP4056 charging module. These were earlier design choices and do not describe the current hardware direction.

The current design direction is the Waveshare 240 × 240 Spectra 6 module, XIAO ESP32-C3 and 500 mAh 1S LiPo target listed above. Older notes are retained as project history and should not be treated as current assembly or purchasing instructions without verification.

---

Built as a Hack Club Forge project.

[https://forge.hackclub.com/projects/5101](https://forge.hackclub.com/projects/5101)
