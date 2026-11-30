
#include <IRremote.hpp>

#define IR_PIN 3

const int Led_pin = LED_BUILTIN;

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(IR_PIN, DISABLE_LED_FEEDBACK);

  pinMode(Led_pin, OUTPUT);
  digitalWrite(Led_pin, LOW);
}

void loop() {
  if (IrReceiver.decode()) {

    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {

      byte command = IrReceiver.decodedIRData.command;

      switch (command) {

        case 0x16:
          digitalWrite(Led_pin, LOW);
          Serial.println("LED OFF");
          break;

        case 0x0C:
          digitalWrite(Led_pin, HIGH);
          Serial.println("LED ON");
          break;
      }
    }

    IrReceiver.resume();
  }
}
