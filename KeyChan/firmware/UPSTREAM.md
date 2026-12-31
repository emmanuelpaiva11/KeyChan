# Waveshare provenance and changes

Vendored from the official Waveshare repository, exact commit
[c47e06cfe0e156e765216183837ad49ad8538c02](https://github.com/waveshareteam/1.54inch_e-Paper_E/tree/c47e06cfe0e156e765216183837ad49ad8538c02/example/ESP32),
retrieved 2026-12-31. Target is **SKU35486 1.54inch e-Paper Module (E),
240x240 E Ink Spectra 6**. No controller identity is asserted.

Only DEV_Config.cpp/.h, Debug.h, EPD_1in54e.cpp/.h and repository LICENSE
are included under KeyChanDemo/src/waveshare. No upstream pictures, fonts,
GUI, unrelated platform files, or demo refresh loop are used.

Full repository Apache-2.0 LICENSE is retained verbatim. DEV_Config.cpp/.h
also retain their original permissive notice verbatim (including upstream
spelling). Do not replace these with the original-application MIT license.
No upstream NOTICE file appeared in the inspected commit tree.

## Modified files (marked at top)

- DEV_Config.h: GPIO constants remapped to the audited XIAO connections.
- EPD_1in54e.cpp: ReadBusyH now returns bool and times out after 60000ms
  per wait, with 10ms polling and unsigned rollover-safe elapsed time.
  Reset, TurnOnDisplay, Init, Clear and Display propagate false immediately.
  Successful reset/init/refresh/sleep byte sequences and delays are unchanged.
- EPD_1in54e.h: Init/Clear/Display now return bool.
- DEV_Config.cpp and Debug.h: unmodified.

Application additions (not upstream): original clipped 3x5 font/text renderer,
28800-byte nibble framebuffer, debounced button demo, refresh scheduler,
health logging, explicit sleep/exit and conservative failure cooldown.

## Source-level verification (CONFIRMED, not hardware verification)

Pinned EPD_1in54e.cpp functions Reset, Init, ReadBusyH, TurnOnDisplay, Sleep:
reset LOW 20ms / HIGH 20ms then BUSY wait; Init 0xE9/0x01;
BUSY is explicitly **"LOW: busy, HIGH: idle"**; refresh 0x04/wait,
0x12/0x00/wait, 0x02/0x00/wait; sleep 0x07/0xA5.
EPD_1in54e.h defines black=0, white=1, yellow=2, red=3, blue=5, green=6.
Display sends first pixel in high nibble, two pixels/byte, 240x240/2 bytes.
DEV_Config.cpp GPIO_Config drives PWR HIGH; Module_Exit drives PWR LOW
and RST LOW. This control is not evidence of supply isolation: PCB VCC
is directly wired to 3V3.

References: exact file URLs are the commit tree above plus file basename;
source functions/macros replace page/section numbers (not paginated).
Manufacturer [Specifications and Precautions](https://docs.waveshare.com/1.54inch_e-Paper_E#precautions),
unversioned HTML, accessed 2026-12-31 (no pages), states:
"it is recommended to allow a minimum refresh interval of 180 seconds"
and "After the screen enters sleep mode, image data sent to it is ignored;
a normal refresh requires reinitialization."
These are application guidelines, not absolute maximum or DC ratings.
