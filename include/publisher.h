// publisher.h - packet formatting and serial output
//
// Packet (12 bytes, little-endian):
//   0 sync 0xAA | 1 sequence | 2-5 ms since boot | 6-7 pitch int16 (0.01 deg)
//   8-9 roll int16 (0.01 deg) | 10 valid | 11 XOR checksum of bytes 0-10
#pragma once
#include <stdint.h>

void publisherBegin();                        // start serial at 115200 baud
void publisherHandleCommands();               // 'B' = binary mode, 'T' = text mode
bool publisherIsBinary();
void publisherSend(float pitchDeg, float rollDeg, bool valid);
void publisherEncode(uint8_t out[12], uint8_t seq, uint32_t ms,
                     float pitchDeg, float rollDeg, bool valid);
