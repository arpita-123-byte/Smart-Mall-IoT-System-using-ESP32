#include <WiFi.h>
#include <ThingSpeak.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include "DHTesp.h"

// WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ThingSpeak
unsigned long channelID = 3361328;
const char* writeAPIKey = "240ZBA6JZOU8AY34";

WiFiClient client;

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo
Servo myservo1;

// Pins
#define DHTPIN 4
#define IR_ENTRY 18
#define IR_EXIT 19
#define SERVO_PIN 23
#define GREEN_LED 25
#define RED_LED 26

// DHT
DHTesp dht;

int flag;
int Total = 5;
int Space;

const int cold = 80; // threshold in °F

bool entryPressed = false;
bool exitPressed = false;

void setup() {
  Serial.begin(115200);

  pinMode(IR_ENTRY, INPUT_PULLUP);
  pinMode(IR_EXIT, INPUT_PULLUP);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  myservo1.attach(SERVO_PIN);
  myservo1.write(100);

  lcd.init();
  lcd.backlight();

  // Welcome screen
  lcd.setCursor(0, 0);
  lcd.print("Smart Mall");
  lcd.setCursor(0, 1);
  lcd.print("Initializing");
  delay(1500);
  lcd.clear();

  // DHT setup
  dht.setup(DHTPIN, DHTesp::DHT22);

  delay(2000); // 🔥 IMPORTANT: let sensor stabilize

  Space = Total;

  // WiFi with timeout
  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 20) {
    delay(500);
    Serial.print(".");
    retries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(" Connected!");
  } else {
    Serial.println(" WiFi Failed (Offline Mode)");
  }

  ThingSpeak.begin(client);
}

void loop() {

  // 🌡️ Read DHT22
  TempAndHumidity data = dht.getTempAndHumidity();

  // ❗ FIX: handle NaN
  if (isnan(data.temperature)) {
    Serial.println("DHT Error! Retrying...");
    delay(2000);
    return;
  }

  float tempC = data.temperature;
  float tempF = (tempC * 1.8) + 32;

  int temperature = (int)tempC;

  Serial.print("Temp: ");
  Serial.println(tempC);

  // LED logic
  if (tempF < cold) {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    flag = 1;
  } else {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    flag = 0;
  }

  // ENTRY
  if (digitalRead(IR_ENTRY) == LOW && !entryPressed) {
    entryPressed = true;

    if (flag == 1 && Space > 0) {
      Serial.println("Entry detected");
      myservo1.write(0);
      delay(800);
      Space--;
      myservo1.write(100);
    }

    delay(200);
  }

  if (digitalRead(IR_ENTRY) == HIGH) entryPressed = false;

  // EXIT
  if (digitalRead(IR_EXIT) == LOW && !exitPressed) {
    exitPressed = true;

    if (Space < Total) {
      Serial.println("Exit detected");
      Space++;
    }

    delay(200);
  }

  if (digitalRead(IR_EXIT) == HIGH) exitPressed = false;

  // ✅ CLEAN LCD DISPLAY
  lcd.setCursor(0, 0);
  lcd.print("Temp:      ");
  lcd.setCursor(6, 0);
  lcd.print(tempC, 1);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Space:     ");
  lcd.setCursor(7, 1);
  lcd.print(Space);
  lcd.print("/");
  lcd.print(Total);

  // 📡 ThingSpeak (only if WiFi connected)
  if (WiFi.status() == WL_CONNECTED) {
    ThingSpeak.setField(1, temperature);
    ThingSpeak.setField(2, Space);

    int x = ThingSpeak.writeFields(channelID, writeAPIKey);

    if (x == 200) {
      Serial.println("Data sent");
    } else {
      Serial.println("ThingSpeak Error");
    }
  }

  delay(15000); // ThingSpeak limit
}