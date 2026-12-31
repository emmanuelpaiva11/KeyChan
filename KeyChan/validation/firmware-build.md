# KeyChan firmware: final build and test report

Date: 2026-12-31. Status: CONFIRMED off-device target compilation and host
component tests; physical operation remains UNRESOLVED.

## Tools reused

| Tool | Verified version |
|---|---|
| Arduino CLI | 1.4.1, commit e39419312 |
| Arduino ESP32 core | esp32:esp32 3.3.11 |
| Target compiler | riscv32-esp-elf-g++ 14.2.0, crosstool-NG esp-14.2.0_20260121 |
| Host toolset | MSVC, installed 14.44.35207 directory; cl.exe product version 14.44.35229.0 |
| Host developer environment | Visual Studio 2022 Community 17.14.41 |

No tool installation or shared configuration changes were required.

## Final target build

Run in PowerShell from the repository root:

~~~powershell
arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32C3:CDCOnBoot=default --warnings all --build-path KeyChan/firmware/.build/target KeyChan/firmware/KeyChanDemo
if ($LASTEXITCODE -ne 0) { throw "Target build failed" }
~~~

CONFIRMED final corrected-source result: **TARGET_EXIT=0**.

- Program storage: **304148 bytes**, 23% of 1310720 bytes.
- Global RAM: **42912 bytes**, 13% of 327680 bytes.
- Remaining RAM reported by compiler: 284768 bytes (not measured runtime stack headroom).
- Real XIAO ESP32-C3 target, USB CDC enabled, optimization -Os.
- Board/USB CDC guards and audited pin-map static assertions passed.
- One preserved upstream warning: unused static EPD_1IN54E_SendData2.

Evidence: firmware/.build/target/build.options.json,
firmware/.build/target/KeyChanDemo.ino.elf and firmware/.build/qa-target.log
(all build artifacts are ignored). The durable [raw log](firmware-build.log)
contains the final sections QA RERUN TARGET BUILD and QA RERUN HOST TESTS.

An initial attempt used CDCOnBoot=cdc and failed the intentional USB CDC
guard (exit 1). Core 3.3.11 boards.txt defines that option as Disabled;
CDCOnBoot=default is Enabled. This was corrected before successful builds.
Earlier 304118-byte output predates the corrected font and is superseded by
304148 bytes above; the raw log retains historical attempts for transparency.

## Fresh host component tests

From a Visual Studio x64 developer command prompt at KeyChan/firmware:

~~~bat
if not exist .build\host mkdir .build\host
cl /nologo /EHsc /std:c++17 /W4 /Fe:.build\host\core_tests.exe /Fo:.build\host\core_tests.obj tests\core_tests.cpp && .build\host\core_tests.exe && cl /nologo /EHsc /std:c++17 /W4 /Itests /Fe:.build\host\driver_tests.exe /Fo:.build\host\driver_tests.obj tests\driver_tests.cpp && .build\host\driver_tests.exe
~~~

The executed command initialized the existing environment with
C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat
then used the strict && chain above. Every compilation and test must succeed
before the next runs. CONFIRMED result: **HOST_CHAIN_EXIT=0**, both freshly
compiled test executables PASS. Host warning C4505 is the same preserved
upstream unused helper. Evidence: firmware/.build/host/qa-tests.log, with
output also retained in the durable raw log.

### Coverage and QA corrections

- Debounce: bounce, held press, release, 35ms threshold and timer rollover.
- Scheduler: coalescing, completion cooldown, elapsed/remaining and rollover.
  Success/failure use the same completion primitive; no automatic retries.
- Framebuffer: palette validation, nibble packing, edges, clipping and guards.
- Font: replaced erroneous hex encodings with explicit five-row binary glyphs.
  Assertions verify A/C/E/R and KEYCHAN glyph bits and actual rendered pixels.
  Invalid scales 0 and 9 leave the framebuffer unchanged. All A-Z, digits
  0-9 and hyphen were emitted as ASCII rows and visually inspected.
- Actual vendored driver source is compiled with host GPIO/time stubs.
  Tests cover all five BUSY waits: Reset(1), Init(1), TurnOnDisplay(3).
- Transient BUSY LOW for three polls then HIGH releases successfully.
- Successful stream is checked in exact order: init, frame-write command,
  all 28800 payload bytes, power-on, refresh, power-off and sleep parameters;
  no extra bytes are accepted.
- Failure at each wait propagates false and stops subsequent refresh commands.
- Corrected rollover test begins at UINT32_MAX-1000, records wait start at
  UINT32_MAX-960 after reset delays, proves wrap occurs inside the BUSY wait,
  and asserts unsigned elapsed time equals 60000ms. The earlier setup wrapped
  before entering the wait and did not establish this coverage.

LIMIT: component tests do not execute application-level startup/failure
cleanup, GPIO electrical behavior, software-SPI timing, physical buttons or
the real panel. Host mocks supplement, never replace, the actual target build.

## Provenance and safety limits

Official Waveshare driver pinned to
[c47e06cfe0e156e765216183837ad49ad8538c02](https://github.com/waveshareteam/1.54inch_e-Paper_E/tree/c47e06cfe0e156e765216183837ad49ad8538c02/example/ESP32),
for SKU35486 1.54inch e-Paper Module (E), 240x240 Spectra 6. See
[provenance and modifications](../firmware/UPSTREAM.md) and
[operation/wiring](../firmware/README.md). Upstream DEV_Config.cpp, Debug.h
and complete repository LICENSE were verified byte-identical by SHA-256.
Pin remapping and bounded result-bearing driver API are documented separately.

Manufacturer [Precautions](https://docs.waveshare.com/1.54inch_e-Paper_E#precautions)
(unversioned HTML, accessed 2026-12-31, no page numbers) recommends a minimum
180-second refresh interval. Firmware uses 180 seconds after completion of
an attempt, including partial failures, plus startup quarantine. This is an
application guideline, not an absolute maximum or DC electrical rating.

Startup sleep is best effort: RST may be LOW when sent, so controller receipt
and state are UNKNOWN. PWR control is not proven supply isolation; VCC is
wired directly to 3V3. Stuck-HIGH BUSY is not diagnosed; READY does not prove
a connected display or visible image. No controller identity is asserted.

UNRESOLVED: wiring/cable/polarity, boot strapping GPIO2/8/9, physical display
response, battery/charging/thermal safety and mechanical release. No flashing,
hardware test, battery connection or efuse operation was performed. No ADC,
state-of-charge, BLE, deep-sleep or assembled-power claim is made. Daily and
storage refresh procedures are not automated. Applicable electrical checks
and controlled bench authorization remain a responsible human operator's
role; successful software review is not electrical safety approval.
