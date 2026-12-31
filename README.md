# KeyChan

A pocket-sized colour e-paper keychain built around the XIAO ESP32-C3. The display holds its last image without continuous display power.

![KeyChan PCB render](visuals/image_4_display.png)

*PCB render—not an assembled prototype.*

## Hardware

- **Controller:** Seeed Studio XIAO ESP32-C3
- **Display:** Waveshare 1.54-inch e-Paper Module (E), Spectra 6, 240 × 240
- **Controls:** two tactile buttons
- **Battery selection:** WLY402035, 3.7 V, 500 mAh LiPo
- **PCB:** 48 × 33 mm, two layers, designed in KiCad

[Bill of materials and component links](KeyChan/BOM.csv)

## Firmware

The demo displays text and six-colour swatches using Waveshare’s driver. MODE selects a page; ACTION queues an update. Updates have a 180-second cooldown, including a delay after startup.

[Source, build and flashing instructions](KeyChan/firmware/README.md) · [Driver attribution](KeyChan/firmware/UPSTREAM.md)

## Project files

- [KiCad schematic and PCB](KeyChan/hardware/)
- [Gerbers and drill files](KeyChan/manufacturing/gerbers/)
- [Firmware](KeyChan/firmware/)
- [BOM](KeyChan/BOM.csv)

## Schematic and layout

![Circuit schematic](visuals/image_2_schematic.png)

![PCB layout](visuals/image_3_pcb.png)

![Reverse-side PCB render](visuals/image_5_schematic.png)

## Before building

This is an unbuilt prototype design, not a manufacturing release. Firmware has been compiled and host-tested, but not tested on hardware. Battery protection, charge limits and polarity, display wiring and mechanical fit still need verification; do not connect or charge the battery yet. The supplied Gerbers come from a PCB revision that differs from the committed KiCad board.

Details: [hardware checks](KeyChan/docs/forge-audit-2026-12-31.md) · [component sourcing](KeyChan/docs/bom-sourcing.md) · [Gerber checks](KeyChan/manufacturing/gerbers/README.md) · [firmware tests](KeyChan/validation/firmware-build.md)

---

A [Hack Club Forge project](https://forge.hackclub.com/projects/5101).
