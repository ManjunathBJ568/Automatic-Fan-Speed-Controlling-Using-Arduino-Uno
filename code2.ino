
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 7         // DHT11 sensor data pin
#define DHTTYPE DHT11    // DHT sensor type

#define MOTOR_PIN_ENA 8  // Enable pin for motor driver (PWM pin)
#define MOTOR_PIN_IN1 9  // Input pin 1 for motor driver
#define MOTOR_PIN_IN2 10 // Input pin 2 for motor driver

#define TEMPERATURE_LOW 25 // Lower temperature threshold
#define TEMPERATURE_HIGH 30 // Higher temperature threshold

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Adjust the I2C address if necessary

void setup() {
  Serial.begin(9600);
  dht.begin();

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Temperature:");

  pinMode(MOTOR_PIN_ENA, OUTPUT);
  pinMode(MOTOR_PIN_IN1, OUTPUT);
  pinMode(MOTOR_PIN_IN2, OUTPUT);
}

void loop() {
  delay(2000); // Delay between readings

  float temperature = dht.readTemperature(); // Read temperature in Celsius
  if (isnan(temperature)) {
    Serial.println("Failed to read temperature from DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  lcd.setCursor(0, 1); // Clear the second line
  lcd.print("                "); 

  // Control motor based on temperature
  if (temperature > TEMPERATURE_HIGH) {
    // Rotate motor clockwise at full speed
    analogWrite(MOTOR_PIN_ENA, 255); // Maximum speed
    digitalWrite(MOTOR_PIN_IN1, HIGH);
    digitalWrite(MOTOR_PIN_IN2, LOW);
    lcd.setCursor(0, 1);
    lcd.print("CW Speed: High");
  } else if (temperature > TEMPERATURE_LOW) {
    // Rotate motor counterclockwise at medium speed
    analogWrite(MOTOR_PIN_ENA, 150); // Medium speed
    digitalWrite(MOTOR_PIN_IN1, LOW);
    digitalWrite(MOTOR_PIN_IN2, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("CCW Speed: Med");
  } else {
    // Stop motor
    analogWrite(MOTOR_PIN_ENA, 0); // No speed
    digitalWrite(MOTOR_PIN_IN1, LOW);
    digitalWrite(MOTOR_PIN_IN2, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Motor: Stopped");
  }

  lcd.setCursor(12, 0); // Update temperature on the first line
  lcd.print(temperature);
}
