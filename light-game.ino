#include <Arduino.h>
#include <FastLED.h>

#define LED_PIN 10
#define NUM_LEDS 8
#define BRIGHTNESS 64
CRGB leds[NUM_LEDS];

int latchPin = 8;
int dataPin = 9;
int clockPin = 7;

// Holds the current state of all 8 buttons
byte switchVar1 = 0;

byte shiftIn(int myDataPin, int myClockPin);

void setup()
{
    Serial.begin(9600);

    pinMode(latchPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(dataPin, INPUT);

    FastLED.addLeds<WS2812, LED_PIN, RGB>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);

    // Flash all LEDs
    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CRGB::Red;
    }

    FastLED.show();
    delay(1000);

    // Turn off LEDs
    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CRGB::Black;
    }

    FastLED.show();
}

void loop()
{
    // --- Read the shift register ---
    // Pulse the latch pin to capture parallel data
    latchPulse(latchPin);

    // Shift in all 8 bits
    switchVar1 = shiftIn(dataPin, clockPin);

    Serial.println(switchVar1, BIN);
    // Convert byte to an array: buttons[0] = button 0, buttons[7] = button 7
    // Each element is true (1) if pressed, false (0) if not
    bool buttons[8];
    for (int n = 0; n < 8; n++)
    {
        buttons[n] = (switchVar1 >> n) & 1;
    }

    // Debug: print button array like [0,0,1,0,0,0,0,0]
    printButtonArray(buttons);

    // --- Update LEDs based on button array ---

    for (int n = 0; n < NUM_LEDS; n++)
    {
        if (buttons[n])
        {
            // Button n is pressed - blue
            leds[n] = CRGB::Blue;
        }
        else
        {
            // Button n is NOT pressed - green
            leds[n] = CRGB::Green;
        }
    }

    printLEDsArray(leds);
    FastLED.show();

    Serial.println("-------------------");
    delay(50);
}

void latchPulse(int latchPin) {
    digitalWrite(latchPin, HIGH);
    delayMicroseconds(20);
    digitalWrite(latchPin, LOW);
}

void printButtonArray(bool buttons[8]) {
    Serial.print("[");
    for (int n = 0; n < 8; n++)
    {
        Serial.print(buttons[n]);
        if (n < 7)
        {
            Serial.print(",");
        }
    }
    Serial.println("]");
}

void printLEDsArray(CRGB leds[NUM_LEDS]) {
    Serial.print("LEDs: [");
    for (int n = 0; n < NUM_LEDS; n++)
    {
        Serial.print("(");
        Serial.print(leds[n].r);
        Serial.print(",");
        Serial.print(leds[n].g);
        Serial.print(",");
        Serial.print(leds[n].b);
        Serial.print(")");
        if (n < NUM_LEDS - 1)
        {
            Serial.print(",");
        }
    }
    Serial.println("]");

}


// ========== shiftIn function ==========
// Reads 8 bits from a CD4021B shift register.
// Bit 7 = pin 7, Bit 0 = pin 0.
byte shiftIn(int myDataPin, int myClockPin)
{
    int i;
    int temp = 0;
    byte myDataIn = 0;

    pinMode(myClockPin, OUTPUT);
    pinMode(myDataPin, INPUT);

    for (i = 7; i >= 0; i--)
    {
        digitalWrite(myClockPin, LOW);
        delayMicroseconds(2);

        temp = digitalRead(myDataPin);
        if (temp)
        {
            myDataIn = myDataIn | (1 << i);
        }

        digitalWrite(myClockPin, HIGH);
    }

  return myDataIn;
}
