// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KeyChan contributors
#include "../KeyChanDemo/src/Core.h"
#include <assert.h>
#include <stdio.h>
using namespace keychan;
int main() {
 Button b;
 assert(!b.sample(true,0)); assert(!b.sample(false,10));
 assert(!b.sample(true,20)); assert(!b.sample(true,54));
 assert(b.sample(true,55)); assert(!b.sample(true,1000));
 assert(!b.sample(false,1001)); assert(!b.sample(false,1036));
 assert(!b.sample(true,1040)); assert(b.sample(true,1075));
 Button wrap; wrap.sample(true,0xfffffff0U);
 assert(!wrap.sample(true,0x12)); assert(wrap.sample(true,0x13));
 Scheduler s;
 assert(!s.due(0)); assert(!s.due(179999)); assert(s.due(180000));
 s.request(); s.request(); s.complete(200000);
 assert(!s.pending); assert(!s.due(999999));
 s.request(); assert(!s.due(379999)); assert(s.due(380000));
 // Same completion path for success and partial failure, no automatic retry.
 s.complete(0xfffffff0U); s.request();
 assert(!s.due(0x10)); assert(s.due(uint32_t(0xfffffff0U+RefreshGapMs)));
 assert(s.remaining(0x10)==RefreshGapMs-32);
 struct Guard { uint32_t before; Frame f; uint32_t after; } g;
 g.before=0xdeadbeef; g.after=0xcafebabe; g.f.clear();
 assert(g.f.data[0]==0x11 && g.f.data[Frame::Bytes-1]==0x11);
 assert(g.f.pixel(0,0,3)); assert(g.f.data[0]==0x31);
 assert(g.f.pixel(1,0,5)); assert(g.f.data[0]==0x35);
 assert(g.f.pixel(239,239,6)); assert(g.f.data[Frame::Bytes-1]==0x16);
 for(int c=0;c<256;++c) {
  bool valid=c<=3||c==5||c==6;
  assert(g.f.pixel(100,100,uint8_t(c))==valid);
 }
 assert(!g.f.pixel(-1,0,0)); assert(!g.f.pixel(0,-1,0));
 assert(!g.f.pixel(240,0,0)); assert(!g.f.pixel(0,240,0));
 for(int y=-3;y<244;++y) for(int x=-3;x<244;++x) g.f.pixel(x,y,2);
 g.f.text(-5,-5,"KEYCHAN",8); g.f.text(239,239,"ABC",8);
 assert(g.before==0xdeadbeef && g.after==0xcafebabe);
 // Independent expected row strings verify both glyph packing and rendered pixels.
 const char* letters="ACERKEYCHAN";
 const char* expected[]={"010101111101101","011100100100011","111100110100111",
 "110101110101101","101101110101101","111100110100111","101101010010010",
 "011100100100011","101101111101101","010101111101101","101111111111101"};
 g.f.clear(); g.f.text(0,0,letters,1);
 for(int i=0;letters[i];++i) for(int k=0;k<15;++k) {
  bool on=expected[i][k]=='1';
  assert(bool(Frame::glyph(letters[i]) & (1U<<(14-k)))==on);
  int x=i*4+k%3, y=k/3;
  uint8_t v=g.f.data[(y*Frame::Width+x)/2];
  assert(((x&1)?(v&15):(v>>4))==(on?0:1));
 }
 uint8_t snapshot[Frame::Bytes]; memcpy(snapshot,g.f.data,Frame::Bytes);
 g.f.text(0,0,"A",0); g.f.text(0,0,"A",9);
 assert(memcmp(snapshot,g.f.data,Frame::Bytes)==0);
 // Emit the actual packed glyphs for reproducible visual inspection.
 const char* all="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";
 for(const char* c=all;*c;++c) {
  printf("%c\n",*c);
  for(int row=0;row<5;++row) {
   for(int col=0;col<3;++col) putchar(Frame::glyph(*c)&(1U<<(14-row*3-col))?'#':'.');
   putchar('\n');
  }
 }
 puts("PASS: debounce/bounce/held/release/wrap, scheduling/coalescing/failure cooldown/wrap, framebuffer nibble/palette/bounds/canaries");
 return 0;
}
