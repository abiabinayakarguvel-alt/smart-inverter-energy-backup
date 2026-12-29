
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <LiquidCrystal_I2C.h>

// I2C configuration
#define SDA_PIN 21
#define SCL_PIN 22

// Initialize components
Adafruit_INA219 ina219;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Battery configuration
// Change these values according to your battery
const float BATTERY_CAPACITY_AH = 7.0;
const float USABLE_CAPACITY = 0.70;

// Sensor readings
float voltage = 0;
float current = 0;
float power = 0;
float backupHours = 0;

unsigned long previousMillis = 0;
int displayPage = 0;

void setup() {

  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART INVERTER");

  lcd.setCursor(0, 1);
  lcd.print("Energy Backup");

  delay(2000);
  lcd.clear();

  // Initialize INA219
  if (!ina219.begin()) {

    lcd.setCursor(0, 0);
    lcd.print("INA219 ERROR!");

    Serial.println("INA219 not detected!");

    while (1) {
      delay(100);
    }
  }

  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  delay(1500);
  lcd.clear();
}

void loop() {

  // Read voltage and current
  float busVoltage = ina219.getBusVoltage_V();
  float shuntVoltage = ina219.getShuntVoltage_mV() / 1000.0;

  // Estimate battery-side voltage
  voltage = busVoltage + shuntVoltage;

  // Absolute current in Amperes
  current = abs(ina219.getCurrent_mA()) / 1000.0;

  // Calculate power in Watts
  power = voltage * current;

  // Calculate estimated backup time
  if (current > 0.01) {

    backupHours =
      (BATTERY_CAPACITY_AH * USABLE_CAPACITY) / current;

  }
  else {
    backupHours = 0;
  }

  // Update display every 2 seconds
  if (millis() - previousMillis >= 2000) {

    previousMillis = millis();

    lcd.clear();

    if (displayPage == 0) {

      lcd.setCursor(0, 0);
      lcd.print("Voltage:");
      lcd.print(voltage, 2);
      lcd.print("V");

      lcd.setCursor(0, 1);
      lcd.print("Current:");
      lcd.print(current, 2);
      lcd.print("A");

    }

    else if (displayPage == 1) {

      lcd.setCursor(0, 0);
      lcd.print("Power:");
      lcd.print(power, 2);
      lcd.print("W");

      lcd.setCursor(0, 1);

      if (current > 0.01) {

        int hours = (int)backupHours;
        int minutes = (backupHours - hours) * 60;

        lcd.print("Backup:");
        lcd.print(hours);
        lcd.print("h ");
        lcd.print(minutes);
        lcd.print("m");

      }
      else {

        lcd.print("Load not found");

      }
    }

    // Switch display pages
    displayPage = 1 - displayPage;

    // Serial Monitor
    Serial.println("-------------------");

    Serial.print("Voltage: ");
    Serial.print(voltage);
    Serial.println(" V");

    Serial.print("Current: ");
    Serial.print(current);
    Serial.println(" A");

    Serial.print("Power: ");
    Serial.print(power);
    Serial.println(" W");

    Serial.print("Estimated Backup: ");
    Serial.print(backupHours);
    Serial.println(" Hours");
  }
}

