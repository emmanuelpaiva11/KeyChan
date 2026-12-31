# KeyChan BOM sourcing — 31 December 2026

All eight electronic component purchasing types now have assigned product links. Seven have linked manufacturer documentation; BAT1 is the owner-selected seller listing and remains unqualified. This is **not** a complete purchasing release: battery qualification, physical fit, display termination, fabrication and mechanical integration remain open. Do not connect or charge a LiPo.

All web sources below were accessed **2026-12-31**. CONFIRMED means observed source/design identity, not tested hardware. CONDITIONAL means a proposed selection or incomplete integration qualification. UNRESOLVED means required evidence is missing. REJECTED means not a substitute for the locked requirement. No purchases were made; prices, availability, shipping and USD totals are not verified here.

## Battery selection update

The project owner selected [Lion Battery WLY402035](https://lionbattery.in/shop/drones-batteries/lipo-battery/single-cell-micro-lipo-battery/wly402035-1s-3-7v-500mah-lipo-battery-micro-rechargable-battery-pack/) as the final battery listing on 31 December 2026, replacing the earlier 253030 target. This decision supersedes the locked-target and missing-link statements in the historical research below: assigned electronic-component link coverage is now 8/8 types, 11/11 units. It does not establish hardware qualification. The listing describes 500 mAh, 3.7 V nominal and 4.2 V charging, with optional protection and custom connectors. Finished pack dimensions, protected factory-wired JST-PH configuration, polarity and allowable charging current still need confirmation. Do not connect or charge until qualified.

## Research questions

1. What is actually fitted, external, duplicated or just a PCB feature?
2. Which exact module SKUs are current, and what cables/antenna are included?
3. Which exact passive, switch and connector candidates match the existing value/package family?
4. Is there an exact protected 253030 / 500 mAh factory-wired pack qualified for the XIAO charger?

Each lane used web search followed by manufacturer/distributor fetches. Native web tools were used; unavailable MCPToon was not reinstalled or started. Some sites expose sparse extracted text or block automated fetches; those limitations are recorded rather than treated as successful document inspection.

## Inventory reconciliation

Design evidence: [audit](forge-audit-2026-12-31.md), [PCB](../hardware/KeyChan_v1_redesign.kicad_pcb), [schematic](../hardware/KeyChan_v1_Schematic_Complete.kicad_sch). The audit identifies hardware commit 189a015661a85ac8eb8ef63388d75853963c7e81; this sourcing change does not modify hardware.

- **CONFIRMED:** nine fitted PCB components: C1 x1, R1/R4 x2, R2/R3 x2, SW1/SW2 x2, U1 x1 and J2 x1. Add one external display and one external battery: **11 purchased component units / eight purchasing types** after grouping identical parts.
- **CONFIRMED:** DS1 and former EXT-DISPLAY describe one display. Keep **DS1 x1** as the purchasing cross-reference; remove duplicate EXT-DISPLAY. DS1 has schematic on_board yes and an empty footprint, but no DS1 footprint exists on the PCB. This is a source discrepancy, not evidence that two displays or a separately mounted raw panel are needed. See audit “Contradictions and reproducibility issues”.
- **CONFIRMED:** J1 is a PCB feature, **zero separately purchased headers**. Its inherited library identifier is misleading. PCB value at line 2432 is Display_Ribbon_Pads; pads at lines 2615–2694 are nine exposed 2 x 1.5 mm SMD copper pads at 2.54 mm pitch, without paste apertures or drilled header holes. BOM quantity 1 counts one interface feature, not one header. Purchase/datasheet cells are deliberately blank.
- **CONFIRMED:** no separate SuperMini or TP4056 is in this inventory. Do not source obsolete generated library parts. See audit “Contradictions and reproducibility issues”.

## Modules and included parts

### U1 — Seeed Studio XIAO ESP32-C3, SKU 113991054

**CONFIRMED identity / CONDITIONAL physical integration.**

- [Direct manufacturer product](https://www.seeedstudio.com/Seeed-XIAO-ESP32C3-p-5431.html) — unversioned listing; identity/SKU confirmed in indexed product result and manufacturer product PDF; HTTP 200, but readability extraction returned application text rather than the main product table.
- [Manufacturer board product datasheet](https://files.seeedstudio.com/Bazaar/product_pdf/113991054.pdf) — Industrial Product Datasheet, indexed update 2026-11-15; title/SKU p1, Key Features p3. HTTP 200; PDF response exceeded fetch limit, so complete PDF inspection/version comparison was not performed. This is board documentation, unlike the former BOM's ESP32-C3 **chip-only** datasheet.
- [Getting Started](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/) — unversioned HTML, Introduction, Features, Specifications, Battery Usage and Resources; page number not applicable; HTTP 200 and readable.

The wiki states **“This board comes included with an external antenna”** and **“Charging current: 380mA(Fast) / 40mA(Trickle)”**. Antenna is included in U1, not a second purchase. Confirm chosen seller package contents before ordering. Charge figures are in **Power(Typ.)**, not a guaranteed maximum charger tolerance or a battery approval.

Wiki Resources currently link a v1.3 schematic and v1.2 bottom-pad dimension archive. Their presence does not establish the shipped board revision or fit to KeyChan's custom B+/B− lands. Required: seller-confirmed revision, corresponding drawing, pad overlay/solder access, power-path and boot-loading checks. See [audit release gates](forge-audit-2026-12-31.md#required-before-hardware-release).

### DS1 — Waveshare 1.54inch e-Paper Module (E), SKU 35486

**CONFIRMED identity / CONDITIONAL physical and cable integration.**

- [Direct manufacturer product, SKU35486](https://www.waveshare.com/1.54inch-e-paper-e.htm?sku=35486) — unversioned HTML, Version Options / Package Content / Selection Guide; page not applicable. HTTP 200; fetch extraction retained mainly selection table. Primary indexed product content explicitly lists the module package below.
- [Manufacturer module documentation](https://docs.waveshare.com/1.54inch_e-Paper_E) — unversioned HTML, SKU table, Features, Specifications and Precautions; page not applicable; HTTP 200 and readable. This is the CSV module technical-documentation link; a separately versioned assembled-module datasheet was not established.

Choose **Module (E), with driver board, SKU35486**. Raw display SKU35201 is not the selected assembly. Manufacturer Package Content states **“1.54inch e-Paper Module (E) × 1”** and **“MX1.25 9PIN cable ~20cm × 1”**. One display harness is included in DS1; **no separate harness purchase row** is added. Inclusion was checked in indexed primary listing content, not inferred from a photo. Reconfirm contents at checkout.

Module documentation specifies 240 x 240, E Ink Spectra 6, module supply 3.3/5 V and 48 x 33 mm module outline. These are manufacturer operating/specification claims, not an Absolute Maximum Ratings table. Raw-panel 0.85 mm thickness is **not** assembled-module thickness. Full Z envelope, mounting holes, cable exit, connector cavity orientation, pin-to-wire mapping, PWR behavior and boot loading remain unqualified.

The supplied cable is **not proven to attach directly to J1**. Its far-end termination must be adapted/qualified for exposed pads, with insulation, strain relief and continuity/polarity checks. No extra header, adapter or strain-relief part is invented. If the final solution needs purchased materials, add exact items/quantities/links after termination design approval.

## Passives

**All three selections are CONDITIONAL procurement proposals, not historical populated MPNs or verified physical fits.** Source design specifies values and 0805 footprints. Proposed tolerances/dielectric/ratings do not alter the schematic.

| References | Exact proposed MPN and direct purchase | Manufacturer evidence | Qualification |
|---|---|---|---|
| C1 x1 | YAGEO [CC0805KRX7R9BB104](https://www.digikey.com/en/products/detail/yageo/CC0805KRX7R9BB104/302874) | [Exact manufacturer sheet](https://yageogroup.com/download/specsheet/CC0805KRX7R9BB104), General Information / Dimensions / Specifications; unversioned generated sheet, PDF page not independently established. Indexed primary text: 0.1 uF, 10%, 50 V DC, X7R, 0805/2012; 2 x 1.25 mm nominal. HTTP 200 PDF. | Design 100 nF and 0805 confirmed; X7R, 10% and 50 V proposed. Check tolerance, height, lands, DC-bias/temperature behavior and assembly process. |
| R1/R4 x2 | YAGEO [RC0805FR-0710KL](https://www.digikey.com/en/products/detail/yageo/RC0805FR-0710KL/727535) | [Exact primary sheet](https://yageogroup.com/component-documentation/download/specsheet/RC0805FR-0710KL), General Information / Dimensions / Specifications; unversioned generated sheet, page not independently established. Indexed primary text: 10 kOhms, 1%, 0805/2012; 2 x 1.25 x 0.5 mm nominal. HTTP 200 PDF. [RC family datasheet](https://yageogroup.com/content/datasheet/asset/file/PYU-RC_GROUP_51_ROHS_L), ordering / dimensions / electrical characteristics; revision/page not independently extracted; HTTP 200 PDF. | Matches 10k / 0805 family. Listing specifies 0.125 W. R1 SCK pull-down; R4 EPD_PWR pull-up, per audit. |
| R2/R3 x2 | YAGEO [RC0805FR-07200KL](https://www.digikey.com/en/products/detail/yageo/RC0805FR-07200KL/727724) | Same [primary RC family datasheet](https://yageogroup.com/content/datasheet/asset/file/PYU-RC_GROUP_51_ROHS_L); exact indexed listing identifies 200 kOhms, 1%, 0.125 W, 0805/2012. Family PDF reached; revision/page and full ordering-code decoding remain UNVERIFIED. | Matches 200k / 0805 family; not a matched network. Divider/ADC performance requires validation. |

All three DigiKey links are exact product pages found in search, **not categories**. All returned HTTP 403 to direct automated fetch; indexed identity/specification evidence is available, but live stock, cart and delivery are **UNVERIFIED**. Primary PDFs were reachable, but fetch returned raw PDF bytes rather than parsed pages; no invented revision/page is cited.

Ratings are not normal circuit operating targets. Resistor rated power requires manufacturer derating conditions; capacitor 50 V is a proposed rated DC limit, not a recommendation to apply 50 V. Absolute maxima, complete DC/electrical characteristics and manufacturing limits were not requalified. [Audit](forge-audit-2026-12-31.md#actual-board-connections) supplies circuit values/roles; package identity alone does not establish physical assembly fit. Initially searched Murata GRM21BR71H104KA01L was not chosen: [manufacturer page](https://pim.murata.com/en-us/pim/details?partNum=GRM21BR71H104KA01L) is marked “To be discontinued” in indexed content.

## Connector and switches

### J2 — proposed JST B2B-PH-K-S(LF)(SN), quantity 1

**CONDITIONAL exact selection.** [Direct purchase](https://www.digikey.com/en/products/detail/jst-sales-america-inc/B2B-PH-K-S/926611), distributor 455-1704-ND. Exact indexed listing uses B2B-PH-K-S; direct fetch HTTP 403. Stock/cart unverified.

[Primary JST PH datasheet](https://www.jst-mfg.com/product/pdf/eng/ePH.pdf), PH CONNECTOR, top-entry header table/drawing **printed p4**, “This product displays (LF)(SN) on a label”; document revision not established. HTTP 200; searchable primary PDF text provides the table; direct fetch returned raw bytes. It describes 2.0 mm pitch and B2B-PH-K-S two-position top-entry part. Introduction states **“With a mounting height of 8 mm and a width of only 4.5 mm in the top-entry version”**. This is connector drawing/application information, not a verified KeyChan assembly envelope.

PCB uses **back-mounted, vertical through-hole** JST PH, not SMT/right-angle. Pads are 2 mm apart with 0.75 mm drills (PCB lines 3509–3529). Verify recommended holes/lands, body orientation, solder access and mated cable envelope against complete drawing. J2.1 is positive; J2.2 GND per [audit](forge-audit-2026-12-31.md#actual-board-connections). Keying alone cannot establish battery polarity.

BAT1 must include its factory-wired PH mating plug/contacts. **No separate housing/contact purchase is added**; inclusion is a battery purchasing requirement, not an observed package. A seller lacking factory wiring does not meet the requirement. Loose PHR-2 housing is not a solution to a missing qualified pack.

### SW1/SW2 — proposed Panasonic EVQPUM02K, quantity 2

**CONDITIONAL exact selection.** [Direct purchase: LCSC C388886](https://www.lcsc.com/product-detail/C388886.html) — HTTP 200, sparse extracted body; MPN and right-angle 1.6 N description checked in indexed listing.

[Primary Panasonic EVQ-PU page](https://na.industrial.panasonic.com/products/switches-encoders-interface-devices/switches/light-touch-tactile-switches/series/79279), EVQPUM02K row, unversioned HTML, page not applicable. Indexed primary table: SPST side push, J-bent terminals, **with boss**, 1.6 N, 1.65 mm height, 4.7 x 4.5 mm including actuator / 4.7 x 3.5 mm excluding push plate. [Linked primary datasheet](https://api.pim.na.industrial.panasonic.com/file_stream/main/fileversion/277831) reached HTTP 200 (PDF served as octet-stream); revision/page not independently parsed. Series HTML fetch was sparse, so drawing qualification remains open.

Existing Panasonic_EVQPUM_EVQPUD PCB footprint has four 1.45 x 1 mm lands at (+/-2.575,+/-0.85) mm and two 0.75 mm boss holes at (0,+/-1.375) mm (SW1 lines 2138–2187; SW2 equivalent). A generic 6 x 6 mm switch or boss-less variant is not silently substituted. Check commoning, bosses, lands and actuator direction against complete current drawing/sample. Force 1.6 N is proposed; original schematic does not specify it. Enclosure access unresolved; audit notes actuator overhang.

Manufacturer contact/load ratings do not prove reliable low-current GPIO switching here. Complete contact conditions, debounce behavior and real switch fit still require engineering/physical validation.

## Battery blocker

**UNRESOLVED — no exact seller product and matching datasheet found for locked requirement.** BAT1 purchase/datasheet cells intentionally empty, not filled with a category, generic cell code or wrong pack.

Locked target from [BOM](../BOM.csv) / [audit gate 1](forge-audit-2026-12-31.md#required-before-hardware-release): **253030 target / 25 x 30 x 3 mm, 500 mAh, 1S 3.7 V nominal / 4.2 V full, integrated PCM, factory-wired JST-PH 2-pin**. A code is not a verified finished-pack drawing. Do not reinterpret it, relax thickness/capacity or infer finished dimensions from it.

Searches included “253030 500mAh protected JST PH 2.0 battery datasheet 380mA”, exact “253030” + “500mAh”, and exact “253030” + protected/datasheet. No matching product established. Two primary seller pages fetched to test plausible-looking results; **neither recommended**:

| Rejected result | Primary evidence | Why not BAT1 |
|---|---|---|
| [Adafruit 1578](https://www.adafruit.com/product/1578) | Description / Technical Details; unversioned HTML, page not applicable, HTTP 200. Protected 500 mAh with preattached PH; **“Size: 29mm x 36mm x 4.75mm”**. Linked pack datasheet exists but was not used to qualify it. | **REJECTED** dimensions. Capacity/connector do not make it the locked pack. |
| [Unicell 702530, LPM2530T70PB](https://www.battery.com.sg/product/702530-37v-500mah-lithium-polymer-battery-with-protection-pcm) | Specifications; unversioned HTML, page not applicable, HTTP 200. **“Size: L25 x W30 x H7 mm + 2”**; **“Battery Terminal: Nickel tab”**. | **REJECTED** thickness/model/termination. OEM customization language is not an exact factory-wired purchase SKU. |

To close BAT1: manufacturer/MPN; exact orderable seller SKU/link; corresponding pack datasheet/drawing with tolerances and **finished PCM/tabs/lead/plug envelope**; PH cavity polarity/orientation matched to J2.1 positive / J2.2 GND; 4.2 V CC/CV limits; charge-current allowance covering **380 mA typical fast current plus charger tolerance**, charge temperatures; discharge current/cutoff; protection thresholds and factory wiring/protection confirmation. 500 mAh alone is not a charge-current rating. Nominally 380/500 = 0.76 C; that arithmetic is **not** battery qualification. See [Seeed Specifications / Battery Usage](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/).

No Absolute Maximum Ratings, Recommended Operating Conditions or protection threshold table for an identified BAT1 exists in retained evidence. No safe charge/operating envelope can be claimed. Do not connect/charge until pack and power path are approved.

## Other purchasing scope and unresolved integration

CSV is component inventory, not a complete fabrication/mechanical budget. These gaps remain in whole-project purchasing coverage:

| Item | Quantity / disposition | Evidence / missing information |
|---|---|---|
| Custom PCB fabrication | 1 board required; **UNRESOLVED quote/order URL**; not catalog component | [Audit geometry](forge-audit-2026-12-31.md#verified-geometry-and-missing-fit-data): two layers, 1.6 mm, 48 x 33 mm. No approved stackup/material/finish, verified fabrication outputs or actual quote. J1 and four NPTH holes are included fabrication features, not bought connectors/fasteners. |
| Display harness | 1 included in DS1; no extra purchase | Primary Waveshare Package Content above; termination/strain relief/insulation unresolved. Add extra parts only when designed. |
| RF antenna | 1 included in U1 per Seeed wiki; no extra purchase | Reconfirm seller contents and enclosure placement. |
| Battery mating plug/leads | Must be factory-included in BAT1 | Inclusion UNRESOLVED until exact pack found; no loose housing/contacts substitute. |
| USB data cable | Programming equipment; reuse if available; ownership **UNKNOWN**; not fitted component | [Seeed Hardware Preparation](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/) separately requires Type-C data cable and warns some are power-only. No purchase quantity invented. |
| Enclosure, screws/spacers, display/battery retention, insulation, keychain attachment | **UNRESOLVED** design, quantities, dimensions, purchase links | [Audit release gates](forge-audit-2026-12-31.md#required-before-hardware-release). Holes do not define screw length, spacer stack or fit. No arbitrary M2 hardware selected. Render is not complete assembly. |
| Solder/flux and consumables | Workshop consumables; existing stock **UNKNOWN** | Final termination/assembly process not released; no invented quantities or certification. |

## Link and validation status

- **7/8 purchased component types have identity-checked exact purchase links** (10/11 units). BAT1 missing. This is sourcing identity, **not** fit qualification, stock or complete project ordering.
- Of seven product URLs, **3 returned HTTP 200** (Seeed, Waveshare, LCSC); **4 DigiKey links returned HTTP 403**, with indexed exact-MPN evidence. Not seven successfully fetched storefronts.
- Seven types have linked primary technical documentation. Waveshare uses module docs rather than unverified raw-panel datasheet; BAT1 missing. Primary linked docs reached HTTP 200; raw/incomplete PDF extraction and unestablished revisions/pages are labelled above.
- **Whole-product purchasing incomplete:** custom PCB fabrication and unspecified mechanical/termination materials are outside the eight-type component denominator. No costs invented.
- **Validation passed:** CSV parsed as 9 data rows / 13 columns, 12 unique reference tokens including J1, positive integer quantities matching grouped references, 8 purchased types / 11 units / 7 purchase URLs. One display only; no duplicate references. All four distinct local file targets and all CSV evidence anchors resolved; populated CSV web links use HTTPS. J1 retained only to explain intentional absence of purchase URL. Evidence paths relative to KeyChan/BOM.csv.
- **Git whitespace check passed:** git diff --check for the two owned paths exited 0. Git reported only an LF-to-CRLF normalization warning for BOM.csv. Status showed BOM.csv modified and bom-sourcing.md new; neither was staged or committed.
- Native CAD fit, checkout, prices, physical samples, charger thermal/current tests and battery certification were not performed. Existing audit safety gates/warnings remain in force.
