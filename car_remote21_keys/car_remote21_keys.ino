#include <IRremote.hpp>

#define IR_PIN 33

// L298N pins
#define IN1 14
#define IN2 27
#define IN3 26
#define IN4 25
void setup() {
  Serial.begin(115200);

  // Setup co IR hong ngoai
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("IR Remote Ready!");

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

// Forward
void forward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Backward
void backward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Turn left
void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Turn right
void turnRight() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Stop
void stopCar() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void loop() {
  if (IrReceiver.decode()) {

    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {

      byte command = IrReceiver.decodedIRData.command;
      switch (command) {
        case 0x18:  // Len : 2
          {
            Serial.println("UP");
            forward();
            break;
          }
        // Xuong : 8
        case 0x52:
          {
            Serial.println("DOWN");
            backward();
            break;
          }
          // Trai : 4
        case 0x4:
          {
            turnLeft();
            Serial.println("LEFT");
            break;
          }
        // Phai : 6
        case 0x5A:
          {
            turnRight();
            Serial.println("RIGHT");
            break;
          }
        case 0x1c:
          {
            stopCar();
            break;
          }
      }
    }
    IrReceiver.resume();
  }
}
