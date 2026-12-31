// SPDX-License-Identifier: MIT
// Minimal host-only Arduino interface for testing the real vendored driver.
#pragma once
#include <stdint.h>
#include <stddef.h>
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
uint32_t millis();
void delay(uint32_t);
void pinMode(uint8_t,uint8_t);
void digitalWrite(uint8_t,uint8_t);
int digitalRead(uint8_t);
struct MockSerial { void print(const char*) {} void begin(unsigned long) {} };
extern MockSerial Serial;
