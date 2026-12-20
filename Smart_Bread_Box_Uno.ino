
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// DHT11 SENSOR
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// OLED DISPLAY
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// FAN CONTROL
#define FAN_PIN 3

// HUMIDITY THRESHOLDS
#define HUM_ON 65.0
#define HUM_OFF 60.0

bool fanState = false;

void setup() {

  Serial.begin(9600);

  // Start DHT11 sensor
  dht.begin();

  // Set fan control pin
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);

  // Start OLED display
  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS)) {

    Serial.println("OLED display not found!");

    while (true) {
      digitalWrite(FAN_PIN, LOW);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 20);
  display.println("SMART BREAD BOX");
  display.setCursor(30, 40);
  display.println("Starting...");
  display.display();

  delay(2000);
}

void loop() {

  // Read sensor values
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Check sensor readings
  if (isnan(humidity) || isnan(temperature)) {

    fanState = false;
    digitalWrite(FAN_PIN, LOW);

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 15);
    display.println("SENSOR ERROR!");
    display.println("Check DHT11");
    display.display();

    Serial.println("DHT11 reading error!");

    delay(2000);
    return;
  }

  // Automatic humidity control
  if (humidity > HUM_ON) {
    fanState = true;
  }
  else if (humidity < HUM_OFF) {
    fanState = false;
  }

  // Control the fan
  digitalWrite(FAN_PIN, fanState ? HIGH : LOW);

  // Display information on OLED
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART BREAD BOX");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setCursor(0, 20);
  display.print("Temperature: ");
  display.print(temperature, 1);
  display.println(" C");

  display.setCursor(0, 35);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println(" %");

  display.setCursor(0, 52);
  display.print("Fan: ");

  if (fanState) {
    display.println("ON");
  }
  else {
    display.println("OFF");
  }

  display.display();

  // Send data to Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Fan: ");
  Serial.println(fanState ? "ON" : "OFF");

  delay(2000);
}

