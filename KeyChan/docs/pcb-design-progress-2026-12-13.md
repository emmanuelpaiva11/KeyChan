# KeyChan PCB progress

**Updated: 13 December 2026**

This is where the PCB stands after the recent KiCad work. The aim here is to record what actually changed, what caused a few redesigns, and what still needs checking before the board can be sent for manufacturing.

## The current design

- **Controller:** Seeed Studio XIAO ESP32-C3
- **Display:** Waveshare 1.54-inch E-Paper Module (E), Spectra 6, SKU 35486
- **Resolution:** 240 × 240
- **Display module outline:** approximately 48 × 33 mm
- **Battery target:** 1S LiPo, 3.7 V nominal / 4.2 V full, 500 mAh, 253030 (25 × 30 × 3 mm), JST-PH 2.0 mm connector and integrated protection
- **Controls:** two SMD tactile switches
- **PCB:** custom two-layer KiCad board

These are the current design choices, not a claim that the board has already been built or tested.

## What changed on the PCB

### XIAO ESP32-C3 footprint

The XIAO footprint needed more than just its edge GPIO pads. Its underside battery contacts also had to be represented so the battery connection could be routed properly. We adjusted the footprint to account for those contacts, used temporary pad geometry while checking alignment, and then returned the battery contacts to SMD pads.

The important lesson was that the underside battery contacts are separate from the castellated GPIO pads. They need their own deliberate footprint and net assignments.

### Display connection

The first connector approach would have taken up more room than we wanted. We changed it to a custom row of nine SMD solder pads.

The idea is to use a cable that mates with the Waveshare module at one end. At the PCB end, the conductors will be stripped, tinned and soldered to the nine pads. This keeps the board connection low-profile, but it also means the cable order must be checked carefully before power is applied.

The current signal names are:

1. +3V3
2. GND
3. EPD_DIN
4. EPD_SCK
5. EPD_CS
6. EPD_DC
7. EPD_RST
8. EPD_BUSY
9. EPD_PWR

VCC and EPD_PWR are separate signals in the design. The cable's actual conductor order still needs to be verified.

### Battery connector position

We moved the battery connector to the back of the PCB. That decision supports the sandwich-style enclosure and keeps the battery connection inside the case instead of leaving a connector sticking out where it would get in the way.

The enclosure still needs to provide enough room for the connector and cable. The LiPo pouch must not be squeezed or allowed to touch sharp solder joints, screws or board edges.

### Switches and board routing

The two SMD tactile switches were placed near the board edge and checked in KiCad's 3D viewer so their orientation could be inspected.

As the layout developed, mounting-hole placement competed with existing copper routes. We adjusted nearby routing to make room. The board uses both copper layers, with vias where a track needs to change layers.

### Mounting holes

Four non-plated mounting holes were added as a provisional layout. Their final centre positions and drill diameter are not yet confirmed against a dimensioned Waveshare mechanical drawing. They must be checked before the enclosure or manufacturing files are treated as final.

### Silkscreen graphic

We also added a custom KEYCHAN graphic with a futuristic, retro-terminal look. The text did not initially come through correctly when the SVG was imported into KiCad. Converting the text to paths in Inkscape fixed that, so the lettering came in as vector shapes rather than relying on KiCad to interpret the SVG text.

## DRC result

The latest KiCad DRC screenshot showed:

- 0 errors
- 0 unconnected items
- 2 footprint/library mismatch warnings
- 5 ignored tests

The two warnings are associated with the intentional custom changes to J1 (the display solder-pad footprint) and U1 (the XIAO footprint). Those custom changes should not be overwritten by blindly updating the footprints from the standard libraries.

This is a good routing checkpoint, not a manufacturing sign-off. DRC cannot confirm the display will physically fit, that the cable is wired in the right order, or that the power circuit is safe.

## What still needs checking

- Confirm all four mounting-hole centres and the hole diameter from the Waveshare mechanical drawing or direct measurement.
- Confirm the display cable's conductor order against the module pinout, then check continuity before powering anything.
- Check the XIAO GPIO assignments against the actual schematic and PCB nets before firmware work.
- Confirm the battery charging and protection arrangement, including the permitted charge current for the selected cell.
- Check component heights, board thickness, connector access and clearances in the 3D model.
- Make sure the battery pocket does not compress the LiPo or put it against solder joints or sharp edges.
- Bring the BOM and old build guide in line with the current design.
- Run the final checks again before exporting fabrication files.

## Why the next step is mechanical design

The PCB is far enough along to start checking how the display, board and battery will sit together. The enclosure plan is a sandwich: front bezel, display, PCB, internal battery space and a rear cover.

Before drawing the case around assumed dimensions, the mounting holes and component heights need to be verified. The PCB STEP model can then be brought into FreeCAD and used as the starting point for the enclosure.

## Lessons from this round

- A library footprint is a starting point; sometimes the real hardware needs a carefully edited project footprint.
- A clean electrical DRC does not guarantee mechanical fit.
- Changing connector style can save space, but it can also make cable assembly and strain relief more important.
- Mounting holes affect copper routing, so they should be considered early rather than treated as decoration.
- The 3D viewer helps catch orientation and clearance problems, but dimensioned drawings and physical measurements are still needed.
- Converting SVG text to paths avoids the missing-text problem when importing graphics into KiCad.

## Next steps

1. Finish the silkscreen review.
2. Verify the display mounting-hole measurements and cable pin order.
3. Export the PCB STEP model.
4. Design the sandwich enclosure in FreeCAD.
5. Reconcile the BOM and schematic with the actual selected parts.
6. Start firmware bring-up and display tests when the hardware is available.
7. Complete the final electrical and mechanical checks before ordering the PCB.
