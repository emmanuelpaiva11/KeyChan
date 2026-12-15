# KeyChan

KeyChan is a small, custom-built keychain project centred around a colour e-paper display. The idea is simple: make a tiny device that can show useful bits of information on a screen that keeps its image even when the device is asleep.

I'm building the hardware from the PCB up. The current focus has been getting the display, XIAO ESP32-C3, buttons and battery connection onto a compact board. Firmware and the enclosure are the next big parts of the project.

> **Project status:** PCB design is complete\. The board has been routed and the latest KiCad DRC check showed 0 errors and 0 unconnected items, with 2 footprint/library warnings from intentional custom footprint edits\. The design has not yet been manufactured or tested on physical hardware - ready for production.

## Current hardware

| Part | Current choice |
|---|---|
| Main controller | Seeed Studio XIAO ESP32-C3 |
| Display | Waveshare 1.54-inch E-Paper Module (E), Spectra 6, SKU 35486 |
| Display resolution | 240 × 240 |
| Display module size | Approximately 48 × 33 mm |
| Battery | 1S LiPo, 3.7 V nominal, 500 mAh, 253030 |
| Battery connector | JST-PH 2.0 mm, 2-pin |
| Controls | Two SMD tactile switches |
| PCB | Custom two-layer board designed in KiCad |

The battery specification is a design target. The charging and protection arrangement still needs to be checked against the final circuit and the battery's datasheet before the board is powered.

## PCB progress

A lot of the recent work has been about making the parts fit together without making the board unnecessarily bulky.

- The XIAO ESP32-C3 is integrated into the custom PCB.
- The display connection uses a custom row of nine SMD solder pads instead of a bulky board-mounted header. The plan is to bring the display cable to these pads and solder its stripped, tinned wires there.
- The battery connector is on the back of the PCB so the battery connection can sit inside the enclosure.
- Two tactile switches are placed near the board edge.
- Four mounting holes have been added as a starting point. Their positions and diameter still need to be checked against the display's dimensioned mechanical drawing.
- The board has been routed on two copper layers.
- A custom KEYCHAN graphic has been added to the silkscreen. I used Inkscape to convert the lettering to paths before bringing the SVG into KiCad, which solved the issue where the graphics imported but the text did not.

The latest DRC result is encouraging, but it is not the same as proving that the board is ready to order. Mechanical fit, cable pin mapping, power circuitry and clearances still need checking.

## What I'm working on next

1. Finish reviewing the PCB silkscreen and both board sides.
2. Confirm the display mounting-hole measurements and cable wiring.
3. Export the PCB as a STEP model and design the sandwich-style enclosure in FreeCAD.
4. Check the battery pocket, connector space and component clearances.
5. Reconcile the BOM with the actual schematic and selected parts.
6. Start the ESP32-C3 firmware and test the display once the hardware is available.
7. Run the final design checks before generating manufacturing files.

## Enclosure direction

The current plan is a sandwich-style case:

1. A front bezel with a window for the e-paper display.
2. The display module.
3. The PCB.
4. A protected space for the LiPo battery and its connector.
5. A rear cover.

The battery must have room without being squeezed or pressed against solder joints, sharp edges or screws.

## Repository layout

- [PCB design progress](KeyChan/docs/pcb-design-progress-2026-12-13.md) — notes on the recent footprint, routing and silkscreen work.
- [Hardware folder](KeyChan/hardware/) — current KiCad-related project files.
- [Project journal](KeyChan/JOURNAL.md) — earlier project notes.
- [BOM](KeyChan/BOM.csv) — older parts list; it still needs to be reconciled with the current hardware.
- [Build guide](KeyChan/docs/build-guide.md) — older instructions; do not use it as the current assembly guide yet.
- [BLE protocol notes](KeyChan/docs/ble-protocol.md) — an earlier protocol draft, not implemented or hardware-tested yet.

## A note about older project files

Some of the original project notes describe a GoodDisplay 400 × 400 panel, an ESP32-C3 SuperMini, a 50 mAh battery and a TP4056 module. Those were earlier choices. The current design direction is the Waveshare 240 × 240 Spectra 6 module, XIAO ESP32-C3 and 500 mAh battery listed above.

I'm keeping the earlier notes for project history, but they should not be treated as the current parts list or assembly instructions until they are updated.

---

Built as a Hack Club Forge project.
