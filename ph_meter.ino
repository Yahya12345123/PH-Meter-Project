int seg[8] = {3, 4, 5, 6, 7, 8, 9, 2};
int digit[4] = {A1, A2, A3, A4};
const int phPin = A0;

byte segCode[10] = {
  0b00111111,
  0b00000110,
  0b01011011,
  0b01001111,
  0b01100110,
  0b01101101,
  0b01111101,
  0b00000111,
  0b01111111,
  0b01101111
};

float cal_ph7_voltage = 2.72;
float cal_ph4_voltage = 3.18;

void displayDigit(int number, bool dp) {
  byte code = segCode[number];
  for (int i = 0; i < 7; i++) digitalWrite(seg[i], (code >> i) & 1);
  digitalWrite(seg[7], dp ? HIGH : LOW);
}

void displayNumber(float value) {
  int d[4];
  bool dp[4] = {false, false, false, false};
  int s = value * 100;
  if (s < 0) s = 0;
  if (s > 9999) s = 9999;
  d[0] = (s / 1000) % 10;
  d[1] = (s / 100) % 10;
  d[2] = (s / 10) % 10;
  d[3] = s % 10;
  dp[1] = true;
  for (int i = 0; i < 4; i++) {
    digitalWrite(digit[i], LOW);
    displayDigit(d[i], dp[i]);
    delay(2);
    digitalWrite(digit[i], HIGH);
  }
}

float readPH() {
  long sum = 0;
  for (int i = 0; i < 50; i++) {
    sum += analogRead(phPin);
    delay(2);
  }
  float raw = sum / 50.0;
  float voltage = raw * (5.0 / 1023.0);
  float slope = (7.0 - 4.0) / (cal_ph7_voltage - cal_ph4_voltage);
  return 7.0 - slope * (voltage - cal_ph7_voltage);
}

void setup() {
  for (int i = 0; i < 8; i++) pinMode(seg[i], OUTPUT);
  for (int i = 0; i < 4; i++) pinMode(digit[i], OUTPUT);
  Serial.begin(9600);
}

void loop() {
  float ph = readPH();
  Serial.println(ph);
  displayNumber(ph);
}
