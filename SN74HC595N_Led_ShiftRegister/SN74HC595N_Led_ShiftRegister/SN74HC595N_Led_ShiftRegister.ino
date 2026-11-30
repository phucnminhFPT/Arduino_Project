#define SER 8     // Data IN
#define RCLK 9    // STCP
#define SRCLK 10  // SHCP
#define SRCLR 11  // MR

void setup() {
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


  for (int i = 0; i < sizeof(pattern); i++) {
    digitalWrite(RCLK, LOW);
    shiftOut(SER, SRCLK, MSBFIRST, pattern[i]);
    digitalWrite(RCLK, HIGH);

    Serial.println(pattern[i], BIN);
    delay(300);
  }
}
