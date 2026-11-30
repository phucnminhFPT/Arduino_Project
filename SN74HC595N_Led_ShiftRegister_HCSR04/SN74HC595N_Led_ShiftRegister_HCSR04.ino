// Define chan cho HC SR04
#define Trig_pin 2
#define Echo_pin 3

// Define cho thanh ghi
#define SER 8     // Data IN
#define RCLK 9    // STCP
#define SRCLK 10  // SHCP
#define SRCLR 11  // MR

void setup() {
  // Setup che do cho HC SR04
  pinMode(Trig_pin, OUTPUT);
  pinMode(Echo_pin, INPUT);

  // Setup cho HC595
  pinMode(SER, OUTPUT);  // Data in
  pinMode(RCLK, OUTPUT);
  pinMode(SRCLK, OUTPUT);
  pinMode(SRCLR, OUTPUT);

  digitalWrite(SRCLR, HIGH);

  digitalWrite(SRCLK, LOW);
  digitalWrite(RCLK, LOW);

  byte data = 0b00000000;

  Serial.begin(9600);
}

byte pattern[] = {
  0b00000000,
  0b00000001,
  0b00000010,
  0b00000100,
  0b00001000,
  0b00010000,
  0b00100000,
  0b01000000,
  0b10000000,
  0b10000001,
  0b10000010,
  0b10000100,
  0b10001000,
  0b10010000,
  0b10100000,
  0b11000000,
  0b11000001,
  0b11000010,
  0b11000100,
  0b11001000,
  0b11010000,
  0b11100000,
  0b11100001,
  0b11100010,
  0b11100100,
  0b11101000,
  0b11110000,
  0b11110001,
  0b11110010,
  0b11110100,
  0b11111000,
  0b11111001,
  0b11111010,
  0b11111100,
  0b11111101,
  0b11111110,
  0b11111111
};
void loop() {
  // Phát xung Trigger
  digitalWrite(Trig_pin, LOW);
  delayMicroseconds(2);

  digitalWrite(Trig_pin, HIGH);
  delayMicroseconds(10);

  digitalWrite(Trig_pin, LOW);

  // Đọc thời gian Echo
  unsigned long duration = pulseIn(Echo_pin, HIGH);

  // Tính khoảng cách (cm)
  float distance = duration * 0.0343 / 2;

  // In kết quả Serial
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Nap data vao thanh ghi

  if (distance >= 0 && distance <= 3) {  // Tat led 1
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11111111);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 3 && distance <= 5) {  // Tat led 1, 2
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11111110);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 5 && distance <= 8) {  // Tat led 1, 2, 3
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11111100);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 8 && distance <= 10) {  // Tat led 1, 2, 3, 4
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11111000);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 10 && distance <= 12) {  // Tat led 1, 2, 3, 4, 5
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11110000);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 12 && distance <= 14) {  // Tat led 1, 2, 3, 4, 5, 6
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11100000);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 14 && distance <= 17) { // Tat led 1, 2, 3, 4, 5, 6, 7
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b11000000);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else if (distance > 17 && distance <= 20) { // Tat led 1, 2, 3, 4, 5, 6, 7, 8
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b10000000);
    digitalWrite(RCLK, HIGH);
    delay(200);
  } else {
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, LSBFIRST, 0b00000000);
    digitalWrite(RCLK, HIGH);
    delay(200);
  }
}
