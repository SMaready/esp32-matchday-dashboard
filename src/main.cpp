#include <Arduino.h>

unsigned long lastPrintMs {};
unsigned long count {};

constexpr unsigned long kPrintIntervalMs = 1000;

void setup()
{
  // Setup code here. Runs once.

  // Initialize serial communication
  Serial.begin(115200);
}

void loop()
{
  // Main code here.

  unsigned long nowMs = millis();
  if (nowMs - lastPrintMs >= kPrintIntervalMs)
  {
    lastPrintMs = nowMs;
    count++;
    Serial.println(count);
  }
}

//-------------------------------------------------

// Function definitions here:
