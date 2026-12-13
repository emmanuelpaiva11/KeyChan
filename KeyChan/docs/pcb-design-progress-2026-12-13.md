# KeyChan v1 — PCB Design Progress (2026-12-13)

## Current hardware direction

This document records the current PCB design direction. It supersedes older component assumptions where they conflict, but does not delete the earlier project history.

- **MCU:** Seeed Studio XIAO ESP32-C3
- **Display:** Waveshare 1.54-inch E-Paper Module (E), Spectra 6, SKU 35486
- **Display resolution:** 240 × 240
- **Display module outline:** approximately 48 × 33 mm
- **Battery target:** 1S LiPo, 3.7 V nominal / 4.2 V full, 500 mAh, 253030 (25 × 30 × 3 mm), JST-PH 2.0 mm, integrated protection circuit
- **Controls:** two SMD tactile switches
- **PCB:** custom two-layer KiCad design

> Note: Older README/BOM/build-guide entries still describe a different configuration (GoodDisplay 400 × 400, ESP32-C3 SuperMini, 50 mAh cell and TP4056 module). Treat those entries as legacy until the BOM and build guide are reconciled with the current design.

## PCB work completed

- Established a compact PCB layout around the display module's 48 × 33 mm outline.
- Integrated the XIAO ESP32-C3 footprint and supporting components.
- Modified the XIAO footprint to represent its underside battery contacts separately from its GPIO castellated pads. The battery contact pads were returned to the intended SMD configuration after temporary geometry changes used during inspection.
- Placed two tactile switches near the board edge and checked their orientation in the 3D viewer.
- Changed the display interface from a conventional bulky 1×9 header concept to a custom nine-pad SMD cable-termination footprint. The intended cable is to mate with the Waveshare module at one end and have stripped/tinned conductors soldered to the PCB pads at the other.
- Retained the nine display signal assignments: +3V3, GND, EPD_DIN, EPD_SCK, EPD_CS, EPD_DC, EPD_RST, EPD_BUSY and EPD_PWR. VCC and EPD_PWR are distinct signals.
- Positioned the battery connector on the PCB backside to support an internal battery connection in the planned sandwich enclosure.
- Added four 2.1 mm non-plated mounting-hole footprints as a provisional mechanical layout.
- Adjusted nearby copper routing where the first mounting-hole placement conflicted with existing tracks.
- Added a custom monochrome KEYCHAN cyberpunk / retro-terminal SVG logo to the PCB silkscreen. SVG text was converted to paths in Inkscape before import into KiCad so the lettering imported as vector graphics.

## Latest reported DRC result

The latest screenshot showed:
- 0 DRC errors
- 0 unconnected items
- 2 footprint/library mismatch warnings
- 5 ignored tests

The two warnings relate to deliberate custom modifications to J1 (display cable solder pads) and U1 (XIAO ESP32-C3 footprint). The custom footprints should not be overwritten by updating them from the default library without first preserving the changes.

A clean DRC result does not prove mechanical fit, electrical safety, or manufacturing readiness.

## Mechanical design direction

The selected enclosure concept is a sandwich-style assembly:
1. Front bezel with the e-paper viewing window.
2. Display module.
3. PCB and components.
4. Internal LiPo battery compartment.
5. Rear shell / removable access cover.

The battery must not be compressed, punctured, or pressed against sharp solder joints or board edges. The battery and connector clearances must be checked in the mechanical model.

## Open verification items

- Confirm all four mounting-hole centre coordinates and drill diameter against a dimensioned Waveshare mechanical drawing or a verified module measurement. The current coordinates were estimated from the available drawing and are **not manufacturing-confirmed**.
- Verify the display cable conductor-to-pad mapping with documentation and continuity testing before powering the assembly.
- Recheck the exact XIAO GPIO mapping against the current schematic and board nets before writing firmware.
- Verify battery charging / protection architecture and maximum safe charge current against the selected battery and actual circuit.
- Inspect clearances, exposed pads, silkscreen limits, board thickness, component heights and enclosure tolerances in 3D.
- Reconcile the legacy README, BOM and build guide with the current hardware before publishing manufacturing instructions.
- Export and inspect fabrication outputs only after mechanical and electrical checks are complete.

## Next development stages

1. Finish PCB silkscreen and review both board sides.
2. Verify mechanical mounting dimensions.
3. Export the PCB STEP model and build the sandwich enclosure in FreeCAD.
4. Reconcile the BOM and schematic with the actual current design.
5. Prepare firmware bring-up and display tests.
6. Complete final DRC, assembly review and fabrication outputs.

## Design notes / lessons

- Footprint library entries are starting points; custom hardware interfaces sometimes require project-specific footprints.
- Electrical DRC and mechanical verification are separate tasks.
- Mounting holes can require rerouting copper even after most signal routing is complete.
- A custom cable-termination footprint reduces connector bulk but makes cable mapping and strain relief especially important.
- 3D inspection is useful for checking component orientation and approximate clearance, but it cannot replace dimensioned mechanical verification.
