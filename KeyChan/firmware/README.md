# KeyChan off-device firmware demo

**Development only.** The user authorized firmware implementation/build, not
hardware release. [Audit](../docs/forge-audit-2026-12-31.md) battery, cable,
strapping, electrical and mechanical blockers remain. Do not connect/charge
a battery, flash, or treat a successful build as physical validation.

## Target and wiring

Arduino ESP32 core **3.3.11**, **XIAO ESP32C3**, Waveshare SKU35486
1.54inch e-Paper Module (E), 240x240 Spectra 6 (not another 1.54inch panel).
Only dependency is the pinned Arduino board core; display driver is vendored.
See [UPSTREAM.md](UPSTREAM.md) for exact sources, license and modifications.

| Signal | Symbol pin name (U1) | GPIO | Connection |
|---|---|---:|---|
| EPD_PWR | D0 | 2 | J1.9, R4 10k pull-up |
| BAT_SENSE (unused) | D1 | 3 | R2/R3 200k/200k, C1 100nF |
| MODE_BTN | D2 | 4 | SW2 to GND, INPUT_PULLUP |
| ACTION_BTN | D3 | 5 | SW1 to GND, INPUT_PULLUP |
| EPD_BUSY | D4 | 6 | J1.8, LOW busy / HIGH idle |
| EPD_RST | D5 | 7 | J1.7 |
| EPD_DC | D6 | 21 | J1.6 |
| EPD_CS | D7 | 20 | J1.5 |
| EPD_SCK | D8 | 8 | J1.4, R1 10k pull-down |
| NC | D9 | 9 | untouched |
| EPD_DIN | D10 | 10 | J1.3 |

J1.1=3V3, J1.2=GND: VCC is directly on 3V3. PWR is a control signal,
**not a proven supply switch**. GPIO2/8/9 are strapping pins; physical reset/
boot testing with the attached module is required. Existing board use of
2/8 is retained, not newly certified or claimed safe. No GPIO is duplicated;
flash/internal pins are not assigned. No Wi-Fi/ADC2 usage. GPIO3 ADC is
intentionally unused: no battery calibration, SoC, charging or battery-safety
claims. GPIO20/21 are display pins, so serial logs require **USB CDC**;
do not use Serial0/UART or attach a UART adapter to those pins.

Mapping status: CONFIRMED as static audited intent, CONDITIONAL on physical
wiring. Source: audit Actual board connections (PCB lines 1480-1622,
2615-2694, 3510-3529; schematic U1 lines 4247-4381 and literal symbol pin names at 1840-2085) and installed core
3.3.11 variants/XIAO_ESP32C3/pins_arduino.h.
Primary [Seeed Pin Map / Strapping Pins](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/)
is unversioned HTML (no pages). This is mapping/application guidance;
absolute maximum, recommended supply and DC electrical qualification have
not been performed by this firmware work.

## Reproducible build (PowerShell, repository root)

Existing tools were reused without installation or configuration changes.
Install the exact core in your own development environment if absent using
Arduino's documented board-manager procedure; do not change a working
shared environment just to match this example.

~~~powershell
arduino-cli version
arduino-cli core list
arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32C3:CDCOnBoot=default --warnings all --build-path KeyChan/firmware/.build/target KeyChan/firmware/KeyChanDemo
~~~

This explicitly selects the real ESP32-C3 target, not generic ESP32.
[Build report](../validation/firmware-build.md) distinguishes target build,
native tests and unperformed hardware checks. The source also rejects a
wrong board or disabled USB CDC. No external Arduino libraries are needed.
Build output stays in the firmware-local ignored .build directory.

## Flashing: conditional instructions, NOT executed

Only after a responsible human operator verifies the applicable cable,
polarity, supply and boot-loading electrical checks and authorizes a controlled
USB-powered bench test (battery disconnected), identify the real XIAO USB CDC
port via arduino-cli board list. Software review does not establish electrical safety.
Then use (replace VERIFIED_PORT, do not copy it literally):

~~~powershell
arduino-cli upload --fqbn esp32:esp32:XIAO_ESP32C3:CDCOnBoot=default --port VERIFIED_PORT --input-dir KeyChan/firmware/.build/target KeyChan/firmware/KeyChanDemo
arduino-cli monitor --port VERIFIED_PORT --config baudrate=115200
~~~

No upload, serial port opening or hardware connection was performed here.

## Operation

- Initial original text boot page is queued **after 180 seconds**, not
  immediately. This conservative quarantine also covers rapid MCU reset
  while the display retains its previous refresh state.
- MODE selects one of two pages (text / six-color swatches); ACTION requests
  one update. Serial logs show selected page, queue and health. Pending
  requests coalesce to the latest selected page, not a refresh queue.
- Both active-low buttons use internal pulls and 35ms debounce, one event
  per press. Refresh is blocking; presses during it may be missed and a
  held button is discarded on completion. No instant-response promise.
- Startup sleep is best effort only: reset may be held LOW when it is sent,
  so controller receipt/state is unknown. Neither sleep success nor supply
  isolation is established by startup.
- There is no periodic auto-refresh. Each refresh attempt reinitializes,
  transfers the 28800-byte framebuffer, waits for upstream power-off, sends
  sleep, then calls upstream exit. Software SPI preserves upstream mode 0.
- Each BUSY wait is bounded at 60 seconds and failure propagates to ERROR.
  On failure sleep/exit is best effort only; physical controller state is
  unknown. Retry requires ACTION and at least 180 seconds **after the end**
  of the failed attempt, including failures after the refresh command.
- READY means driver waits completed, not proof of a correct visible image
  or even a connected screen (stuck-HIGH BUSY is not detected).
- Ten-second USB status logs are not display refreshes. MCU remains awake;
  no deep sleep, BLE, wireless, battery metering, charge monitoring or
  assembled-current promises are implemented.

Manufacturer Precautions recommend minimum 180 seconds between refreshes,
sleep/power removal when idle, refresh at least once per 24h and blank white
before extended storage. This demo deliberately does not automate daily or
storage refreshes; operator procedure is still required. Long-term deployment
is not qualified. Nominal 27s refresh is not a firmware timeout guarantee.

## Native tests (supplement only)

Tests exercise the same Core.h used by the target, not a separate model.
From firmware with an existing MSVC developer environment (create .build/host first):

~~~text
cl /nologo /EHsc /std:c++17 /W4 /Fe:.build\host\core_tests.exe /Fo:.build\host\core_tests.obj tests\core_tests.cpp
.build\host\core_tests.exe
cl /nologo /EHsc /std:c++17 /W4 /Itests /Fe:.build\host\driver_tests.exe /Fo:.build\host\driver_tests.obj tests\driver_tests.cpp
.build\host\driver_tests.exe
~~~

Or an existing C++17 compiler: c++ -std=c++17 -Wall -Wextra tests/core_tests.cpp
-o .build/core_tests, then run it. Tests cover debounce/bounce/held press,
rollover, coalescing and failed-attempt cooldown, palette/nibble packing,
all framebuffer edges, clipping and guard canaries. They do not validate
panel timing, analog wiring, boot straps, display output or physical buttons.
The additional driver test compiles the actual vendored EPD source with host
GPIO/time stubs and exercises all five BUSY failure sites and command stopping.
These host-only headers live outside the Arduino sketch and are never target dependencies.
Tests also verify representative glyphs and rendered pixels (A/C/E/R/KEYCHAN),
invalid scales 0/9, transient LOW-to-HIGH BUSY, every byte in the successful
command/payload stream and rollover inside the BUSY timeout itself. This is
component coverage only: application-level startup/failure cleanup is not
executed by the host tests.

## Trade-offs and release status

| Decision | Pros | Cons | Alternative | Recommendation |
|---|---|---|---|---|
| Small official driver subset | exact SKU, auditable | blocking software SPI | unrelated generic library | retain exact driver until bench verified |
| 180s end-to-next-start + boot delay | conservative failures/reset handling | slow interaction | persistent timestamp/RTC | retain for first safe bench test |
| Awake MCU, no ADC | fewer unverified power assumptions | not low-power wearable firmware | qualified sleep/ADC later | defer until hardware gates close |

CONFIRMED: source integration and documented automated checks only.
UNRESOLVED: actual module reset/BUSY/PWR response, image correctness, USB logs,
button feel, boot/loading, battery/cable/thermal/mechanical release. No
physical test, board modification, efuse change or flash was performed.
