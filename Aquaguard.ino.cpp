
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Address
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Water Flow Sensor Pin
const int sensorPin = 2;

volatile unsigned long pulseCount = 0;

float flowRate = 0.0;
float totalLitres = 0.0;

unsigned long previousTime = 0;

// YF-S201 calibration factor
float calibrationFactor = 7.5;

// Sensor pulse counting function
void pulseCounter()
{
  pulseCount++;
}

void setup()
{
  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Display project title
  lcd.setCursor(0, 0);
  lcd.print("AQUAGUARD");

  lcd.setCursor(0, 1);
  lcd.print("Water Monitor");

  delay(2000);
  lcd.clear();

  // Initialize flow sensor
  pinMode(sensorPin, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(sensorPin),
    pulseCounter,
    FALLING
  );

  previousTime = millis();
}

void loop()
{
  if (millis() - previousTime >= 1000)
  {
    // Read sensor pulses safely
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    // Calculate flow rate
    flowRate = (pulses / calibrationFactor);

    // Calculate total water consumption
    totalLitres += flowRate / 60.0;

    previousTime = millis();

    // Display flow rate
    lcd.setCursor(0, 0);
    lcd.print("Flow:");
    lcd.print(flowRate, 2);
    lcd.print(" L/min ");

    // Display total water usage
    lcd.setCursor(0, 1);
    lcd.print("Total:");
    lcd.print(totalLitres, 2);
    lcd.print(" L     ");
  }
}

