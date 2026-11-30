#include <IRremote.hpp>

#define IR_PIN 3

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  Serial.println("IR Remote Ready!");
}

void loop() {

  if (IrReceiver.decode()) {

    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {

      byte command = IrReceiver.decodedIRData.command;

      switch (command) {

        case 0x45:
          Serial.println("CH-");
          break;

        case 0x46:
          Serial.println("CH");
          break;

        case 0x47:
          Serial.println("CH+");
          break;

        case 0x44:
          Serial.println("PREV");
          break;

        case 0x40:
          Serial.println("NEXT");
          break;

        case 0x43:
          Serial.println("PLAY/PAUSE");
          break;

        case 0x07:
          Serial.println("VOL-");
          break;

        case 0x15:
          Serial.println("VOL+");
          break;

        case 0x09:
          Serial.println("EQ");
          break;

        case 0x16:
          Serial.println("0");
          break;

        case 0x19:
          Serial.println("100+");
          break;

        case 0x0D:
          Serial.println("200+");
          break;

        case 0x0C:
          Serial.println("1");
          break;

        case 0x18:
          Serial.println("2");
          break;

        case 0x5E:
          Serial.println("3");
          break;

        case 0x08:
          Serial.println("4");
          break;

        case 0x1C:
          Serial.println("5");
          break;

        case 0x5A:
          Serial.println("6");
          break;

        case 0x42:
          Serial.println("7");
          break;

        case 0x52:
          Serial.println("8");
          break;

        case 0x4A:
          Serial.println("9");
          break;

        default:
          Serial.println("Unknown Button");
          break;
      }
    }

    IrReceiver.resume();
  }
}
