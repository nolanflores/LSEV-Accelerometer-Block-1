// publisher.h - packet formatting and serial output
#ifndef PUBLISHER_H
#define PUBLISHER_H

#include <stdint.h>

/* Packet (12 bytes, little-endian):
 *   0 sync 0xAA | 1 sequence | 2-5 ms since boot | 6-7 pitch int16 (0.01 deg)
 *   8-9 roll int16 (0.01 deg) | 10 valid | 11 XOR checksum of bytes 0-10
*/

/**
 * @brief Initializes the serial publisher.
 * 
 * Serial baud rate is defined by SERIAL_BAUD in config.h
 */
void publisherBegin(void);

/**
 * @brief Encodes orientation data into a binary packet.
 *
 * @param out 12 byte output buffer receiving the packet.
 * @param seq Sequence number for the packet.
 * @param ms Timestamp in milliseconds.
 * @param pitchDeg Pitch angle in degrees.
 * @param rollDeg Roll angle in degrees.
 * @param valid Whether the orientation data is valid.
 */
void publisherEncode(uint8_t out[12], uint8_t seq, uint32_t ms, float pitchDeg, float rollDeg, bool valid);

/**
 * @brief Publishes orientation data in the configured format.
 *
 * @param pitchDeg Pitch angle in degrees.
 * @param rollDeg Roll angle in degrees.
 * @param valid Whether the orientation data is valid.
 */
void publisherSend(float pitchDeg, float rollDeg, bool valid);

#endif