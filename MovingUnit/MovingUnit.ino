#include <RH_ASK.h>
#include <SPI.h>

// Speed, RX pin, TX pin, PTT pin, inversion
RH_ASK radio(2000, 11, 12, 10, false);
const uint8_t message[] = { 80, 73, 78, 71 }; // PING

void setup() {
  Serial.begin(9600);
  if (!radio.init()) {
    Serial.println("Radio init failed");
    while (true) delay(1000);
  }
}

void loop() {
  radio.send(message, sizeof(message));
  radio.waitPacketSent();
  delay(500);
}
