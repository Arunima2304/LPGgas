#include <HX711.h>
#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ----------- Pins -----------
#define MQ2_PIN 34
#define BUZZER 27
#define SERVO_PIN 26

#define LOADCELL_DOUT_PIN 4
#define LOADCELL_SCK_PIN 5

// ----------- Objects -----------
HX711 scale;
Servo valveServo;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ----------- Variables -----------
float gasWeight = 0;
float threshold = 300;   // adjust based on calibration
int gasDetected = 0;

void setup() {
  Serial.begin(115200);

  pinMode(MQ2_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);

  valveServo.attach(SERVO_PIN);
  valveServo.write(0); // valve open initially

  // Load cell setup
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale();   // calibration needed
  scale.tare();

  // OLED setup
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while(true);
  }
  display.clearDisplay();
}

void loop() {

  // -------- Gas Leak Detection --------
  int mq2Value = analogRead(MQ2_PIN);
  if (mq2Value > threshold) {
    gasDetected = 1;
    digitalWrite(BUZZER, HIGH);
    valveServo.write(90);  // close valve
  } else {
    gasDetected = 0;
    digitalWrite(BUZZER, LOW);
    valveServo.write(0);   // open valve
  }

  // -------- Load Cell Reading --------
  gasWeight = scale.get_units(5);

  // -------- OLED Display --------
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 10);
  display.print("Gas Leak: ");
  display.println(gasDetected ? "YES" : "NO");

  display.setCursor(0, 30);
  display.print("Weight: ");
  display.print(gasWeight);
  display.println(" g");

  display.display();

  // -------- Serial Output --------
  Serial.print("MQ2: ");
  Serial.print(mq2Value);
  Serial.print(" | Weight: ");
  Serial.println(gasWeight);

  delay(1000);
}