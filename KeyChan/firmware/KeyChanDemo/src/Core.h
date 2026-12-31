// SPDX-License-Identifier: MIT
// Copyright (c) 2026 KeyChan contributors
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace keychan {
constexpr uint32_t RefreshGapMs = 180000;
struct Button {
  bool raw = false, stable = false;
  uint32_t changed = 0;
  bool sample(bool pressed, uint32_t now) {
    if (pressed != raw) { raw = pressed; changed = now; }
    if (raw != stable && uint32_t(now - changed) >= 35) {
      stable = raw;
      return stable; // one event per debounced press, never release/repeat
    }
    return false;
  }
};
struct Scheduler {
  bool pending = true;
  uint32_t finished = 0;
  // Initial quarantine also protects against rapid MCU resets while EPD retains state.
  bool due(uint32_t now) const { return pending && uint32_t(now - finished) >= RefreshGapMs; }
  void request() { pending = true; }
  void complete(uint32_t now) { finished = now; pending = false; }
  uint32_t remaining(uint32_t now) const {
    uint32_t elapsed = now - finished;
    return elapsed >= RefreshGapMs ? 0 : RefreshGapMs - elapsed;
  }
};
struct Frame {
  static constexpr int Width = 240, Height = 240;
  static constexpr size_t Bytes = Width * Height / 2;
  uint8_t data[Bytes];
  static bool valid(uint8_t c) { return c <= 3 || c == 5 || c == 6; }
  void clear(uint8_t c = 1) { if (valid(c)) memset(data, (c << 4) | c, Bytes); }
  bool pixel(int x, int y, uint8_t c) {
    if (x < 0 || x >= Width || y < 0 || y >= Height || !valid(c)) return false;
    size_t i = (size_t(y) * Width + x) / 2;
    if (x & 1) data[i] = (data[i] & 0xf0) | c;
    else data[i] = (data[i] & 0x0f) | (c << 4);
    return true;
  }
  // Original row-major 3x5 glyphs: five explicit top-to-bottom rows.
  static constexpr uint16_t rows(uint8_t a,uint8_t b,uint8_t c,uint8_t d,uint8_t e) {
    return uint16_t((a<<12)|(b<<9)|(c<<6)|(d<<3)|e);
  }
  static uint16_t glyph(char c) {
    switch(c) {
      case '0': return rows(0b111,0b101,0b101,0b101,0b111);
      case '1': return rows(0b010,0b110,0b010,0b010,0b111);
      case '2': return rows(0b110,0b001,0b010,0b100,0b111);
      case '3': return rows(0b110,0b001,0b010,0b001,0b110);
      case '4': return rows(0b101,0b101,0b111,0b001,0b001);
      case '5': return rows(0b111,0b100,0b110,0b001,0b110);
      case '6': return rows(0b011,0b100,0b110,0b101,0b010);
      case '7': return rows(0b111,0b001,0b010,0b010,0b010);
      case '8': return rows(0b010,0b101,0b010,0b101,0b010);
      case '9': return rows(0b010,0b101,0b011,0b001,0b110);
      case 'A': return rows(0b010,0b101,0b111,0b101,0b101);
      case 'B': return rows(0b110,0b101,0b110,0b101,0b110);
      case 'C': return rows(0b011,0b100,0b100,0b100,0b011);
      case 'D': return rows(0b110,0b101,0b101,0b101,0b110);
      case 'E': return rows(0b111,0b100,0b110,0b100,0b111);
      case 'F': return rows(0b111,0b100,0b110,0b100,0b100);
      case 'G': return rows(0b011,0b100,0b101,0b101,0b011);
      case 'H': return rows(0b101,0b101,0b111,0b101,0b101);
      case 'I': return rows(0b111,0b010,0b010,0b010,0b111);
      case 'J': return rows(0b001,0b001,0b001,0b101,0b010);
      case 'K': return rows(0b101,0b101,0b110,0b101,0b101);
      case 'L': return rows(0b100,0b100,0b100,0b100,0b111);
      case 'M': return rows(0b101,0b111,0b111,0b101,0b101);
      case 'N': return rows(0b101,0b111,0b111,0b111,0b101);
      case 'O': return rows(0b010,0b101,0b101,0b101,0b010);
      case 'P': return rows(0b110,0b101,0b110,0b100,0b100);
      case 'Q': return rows(0b010,0b101,0b101,0b111,0b011);
      case 'R': return rows(0b110,0b101,0b110,0b101,0b101);
      case 'S': return rows(0b011,0b100,0b010,0b001,0b110);
      case 'T': return rows(0b111,0b010,0b010,0b010,0b010);
      case 'U': return rows(0b101,0b101,0b101,0b101,0b111);
      case 'V': return rows(0b101,0b101,0b101,0b101,0b010);
      case 'W': return rows(0b101,0b101,0b111,0b111,0b101);
      case 'X': return rows(0b101,0b101,0b010,0b101,0b101);
      case 'Y': return rows(0b101,0b101,0b010,0b010,0b010);
      case 'Z': return rows(0b111,0b001,0b010,0b100,0b111);
      case '-': return rows(0b000,0b000,0b111,0b000,0b000);
      default: return 0;
    }
  }
  void text(int x, int y, const char *s, int scale=2, uint8_t c=0) {
    if (scale < 1 || scale > 8) return;
    for (; *s && x < Width; ++s, x += 4*scale) {
      uint16_t bits = glyph(*s);
      for (int row=0; row<5; ++row) for (int col=0; col<3; ++col)
        if (bits & (1U << (14 - row*3-col)))
          for (int a=0;a<scale;++a) for(int b=0;b<scale;++b)
            pixel(x+col*scale+a,y+row*scale+b,c);
    }
  }
};
}
