#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Servo.h>

const int IR1 = 3;   // Entry sensor
const int IR2 = 4;   // Exit sensor
int count = 0;
int Tspace = 10;
int Ospace;
int remains;

int initialState = HIGH;
int previousState = HIGH;

Servo entryServo;
Servo exitServo;
LiquidCrystal_I2C lcd(0x20,16,2);

void setup() {
  entryServo.attach(5);
  exitServo.attach(6);
  lcd.init();
  lcd.backlight();
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  lcd.setCursor(0,0);
  lcd.print("PARKING SYSTEM");
  lcd.setCursor(0,1);
  lcd.print("Spaces: ");
  lcd.print(Tspace);
}

void loop() {
  bool sensorValue = digitalRead(IR1);
  bool sensorReadings = digitalRead(IR2);

  // Entry detection
  if(sensorValue == LOW && initialState == HIGH) { 
    entryServo.write(90);
    delay(500);
    entryServo.write(0);

    count++;
    initialState = LOW;   // update state
    screenDisplay();
  }
  if(sensorValue == HIGH) {
    initialState = HIGH;  // reset when sensor is free
  }

  // Exit detection
  if(sensorReadings == LOW && previousState == HIGH) {
    exitServo.write(90);
    delay(500);
    exitServo.write(0);

    count--;
    previousState = LOW;  // update state
    screenDisplay();
  }
  if(sensorReadings == HIGH) {
    previousState = HIGH; // reset when sensor is free
  }
}

void screenDisplay() {
  Ospace = count;
  remains = Tspace - Ospace;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Remaining Space:");
  lcd.setCursor(0,1);
  lcd.print(remains);
}
