# KeyChan

KeyChan is a compact, custom-built keychain centred around a colour e-paper display. The goal is to make a small device that can show useful information while using the display's ability to retain an image without continuous power.

I'm developing the hardware from the PCB up. The current design uses a Seeed Studio XIAO ESP32-C3, a Waveshare Spectra 6 e-paper module, two tactile buttons and a rechargeable LiPo battery.

> **Project status:** The custom PCB has been routed and has passed the latest recorded KiCad DRC run with 0 errors and 0 unconnected items. Two footprint/library warnings were recorded for custom footprint edits. The board has not yet been manufactured or validated on physical hardware. Electrical, mechanical and manufacturing checks are still pending, so this is not yet a production-ready design.

## Current hardware

| Part | Current choice |
|---|---|
| Main controller | Seeed Studio XIAO ESP32-C3 |
| Display | Waveshare 1.54-inch E-Paper Module (E), Spectra 6, SKU 35486 |
| Display resolution | 240 × 240 |
| Display module size | Approximately 48 × 33 mm |
| Battery target | 1S LiPo, 3.7 V nominal, 4.2 V fully charged, 500 mAh, 253030 (25 × 30 × 3 mm) |
| Battery connector | JST-PH 2.0 mm, 2-pin |
| Controls | Two SMD tactile switches |
| PCB | Custom two-layer board designed in KiCad |

The battery details are the current design target, not a confirmed purchased part. The exact battery part number, protection details and maximum permitted charge current must be checked against its datasheet. The charging and power circuitry also need to be verified against the final schematic before connecting a battery.

## PCB design and progress

The board is being kept compact while making room for the display connection, battery and controls.

- The XIAO ESP32-C3 is integrated into the custom PCB.
- The design includes a nine-signal interface for the external e-paper display module. The exact physical connector or solder-pad implementation and cable mapping must be confirmed against the latest PCB before fabrication.
- The battery connector is placed on the back of the PCB so the battery can sit inside the enclosure.
- Two tactile switches are positioned near the board edge.
- Four mounting holes have been added provisionally. Their positions and diameter still need to be checked against the display's dimensioned mechanical drawing.
- The board is routed on two copper layers.
- A custom KEYCHAN graphic has been added to the silkscreen. The lettering was converted to paths in Inkscape before importing the SVG into KiCad.

A clean DRC report is useful, but it does not prove that the board is electrically safe, mechanically compatible or ready to manufacture. The custom footprints, display wiring, power path, battery clearances and mounting geometry all need separate review.

## Remaining work

1. Verify the custom XIAO and display-interface footprints against the actual components.
2. Confirm the display connector implementation, signal order and cable wiring.
3. Verify the display mounting-hole positions and clearances using the manufacturer's mechanical drawing.
4. Review the battery charging, protection and power circuitry against the selected battery's datasheet.
5. Reconcile the BOM with the current schematic and exact orderable parts, including the external display and battery.
6. Export the PCB as a STEP model and design the sandwich-style enclosure in FreeCAD.
7. Check the battery pocket, connector space, component heights and all mechanical clearances.
8. Develop and test the ESP32-C3 firmware, starting with basic controls and display communication.
9. Run final electrical, mechanical and manufacturing checks before ordering the PCB.

## Enclosure direction

The planned enclosure is a sandwich-style assembly:

1. Front bezel with a window for the e-paper display.
2. E-paper display module.
3. Custom PCB.
4. Protected battery compartment with room for the connector and wires.
5. Rear cover.

The battery must not be compressed or pressed against solder joints, sharp edges, screws or other hard components. The enclosure dimensions will be finalized after the PCB and display fit are verified.

## Repository contents

- [PCB design progress](KeyChan/docs/pcb-design-progress-2026-12-13.md) — notes on the recent footprint, routing and silkscreen work.
- [Hardware folder](KeyChan/hardware/) — KiCad-related project files and hardware resources currently in the repository.
- [BOM](KeyChan/BOM.csv) — an older parts list; it is not yet the authoritative purchasing BOM for the current revision.
- [Build guide](KeyChan/docs/build-guide.md) — earlier assembly notes; check against the current schematic and hardware before following them.
- [BLE protocol notes](KeyChan/docs/ble-protocol.md) — an earlier protocol draft; it has not been implemented or hardware-tested.

## Earlier design choices

Some older project notes refer to a GoodDisplay 400 × 400 panel, an ESP32-C3 SuperMini, a 50 mAh battery and a TP4056 charging module. These were earlier design choices and do not describe the current hardware direction.

The current design direction is the Waveshare 240 × 240 Spectra 6 module, XIAO ESP32-C3 and 500 mAh 1S LiPo target listed above. Older notes are retained as project history and should not be treated as current assembly or purchasing instructions without verification.

---

Built as a Hack Club Forge project.
