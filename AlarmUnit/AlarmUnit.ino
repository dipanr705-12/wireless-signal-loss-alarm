#include <RH_ASK.h>
#include <SPI.h>
#include <string.h>

RH_ASK radio(2000, 11, 12, 10, false);
const uint8_t BUZZER = 8;
const unsigned long TIMEOUT_MS = 3000;
unsigned long lastSeen;
bool receivedOnce = false;

void setup() {
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, HIGH);
  Serial.begin(9600);
  if (!radio.init()) {
    Serial.println("Radio init failed");
    while (true) delay(1000);
  }
  lastSeen = millis();
}

void loop() {
  uint8_t buf[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t len = sizeof(buf);
  if (radio.recv(buf, &len)) {
    if (len == 4 && memcmp(buf, "PING", 4) == 0) {
      lastSeen = millis();
      receivedOnce = true;
    }
  }
  bool alarmOn = !receivedOnce ||
                 (millis() - lastSeen >= TIMEOUT_MS);
  digitalWrite(BUZZER, alarmOn ? HIGH : LOW);
}
