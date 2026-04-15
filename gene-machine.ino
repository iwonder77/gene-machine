/**
 * Project: Gene Machine interactive
 * File: gene-machine.ino
 * Description: Embedded tags are scanned with RFID modules to detect nucleotide 
 *              pair pieces, then LED lights are animated and UDP packets are sent 
 *              according to order/sequence of nucelotide pieces
 *
 * Author: Isai Sanchez
 * Date: 3-16-26
 * MCU Board: Waveshare ESP32-S3-ETH
 * Hardware:
 *  - RFID2 Module: M5Stack RFID2 (WS1850S, I2C @ 0x28)
 *  - I2C Multiplexer: TCA9548A
 * Libraries:
 *  - Wire.h
 *  - MFRC522v2.h (https://github.com/OSSLibraries/Arduino_MFRC522v2/tree/master)
 *  - MFRC522DriverI2C.h
 *  - MFRC522Debug.h
 * Notes:
 *  - ESP32-S3 GPIO matrix allows I2C on almost any pin via Wire.begin(SDA_PIN, SCL_PIN)
 *  - WS1850S version check bypassed — known quirk with this module vs pure MFRC522
 *
 * (c) Thanksgiving Point Exhibits Electronics Team — 2025
 */

#include <Wire.h>

#include "src/Config.h"
#include "src/Reader.h"
#include "src/Event.h"

#define LED_PIN 17

Reader reader = { "ch_0", 0 };
uint32_t last_poll_time = 0;

void onEvent(const Event& event) {
  // sequencer.handleEvent(event);
  event.type == EventType::PieceRemoved ? digitalWrite(LED_PIN, LOW) : digitalWrite(LED_PIN, HIGH);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) { delay(10); }  // wait for USB CDC Serial on ESP32-S3

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Wire.begin(config::I2C_SDA, config::I2C_SCL);
  Wire.begin();
  Wire.setClock(400000);  // RFID2 supports 400 kHz fast mode; reduces read latency
  delay(100);

  reader.init();
  reader.setCallback(onEvent);

  Serial.println("=== RFID Scanner Ready ===");
}

void loop() {
  uint32_t now = millis();
  if (now - last_poll_time >= config::POLL_INTERVAL_MS) {
    reader.update();
    last_poll_time = now;
  }
}
