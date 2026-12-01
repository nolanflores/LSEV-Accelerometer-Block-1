// LSEV-Accelerometer-Block-1.ino - Section 3.4 Accelerometer Data Code
// Arduino Uno R3 + ShillehTek ADXL345 (I2C, 400 kHz)
//
// Main loop and validity checker. The other blocks live in their own files:
//   config.h        range, rates, alpha, limits
//   accel_driver    I2C register access, counts-to-g
//   filter          5 Hz low-pass
//   tilt            roll and pitch
//   publisher       packet formatting and serial output
//
// Wiring: 5V->5V, GND->GND, SDA->A4, SCL->A5, CS->3.3V
// Serial: 115200 baud. Select text or binary output at compile time.

#include <Arduino.h>
#include "config.h"
#include "accel_driver.h"
#include "filter.h"
#include "tilt.h"
#include "publisher.h"

static LowPass3 lp;
static uint32_t lastTickUs = 0;
static uint8_t tickCount = 0;
static uint8_t missCount = 0;
static bool outOfRange = false;
#if !PUBLISHER_BINARY_MODE
static uint16_t goodSamples = 0;
static uint32_t lastReportMs = 0;
#endif

void setup(){
    publisherBegin();
    accelBegin();

    uint8_t id = 0;
    bool ok = accelProbe(id);
    while(!ok || id != DEVID_EXPECTED){
#if !PUBLISHER_BINARY_MODE
        Serial.print(F("ERROR: ADXL345 not found. DEVID read = 0x"));
        Serial.println(ok ? id : 0, HEX);
        Serial.println(F("Check wiring (SDA A4, SCL A5, CS to 3.3V, 5V, GND)."));
#endif
        delay(1000);
        ok = accelProbe(id);
    }
#if !PUBLISHER_BINARY_MODE
    Serial.println(F("ADXL345 DEVID 0xE5 OK"));
#endif

    if(!accelConfigure()){
#if !PUBLISHER_BINARY_MODE
        Serial.println(F("WARNING: sensor configuration write failed"));
#endif
    }

    filterReset(lp);
#if !PUBLISHER_BINARY_MODE
    Serial.println(F("seq\tpitch_deg\troll_deg\tvalid"));
#endif
    lastTickUs = micros();
#if !PUBLISHER_BINARY_MODE
    lastReportMs = millis();
#endif
}

void loop()
{
    // run once every 10 ms (100 Hz)
    if((uint32_t)(micros() - lastTickUs) < SAMPLE_PERIOD_US)
        return;
    lastTickUs += SAMPLE_PERIOD_US;

    int16_t rx, ry, rz;
    if(accelReadRaw(rx, ry, rz)){
        missCount = 0;
#if !PUBLISHER_BINARY_MODE
        goodSamples++;
#endif
        float ax, ay, az;
        accelCountsToG(rx, ry, rz, ax, ay, az);
        outOfRange = accelSaturated(rx, ry, rz);
        filterUpdate(lp, ax, ay, az);
    }
    else if(missCount < 255){
        missCount++;
    }

    // validity checker: stale (5 missed samples), saturated, or not yet seeded
    bool valid = lp.seeded && (missCount < MISS_LIMIT) && !outOfRange;

    // output at 20 Hz
    if(++tickCount >= OUT_DIV){
        tickCount = 0;
        float pitchDeg, rollDeg;
        tiltCompute(lp.x, lp.y, lp.z, pitchDeg, rollDeg);
        publisherSend(pitchDeg, rollDeg, valid);
    }

#if !PUBLISHER_BINARY_MODE
    // Report completed reads every 10 s (expect 1000 +/- 10).
    if((millis() - lastReportMs) >= SAMPLE_REPORT_MS){
        lastReportMs += SAMPLE_REPORT_MS;
        Serial.print(F("SAMPLES_10S\t"));
        Serial.println(goodSamples);
        goodSamples = 0;
    }
#endif
}
