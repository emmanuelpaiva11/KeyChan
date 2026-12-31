// SPDX-License-Identifier: MIT
#include "Arduino.h"
#include <assert.h>
#include <vector>
#include <utility>
#include <stdio.h>
MockSerial Serial;
static uint32_t clockMs=0;
static unsigned waits=0, failWait=0;
static bool inWait=false;
static unsigned transientReads=0;
static uint32_t waitStarted=0;
static int pins[32]={};
static std::vector<std::pair<bool,uint8_t>> bytes;
uint32_t millis(){ return clockMs; }
void delay(uint32_t ms){ clockMs+=ms; }
void pinMode(uint8_t,uint8_t){}
void digitalWrite(uint8_t pin,uint8_t value){ pins[pin]=value; }
int digitalRead(uint8_t){
 if(!inWait){++waits; inWait=true; waitStarted=clockMs;}
 if(waits==failWait) return LOW;
 if(transientReads){--transientReads;return LOW;}
 inWait=false; return HIGH;
}
#include "../KeyChanDemo/src/waveshare/EPD_1in54e.h"
void GPIO_Mode(UWORD,UWORD){}
UBYTE DEV_Module_Init(){pins[EPD_PWR_PIN]=HIGH;return 0;}
void DEV_Module_Exit(){pins[EPD_PWR_PIN]=LOW;pins[EPD_RST_PIN]=LOW;}
void DEV_SPI_WriteByte(UBYTE b){bytes.emplace_back(pins[EPD_DC_PIN]!=0,b);}
UBYTE DEV_SPI_ReadByte(){return 0;}
void DEV_SPI_Write_nByte(UBYTE *p, UDOUBLE n){for(UDOUBLE i=0;i<n;++i)DEV_SPI_WriteByte(p[i]);}
#include "../KeyChanDemo/src/waveshare/EPD_1in54e.cpp"
static void reset(unsigned fail=0){clockMs=0;waits=0;failWait=fail;inWait=false;transientReads=0;bytes.clear();}
static bool command(uint8_t c){for(auto b:bytes)if(!b.first&&b.second==c)return true;return false;}
int main(){
 static uint8_t image[EPD_1IN54E_FRAME_BYTES]={};
 for(unsigned i=0;i<sizeof(image);++i) image[i]=uint8_t(i);
 reset(); transientReads=3; assert(EPD_1IN54E_Init()); assert(waits==2);
 assert(pins[EPD_RST_PIN]==HIGH && command(0xe9));
 assert(clockMs>=120); // 3 LOW polls added 30ms, then HIGH released wait
 assert(EPD_1IN54E_Display(image)); assert(waits==5);
 assert(command(0x10)&&command(0x04)&&command(0x12)&&command(0x02));
 EPD_1IN54E_Sleep(); assert(command(0x07));
 assert(bytes.back().first&&bytes.back().second==0xa5);
 // Exact success stream: init, frame command + all bytes, power on, refresh,
 // power off and sleep, including every data parameter and no extra bytes.
 size_t pos=0;
 auto expect=[&](bool data,uint8_t value){assert(pos<bytes.size());
  assert(bytes[pos].first==data&&bytes[pos].second==value);++pos;};
 expect(false,0xe9);expect(true,1);expect(false,0x10);
 for(unsigned i=0;i<sizeof(image);++i)expect(true,image[i]);
 expect(false,4);expect(false,0x12);expect(true,0);
 expect(false,2);expect(true,0);expect(false,7);expect(true,0xa5);
 assert(pos==bytes.size());
 for(unsigned f=1;f<=5;++f){
  reset(f); bool ok=EPD_1IN54E_Init();
  if(ok)ok=EPD_1IN54E_Display(image);
  assert(!ok&&waits==f&&clockMs>=60000&&clockMs<61000);
  if(f<=3)assert(!command(0x12));
  if(f==4)assert(command(0x12)&&!command(0x02));
  if(f==5)assert(command(0x02));
 }
 reset(1); clockMs=UINT32_MAX-1000;
 assert(!EPD_1IN54E_Init());
 assert(waitStarted==UINT32_MAX-960); // reset delays did not cross boundary
 assert(clockMs<waitStarted); // wrap happened INSIDE the timed BUSY wait
 assert(uint32_t(clockMs-waitStarted)==60000);
 puts("PASS: real driver init/refresh/sleep command path; LOW BUSY timeout propagated at all five wait sites; no subsequent refresh commands after failure; rollover");
}
