#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

const char* apiURL = "https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd&include_24hr_change=true";
const char* API_KEY = "YOUR_API_KEY";

const char* goldAPI = "https://api.gold-api.com/price/XAU";

int red = 12;
int green = 13;
int blue = 14;
int buzzer = 16;
int sck = 17;
int sda = 18;

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";


int width = 128;
int height = 64;

float priceHistory[20];
int priceCount = 0;

float priceHistoryG[20];
int priceCountG = 0;

float bitcoinPrice;
float goldPrice;

Adafruit_SSD1306 display(width, height, &Wire, -1);

int button = 19;
int button2 = 15;
int button3 = 21;

bool statsScreen = false;
bool gold = false;
bool statsScreenG = false;

bool lastButtonState = HIGH;
bool buttonState = HIGH;

bool lastButton2State = HIGH;

bool lastButton3State = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

float previousPrice = 0;
float priceChange = 0;
float change24h = 0;

unsigned long previousMillis = 0;
const unsigned long interval = 60000;

float previousPriceG = 0;
float priceChangeG = 0;

void setup() {
  // put your setup code here, to run once:

  Serial.begin(9600);
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  // Initialize OLED
  Wire.begin(sda, sck);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true)
      ;
  }

  // First screen: WiFi Connected
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(34, 28);
  display.println("WiFi Connected!");
  display.display();

  delay(2000);

  // Second screen: Bitcoin Tracker
  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(2, 2);
  display.println("Bitcoin &");
  display.setCursor(9, 22);
  display.println("Gold");
  display.setCursor(16, 43);
  display.println("Tracker");
  display.display();

  delay(2000);

  // Clear screen for actual tracking
  display.clearDisplay();
  display.display();
  digitalWrite(blue, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:

  int reading = digitalRead(button);
  if (reading == LOW && lastButtonState == HIGH) {
    statsScreen = !statsScreen;
    if (!gold) {
      if (statsScreen) {
        drawStats();
      } else {
        drawGraph();
      }
    }
  }
  lastButtonState = reading;

  int button2State = digitalRead(button2);
  if (button2State == LOW && lastButton2State == HIGH) {
    gold = !gold;
    Serial.println(gold ? "Gold Mode" : "BTC Mode");
  }
  lastButton2State = button2State;

  int button3State = digitalRead(button3);
  if (button3State == LOW && lastButton3State == HIGH) {
    statsScreenG = !statsScreenG;
    if (gold) {
      if (statsScreenG) {
        drawStatsG();
      } else {
        drawGraphG();
      }
    }
  }
  lastButton3State = button3State;

  if (millis() - previousMillis >= interval) {
    previousMillis = millis();
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClientSecure client;
      client.setInsecure();

      HTTPClient http;

      http.begin(client, apiURL);

      http.addHeader("x-cg-demo-key", API_KEY);

      int httpCode = http.GET();

      if (httpCode == 200) {
        String response = http.getString();
        Serial.println(response);

        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, response);

        if (!error) {
          previousPrice = bitcoinPrice;

          bitcoinPrice = doc["bitcoin"]["usd"];
          change24h = doc["bitcoin"]["usd_24h_change"];

          if (priceCount < 20) {
            priceHistory[priceCount] = bitcoinPrice;
            priceCount++;
          } else {
            for (int i = 0; i < 19; i++) {
              priceHistory[i] = priceHistory[i + 1];
            }
            priceHistory[19] = bitcoinPrice;
          }
          priceChange = bitcoinPrice - previousPrice;
          if (!gold) {
            if (statsScreen) {
              drawStats();
            } else {
              drawGraph();
            }


            Serial.print("Bitcoin Price: $");
            Serial.println(bitcoinPrice);

            Serial.print("24 hour change: ");
            Serial.print(change24h);
            Serial.println("%");


            if (priceCount >= 2) {
              float currentPrice = priceHistory[priceCount - 1];
              float previousPrice = priceHistory[priceCount - 2];

              if (currentPrice > previousPrice + 50) {
                // Price jumped by more than $50 -> Green LED + Buzzer
                digitalWrite(green, HIGH);
                digitalWrite(red, LOW);
                digitalWrite(blue, LOW);

                for (int i = 0; i < 5; i++) {
                  tone(buzzer, 2000);
                  delay(1000);
                  noTone(buzzer);
                  delay(500);
                }

              } else if (currentPrice < previousPrice - 50) {
                // Price dropped by more than $50 -> Red LED + Buzzer
                digitalWrite(red, HIGH);
                digitalWrite(green, LOW);
                digitalWrite(blue, LOW);

                for (int i = 0; i < 5; i++) {
                  tone(buzzer, 2000);
                  delay(1000);
                  noTone(buzzer);
                  delay(500);
                }

              } else {
                // Normal fluctuation -> Blue LED, no buzzer
                digitalWrite(red, HIGH);
                digitalWrite(green, HIGH);
                digitalWrite(blue, LOW);
                noTone(buzzer);
              }
            }
          }
        } else {
          Serial.println("JSON parsing failed!");
        }
      } else {
        Serial.print("Error!");
        Serial.println(httpCode);
      }
      http.end();
    } else {
      Serial.println("WiFi disconnected!");
    }

    //gold code
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClientSecure client_g;
      client_g.setInsecure();
      HTTPClient http_g;
      http_g.begin(client_g, goldAPI);

      int httpCode_g = http_g.GET();

      if (httpCode_g == 200) {
        String response_g = http_g.getString();
        Serial.println(response_g);

        JsonDocument doc_g;
        DeserializationError error_g = deserializeJson(doc_g, response_g);

        if (!error_g) {
          previousPriceG = goldPrice;
          goldPrice = doc_g["price"];
          priceChangeG = goldPrice - previousPriceG;
          if (priceCountG < 20) {
            priceHistoryG[priceCountG] = goldPrice;
            priceCountG++;
          } else {
            for (int i = 0; i < 19; i++) {
              priceHistoryG[i] = priceHistoryG[i + 1];
            }
            priceHistoryG[19] = goldPrice;
          }
          if (gold) {
            Serial.print("Gold Price: $");
            Serial.println(goldPrice);

            if (statsScreenG) {
              drawStatsG();
            } else {
              drawGraphG();
            }

            if (priceCountG >= 2) {
              float currentPriceG = priceHistoryG[priceCountG - 1];
              float previousPriceG = priceHistoryG[priceCountG - 2];

              if (currentPriceG > previousPriceG + 2.5) {
                digitalWrite(green, HIGH);
                digitalWrite(red, LOW);
                digitalWrite(blue, LOW);

                for (int i = 0; i < 5; i++) {
                  tone(buzzer, 2000);
                  delay(1000);
                  noTone(buzzer);
                  delay(500);
                }
              } else if (currentPriceG < previousPriceG - 2.5) {
                digitalWrite(red, HIGH);
                digitalWrite(green, LOW);
                digitalWrite(blue, LOW);

                for (int i = 0; i < 5; i++) {
                  tone(buzzer, 2000);
                  delay(1000);
                  noTone(buzzer);
                  delay(500);
                }
              } else {
                digitalWrite(red, HIGH);
                digitalWrite(green, HIGH);
                digitalWrite(blue, LOW);
              }
            }
          }
        } else {
          Serial.println("Gold JSON parsing failed");
        }
      }
      http_g.end();
    }
  }
}

void drawGraph() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.setTextColor(SSD1306_WHITE);

  display.drawRect(0, 0, 128, 64, SSD1306_WHITE);

  if (priceCount >= 2) {
    float minPrice = priceHistory[0];
    float maxPrice = priceHistory[0];
    Serial.println("---- PRICE HISTORY ----");

    for (int i = 0; i < priceCount; i++) {
      Serial.println(priceHistory[i], 4);
    }
    for (int i = 0; i < priceCount; i++) {
      if (priceHistory[i] < minPrice) {
        minPrice = priceHistory[i];
      }
      if (priceHistory[i] > maxPrice) {
        maxPrice = priceHistory[i];
      }
    }
    if (maxPrice == minPrice) {
      minPrice -= 1;
      maxPrice += 1;
    }
    Serial.print("Minimum: ");
    Serial.println(minPrice, 4);

    Serial.print("Maximum: ");
    Serial.println(maxPrice, 4);
    for (int i = 0; i < priceCount - 1; i++) {
      int x1 = 2 + (i * 124 / (priceCount - 1));
      int x2 = 2 + ((i + 1) * 124 / (priceCount - 1));

      int y1 = 60 - ((priceHistory[i] - minPrice) * 46 / (maxPrice - minPrice));
      int y2 = 60 - ((priceHistory[i + 1] - minPrice) * 46 / (maxPrice - minPrice));
      display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
    }
  }
  display.display();
}

void drawStats() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(20, 0);
  display.println("BTC STATISTICS");

  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 14);
  display.print("Current: $");
  display.println(bitcoinPrice, 2);

  display.setCursor(0, 26);
  display.print("Previous: $");
  display.println(previousPrice, 2);

  display.setCursor(0, 38);
  display.print("24h: ");
  display.print(change24h, 2);
  display.println("%");

  display.setCursor(0, 50);
  display.print("Last change: $");

  if (priceCount >= 2) {
    display.print(priceChange >= 0 ? "+" : "");
    display.println(priceChange, 2);
  } else {
    display.println("N/A");
  }

  display.display();
}

void drawGraphG() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.setTextColor(SSD1306_WHITE);

  display.drawRect(0, 0, 128, 64, SSD1306_WHITE);

  if (priceCountG >= 2) {
    float minPriceG = priceHistoryG[0];
    float maxPriceG = priceHistoryG[0];
    Serial.println("---- PRICE HISTORY ----");

    for (int i = 0; i < priceCountG; i++) {
      Serial.println(priceHistoryG[i], 4);
    }
    for (int i = 0; i < priceCountG; i++) {
      if (priceHistoryG[i] < minPriceG) {
        minPriceG = priceHistoryG[i];
      }
      if (priceHistoryG[i] > maxPriceG) {
        maxPriceG = priceHistoryG[i];
      }
    }
    if (maxPriceG == minPriceG) {
      minPriceG -= 1;
      maxPriceG += 1;
    }
    Serial.print("Minimum: ");
    Serial.println(minPriceG, 4);

    Serial.print("MaximumG: ");
    Serial.println(maxPriceG, 4);
    for (int i = 0; i < priceCountG - 1; i++) {
      int x1 = 2 + (i * 124 / (priceCountG - 1));
      int x2 = 2 + ((i + 1) * 124 / (priceCountG - 1));

      int y1 = 60 - ((priceHistoryG[i] - minPriceG) * 46 / (maxPriceG - minPriceG));
      int y2 = 60 - ((priceHistoryG[i + 1] - minPriceG) * 46 / (maxPriceG - minPriceG));
      display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
    }
  }
  display.display();
}

void drawStatsG() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(18, 0);
  display.println("GOLD STATISTICS");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 14);
  display.print("Current: $");
  display.println(goldPrice, 2);

  display.setCursor(0, 32);
  display.print("Previous: $");
  display.println(previousPriceG, 2);

  display.setCursor(0, 50);
  display.print("Last Change: $");
  if (priceCountG >= 2) {
    display.print(priceChangeG >= 0 ? "+" : "");
    display.println(priceChangeG);
  } else {
    display.println("N/A");
  }
  display.display();
}
