/*
  PMIC Fault Check Example

  This example shows how to check the PMIC fault states

  Circuit:
  - Arduino MKR board

  created 21 Aug 2019
  by Riccardo Rizzo

  This sample code is part of the public domain.
*/

#include <Arduino_PMIC.h>

void setup() {
  Serial.begin(9600);
  // This sketch only reads the PMIC. The board core may have configured
  // it before setup(). If the host watchdog is active (40 s by default),
  // it can restore register defaults. We leave it running so we can observe
  // that transition (BQ24195 datasheet, section 8.4.1).
  while (!PMIC.beginMonitoring()) {
    Serial.println("Failed to initialize PMIC. Retrying...");
    delay(1000);
  }
}

void printFaults(byte faults) {
  Serial.println(faults, HEX);
  if (faults & 0x80) {
    Serial.println("Default mode (power-on or watchdog expiry)");
  }

  switch (faults & 0x30) {
    case INPUT_OVER_VOLTAGE:
      Serial.println("Input voltage fault");
      break;
    case THERMAL_SHUTDOWN:
      Serial.println("Thermal shutdown");
      break;
    case CHARGE_SAFETY_TIME_EXPIRED:
      Serial.println("Charge safety timer expired");
      break;
  }

  if (faults & 0x08) {
    Serial.println("Battery overvoltage");
  }

  switch (faults & 0x07) {
    case LOWER_THRESHOLD_TEMPERATURE_FAULT:
      Serial.println("Low temperature fault");
      break;
    case HIGHER_THRESHOLD_TEMPERATURE_FAULT:
      Serial.println("High temperature fault");
      break;
  }
}

void loop() {
  byte status, latchedFaults, currentFaults;
  byte acknowledgedHistory = 0;
  if (PMIC.readStatus(status, latchedFaults, currentFaults, &acknowledgedHistory)) {
    Serial.print("System status 0x");
    Serial.println(status, HEX);
    // Decode each sample separately. Combining two charge fault codes
    // with a bitwise OR can produce a different fault.
    Serial.print("Latched faults 0x");
    printFaults(latchedFaults);
    Serial.print("Current faults 0x");
    printFaults(currentFaults);
  } else {
    Serial.println("PMIC read failed. Current faults are unknown.");
    // The first fault read may have acknowledged an event before the error.
    if (acknowledgedHistory != 0) {
      Serial.print("Latched faults 0x");
      printFaults(acknowledgedHistory);
    }
  }
  delay(1000);
}
