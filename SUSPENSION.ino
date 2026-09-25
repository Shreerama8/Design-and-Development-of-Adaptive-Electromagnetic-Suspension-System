
#include <Wire.h>
#include <LiquidCrystal.h>
#include <MPU6050.h>
#include "HX711.h"

#define LOADCELL_DOUT_PIN  3
#define LOADCELL_SCK_PIN  2


int totalColumns = 16;
int totalRows = 2;
float calibration_factor = -429.542;
float prevMagnitude = 0;
float vibration = 0;
const float alpha = 0.8;
int PWM = 9;
const int rs = 4, en = 7, d4 = 10, d5 = 5, d6 = 6, d7 = 8;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

HX711 scale;
MPU6050 mpu;



String staticMessage = "Welcome to";
String scrollingMessage = "Design And Development of Adaptive Electromagnetic Suspension System";
void setup() {
  Wire.begin();
  Serial.begin(9600);
  lcd.begin(16, 2);
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(-429.542);
  scale.tare(); //Reset the scale to 0

  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(A1, OUTPUT);
  pinMode(A0, OUTPUT);



  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1);
  }
  Serial.println("MPU6050 connected!");
 dis();

}

void loop() {

  loadcell();

  vibe();

}

void loadcell() {
  float value = scale.get_units();

  if (value < 0) {
    scale.tare();
  }

  if (value > 0 && value < 100) {

    digitalWrite(11, HIGH);
    digitalWrite(12, LOW);
    digitalWrite(13, LOW);
    digitalWrite(A1, LOW);
    digitalWrite(A0, LOW);
    lcd.clear();
    lcd.setCursor(4, 0);
    lcd.print("No Load");
    lcd.setCursor(3, 1);
    lcd.print("Condition");
   
  }

  else if (value > 100 && value < 850) {

    digitalWrite(12, HIGH);
    digitalWrite(11, LOW);
    digitalWrite(A0, LOW);
    digitalWrite(13, LOW);
    digitalWrite(A1, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Load Condition ");
    lcd.setCursor(6, 1);
    lcd.print("LOW");

  }
  else if (value > 850 && value < 1500) {

    digitalWrite(13, HIGH);
    digitalWrite(11, LOW);
    digitalWrite(A1, LOW);
    digitalWrite(A0, LOW);
    lcd.clear();
    lcd.setCursor(0, 0 );
    lcd.print("Load Condition");
    lcd.setCursor(5, 1);
    lcd.print("MEDIUM");

  }

  else if (value > 1500 && value < 2150) {
    digitalWrite(A1, HIGH);
    digitalWrite(11, LOW);
    digitalWrite(A0, LOW);
    lcd.clear();
    lcd.setCursor(0, 0 );
    lcd.print("Load Condition");
    lcd.setCursor(6, 1);
    lcd.print("HIGH");
  }

  else if (value > 2150 && value < 5000) {
    digitalWrite(A0, HIGH);
    digitalWrite(11, LOW);
    lcd.clear();
    lcd.setCursor(0, 0 );
    lcd.print("No More load Pls");
  }



  //scale.set_scale(calibration_factor); //Adjust to this calibration factor
//  Serial.print("Weight: ");
 // Serial.print(value, 1);
  //Serial.println(" grams");
 delay(1000);
 digitalWrite(11, LOW);
}

void vibe() {

  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Convert raw values to G-force
  float axG = ax / 16384.0;
  float ayG = ay / 16384.0;
  float azG = az / 16384.0;


  float magnitude = sqrt(axG * axG + ayG * ayG + azG * azG);


  vibration = alpha * vibration + (1 - alpha) * abs(magnitude - prevMagnitude);
  prevMagnitude = magnitude;

  String intensityLevel;
  if (vibration < 0.06) {
  //  Serial.println("Vibration Level: LOW");
    intensityLevel = "Normal Road ";
    lcd.setCursor(0, 0 );
    lcd.print("Now Car is going");
    lcd.setCursor(0, 1 );
    lcd.print("on Normal road");

    analogWrite(PWM,250);
  } else if (vibration < 0.25) {
   // Serial.println("Vibration Level: MEDIUM");
    intensityLevel = "Bumpy road";

  
    analogWrite(PWM,120);
    lcd.setCursor(0, 0 );
    lcd.print("Now Car is going");
    lcd.setCursor(0, 1 );
    lcd.print("on Bumpy road");


  } else {
   // Serial.println("Vibration Level: HIGH");
    intensityLevel = "Rigged road";
    
    analogWrite(PWM,10);
    lcd.setCursor(0, 0 );
    lcd.print("Now Car is going");
    lcd.setCursor(0, 1 );
    lcd.print("on Rigged road");
  }

  Serial.println(vibration);

  //  lcd.setCursor(0, 0);
  // lcd.print(intensityLevel);
delay(1000);

}
void dis() {

  lcd.setCursor(3, 0);
  lcd.print(staticMessage);
  scrollMessage(1, scrollingMessage, 450, totalColumns);
  delay(1000);

}

void scrollMessage(int row, String message, int delayTime, int totalColumns) {
  for (int i = 0; i < totalColumns; i++) {
    message = " " + message;
  }
  message = message + " ";
  for (int position = 0; position < message.length(); position++) {
    lcd.setCursor(0, row);
    lcd.print(message.substring(position, position + totalColumns));
    delay(delayTime);
  }
}
