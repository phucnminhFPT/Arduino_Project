#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n===== ESP32 CHIP INFORMATION =====");

  // Chip model
  Serial.print("Chip Model: ");
  Serial.println(ESP.getChipModel());

  // Chip revision
  Serial.print("Chip Revision: ");
  Serial.println(ESP.getChipRevision());

  // CPU cores
  Serial.print("CPU Cores: ");
  Serial.println(ESP.getChipCores());

  // CPU frequency
  Serial.print("CPU Frequency: ");
  Serial.print(ESP.getCpuFreqMHz());
  Serial.println(" MHz");

  // Flash memory
  Serial.print("Flash Size: ");
  Serial.print(ESP.getFlashChipSize() / (1024 * 1024));
  Serial.println(" MB");

  // Flash speed
  Serial.print("Flash Speed: ");
  Serial.print(ESP.getFlashChipSpeed() / 1000000);
  Serial.println(" MHz");

  // SDK version
  Serial.print("ESP-IDF Version: ");
  Serial.println(ESP.getSdkVersion());

  // MAC Address
  Serial.print("MAC Address: ");
  Serial.println(ESP.getEfuseMac(), HEX);

  Serial.println("==================================");
}

void loop() {
}
