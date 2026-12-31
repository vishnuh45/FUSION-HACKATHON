#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define Sensor A0
#define LED 7
#define Buzzer 8

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(LED, OUTPUT);
  pinMode(Buzzer, OUTPUT);

  digitalWrite(LED, LOW);
  digitalWrite(Buzzer, LOW);

  lcd.setCursor(0, 0);
  lcd.print("EV FIRE SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  int value = analogRead(Sensor);

  Serial.print("Gas Value: ");
  Serial.println(value);

  lcd.setCursor(0, 0);
  lcd.print("Gas Value: ");
  lcd.print(value);
  lcd.print("    ");

  if (value >= 450) {
    digitalWrite(LED, HIGH);
    tone(Buzzer, 2000);

    lcd.setCursor(0, 1);
    lcd.print("GAS DETECTED!   ");
  }
  else {
    digitalWrite(LED, LOW);
    noTone(Buzzer);

    lcd.setCursor(0, 1);
    lcd.print("Normal Condition");
  }

  delay(500);
}
