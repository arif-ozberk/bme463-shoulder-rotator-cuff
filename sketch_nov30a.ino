#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int PIN_JOY_X   = A0;     // Joystick X axis (Tam kollu servo)
const int PIN_JOY_Y   = A1;     // Joystick Y axis (Yarım kollu servo)
const int PIN_SERVO_Y = 9;      // Half Arm Servo Pin
const int PIN_SERVO_X = 10;     // Full Arm Servo Pin
const int MPU_ADDR    = 0x68;   // MPU6050 I2C address

const int JOY_MIN    = 0;
const int JOY_MAX    = 1023;
const int JOY_CENTER = 512;
const int DEADZONE   = 25;

float shoulderZeroOffset = 0.0;

Servo servoY;
Servo servoX;

void wakeMPU6050() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
}

float readRawShoulderAngle() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  int16_t ax = (Wire.read() << 8) | Wire.read();
  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();

  return atan2((float)ax, sqrt((float)ay * ay + (float)az * az)) * 180.0 / PI;
}

void drawStatusScreen(float shoulderAngle, int angleY, int angleX) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("ROTATOR CUFF MONITOR"));
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print(F("Omuz Acisi:"));

  display.setTextSize(2);
  display.setCursor(0, 27);
  display.print(shoulderAngle, 1);
  display.print(F(" deg"));

  display.setTextSize(1);
  display.setCursor(0, 52);
  display.print(F("SY:"));
  display.print(angleY);
  display.print(F(" deg  SX:"));
  display.print(angleX);
  display.print(F(" deg"));

  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("SSD1306 128x64 baslatilamadi!"));
    while (true) {
      delay(10);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.print(F("1sn Kalibrasyon..."));
  display.setCursor(0, 26);
  display.print(F("Humerusu sabit tutun"));
  display.display();

  servoY.attach(PIN_SERVO_Y);
  servoX.attach(PIN_SERVO_X);
  servoY.write(0);
  servoX.write(90);

  wakeMPU6050();
  delay(100);

  float sumAngle = 0.0;
  int sampleCount = 0;
  unsigned long calStart = millis();

  while (millis() - calStart < 1000) {
    sumAngle += readRawShoulderAngle();
    sampleCount++;
    delay(20);
  }

  if (sampleCount > 0) {
    shoulderZeroOffset = sumAngle / sampleCount;
  }

  Serial.print(F("Kalibrasyon tamamlandi. Offset: "));
  Serial.println(shoulderZeroOffset, 2);
}

void loop() {
  float shoulderAngle = readRawShoulderAngle() - shoulderZeroOffset;

  int rawX = analogRead(PIN_JOY_X);
  int rawY = analogRead(PIN_JOY_Y);

  int angleY = 0;
  if (rawY > (JOY_CENTER + DEADZONE)) {
    angleY = map(rawY, JOY_CENTER + DEADZONE, JOY_MAX, 0, 180);
  }
  angleY = constrain(angleY, 0, 180);

  int angleX = 90;
  if (rawX > (JOY_CENTER + DEADZONE)) {
    angleX = map(rawX, JOY_CENTER + DEADZONE, JOY_MAX, 90, 180);
  } else if (rawX < (JOY_CENTER - DEADZONE)) {
    angleX = map(rawX, JOY_CENTER - DEADZONE, JOY_MIN, 90, 0);
  }
  angleX = constrain(angleX, 0, 180);

  servoY.write(angleY);
  servoX.write(angleX);

  drawStatusScreen(shoulderAngle, angleY, angleX);

  Serial.print(F("Omuz Acisi: "));
  Serial.print(shoulderAngle, 1);
  Serial.print(F(" deg | ServoY: "));
  Serial.print(angleY);
  Serial.print(F(" deg | ServoX: "));
  Serial.print(angleX);
  Serial.println(F(" deg"));

  delay(50);
}