#include <Arduino.h>
#include <math.h>
#include "config.h"
#include "publisher.h"

static bool binaryMode = false; // text mode at power-up
static uint8_t seqNum = 0;

void publisherBegin()
{
    Serial.begin(SERIAL_BAUD);
}

void publisherHandleCommands()
{
    while (Serial.available() > 0)
    {
        char c = (char)Serial.read();
        if (c == 'B')
            binaryMode = true;
        else if (c == 'T')
            binaryMode = false;
    }
}

bool publisherIsBinary() { return binaryMode; }

void publisherEncode(uint8_t out[12], uint8_t seq, uint32_t ms, float pitchDeg, float rollDeg, bool valid){
    int16_t pi = (int16_t)lroundf(pitchDeg * 100.0f);
    int16_t ri = (int16_t)lroundf(rollDeg * 100.0f);
    out[0] = PACKET_SYNC;
    out[1] = seq;
    out[2] = (uint8_t)(ms);
    out[3] = (uint8_t)(ms >> 8);
    out[4] = (uint8_t)(ms >> 16);
    out[5] = (uint8_t)(ms >> 24);
    out[6] = (uint8_t)(pi);
    out[7] = (uint8_t)(pi >> 8);
    out[8] = (uint8_t)(ri);
    out[9] = (uint8_t)(ri >> 8);
    out[10] = valid ? 1 : 0;
    uint8_t cs = 0;
    for (uint8_t i = 0; i < 11; i++)
        cs ^= out[i];
    out[11] = cs;
}

void publisherSend(float pitchDeg, float rollDeg, bool valid)
{
    if (binaryMode)
    {
        uint8_t p[PACKET_LEN];
        publisherEncode(p, seqNum, millis(), pitchDeg, rollDeg, valid);
        Serial.write(p, sizeof(p));
    }
    else
    {
        Serial.print(millis());
        Serial.print(',');
        Serial.print(seqNum);
        Serial.print(',');
        Serial.print(pitchDeg, 2);
        Serial.print(',');
        Serial.print(rollDeg, 2);
        Serial.print(',');
        Serial.println(valid ? 1 : 0);
    }
    seqNum++;
}
