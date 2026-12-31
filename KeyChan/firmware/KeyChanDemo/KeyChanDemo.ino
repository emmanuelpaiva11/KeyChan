// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KeyChan contributors
#include <Arduino.h>
#include "src/Core.h"
#include "src/waveshare/EPD_1in54e.h"
#ifndef ARDUINO_XIAO_ESP32C3
#error Select esp32:esp32:XIAO_ESP32C3
#endif
#if !ARDUINO_USB_CDC_ON_BOOT
#error USB CDC must be enabled; UART TX/RX pins are used by the display.
#endif
constexpr uint8_t ModePin=4, ActionPin=5;
static_assert(EPD_PWR_PIN==2 && EPD_SCK_PIN==8 && EPD_MOSI_PIN==10 &&
 EPD_CS_PIN==20 && EPD_DC_PIN==21 && EPD_RST_PIN==7 && EPD_BUSY_PIN==6,
 "Driver pin map must match the audited board");
static keychan::Frame frame;
static keychan::Button modeButton, actionButton;
static keychan::Scheduler updates;
static uint8_t page=0;
enum class Health { Cooldown, Updating, Ready, Error };
static Health health=Health::Cooldown;
static uint32_t attempts=0, lastLog=0;
static void drawPage() {
 frame.clear();
 frame.text(12,12,"KEYCHAN",4,5);
 if(page==0) {
  frame.text(12,54,"HELLO MAKER",3);
  frame.text(12,85,"SMALL SCREEN",2);
  frame.text(12,103,"BIG IDEAS",2);
 } else {
  frame.text(12,54,"SIX COLORS",3);
  const uint8_t colors[]={0,1,2,3,5,6};
  for(int i=0;i<6;++i) for(int y=84;y<112;++y) for(int x=0;x<30;++x)
   frame.pixel(12+i*36+x,y,colors[i]);
 }
 frame.text(12,138,"MODE SELECTS PAGE",2);
 frame.text(12,159,"ACTION UPDATES",2);
 frame.text(12,180,"WAIT 180 SECONDS",2,3);
 frame.text(12,211,"OFF DEVICE DEMO",2);
}
static void refresh() {
 health=Health::Updating;
 ++attempts;
 Serial.printf("UPDATING attempt=%lu page=%u; bounded BUSY waits 60s each\n",
  (unsigned long)attempts,page);
 drawPage();
 DEV_Module_Init(); // PWR high, software SPI mode 0, no UART pins used
 bool ok=EPD_1IN54E_Init();
 if(ok) ok=EPD_1IN54E_Display(frame.data);
 // On success upstream has already issued power-off 0x02 and waited idle.
 // On failure controller state is unknown: best-effort sleep, no success claim.
 EPD_1IN54E_Sleep();
 DEV_Delay_ms(20);
 DEV_Module_Exit(); // upstream PWR low + RST low; NOT VCC supply gating
 updates.complete(millis()); // cooldown from END even after a partial failure
 health=ok ? Health::Ready : Health::Error;
 Serial.println(ok ? "READY: refresh completed; sleep sent" :
  "ERROR: BUSY timeout; sleep attempted, state unknown; ACTION to retry after cooldown");
 // Discard presses held across this blocking transaction, require release then press.
 modeButton.raw=modeButton.stable=(digitalRead(ModePin)==LOW);
 actionButton.raw=actionButton.stable=(digitalRead(ActionPin)==LOW);
 modeButton.changed=actionButton.changed=millis();
}
void setup() {
 Serial.begin(115200); // USB CDC only; no unbounded wait for host
 pinMode(ModePin,INPUT_PULLUP);
 pinMode(ActionPin,INPUT_PULLUP);
 // Best-effort startup sleep: RST may still be LOW, so receipt is UNKNOWN.
 // No supply isolation or successful sleep is inferred. No refresh is started.
 DEV_Module_Init();
 EPD_1IN54E_Sleep();
 DEV_Delay_ms(20);
 DEV_Module_Exit();
 updates.finished=millis();
 Serial.println("KEYCHAN: development build, wiring/battery release blocked");
 Serial.println("COOLDOWN: initial boot image queued after 180s; MODE selects, ACTION queues");
}
void loop() {
 uint32_t now=millis();
 if(modeButton.sample(digitalRead(ModePin)==LOW,now)) {
  page=(page+1)%2;
  Serial.printf("SELECT page=%u; press ACTION to request display update\n",page);
 }
 if(actionButton.sample(digitalRead(ActionPin)==LOW,now)) {
  updates.request();
  Serial.printf("QUEUED latest page=%u; coalesced; wait=%lu ms\n",page,
   (unsigned long)updates.remaining(now));
 }
 if(updates.due(now)) refresh();
 if(uint32_t(now-lastLog)>=10000) {
  lastLog=now;
  Serial.printf("HEALTH=%s pending=%u page=%u cooldown_ms=%lu\n",
   health==Health::Error ? "ERROR" : health==Health::Ready ? "READY" : "COOLDOWN",
   updates.pending,page,(unsigned long)updates.remaining(millis()));
 }
 delay(5);
}
