#include <DHT.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 2
#define DHTTYPE DHT22

#define LED 7
#define BUZZER 8

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

float threshold = 30.0;

void setup() {
  Serial.begin(9600);

  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  float temp = dht.readTemperature();

  if (isnan(temp)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error    ");
    delay(2000);
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print(" C   ");

  if (temp > threshold) {
    lcd.setCursor(0, 1);
    lcd.print("HIGH TEMP ALERT!");

    digitalWrite(LED, HIGH);
    tone(BUZZER, 1000);

    Serial.println("WARNING: High Temperature!");
  }
  else {
    lcd.setCursor(0, 1);
    lcd.print("Temperature OK  ");

    digitalWrite(LED, LOW);
    noTone(BUZZER);

    Serial.println("Temperature Normal");
  }

  delay(2000);
}
