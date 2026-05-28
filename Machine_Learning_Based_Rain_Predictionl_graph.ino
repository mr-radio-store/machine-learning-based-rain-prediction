/*
Machine Learning-Based Rain Prediction simulation 

***
Mathematical Model (Logistic Regression)
We use the following equation:
y^=σ(z)=11+e−z
y^​=σ(z)=1+e−z1​

Where:
    y^y^​ is the predicted probability of rain (a value between 0 and 1).
    σ(z)σ(z) is the sigmoid function.
    z=w1x1+w2x2+w3x3+bz=w1​x1​+w2​x2​+w3​x3​+b is the linear combination of features and weights.
        x1,x2,x3x1​,x2​,x3​ are input features (e.g., normalized humidity, pressure, temperature).
        w1,w2,w3w1​,w2​,w3​ are learned weights.
        bb is a bias term.

OLED wire connecction
 Wiring: I2C OLED
OLED Pin	Arduino Uno / Mega
VCC	5V
GND	GND
SDA	A4 (Uno) / 20 (Mega)
SCL	A5 (Uno) / 21 (Mega)
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// History graph
const int maxTimeSteps = SCREEN_WIDTH;
uint8_t rainProbHistory[maxTimeSteps];
int timeStep = 0;

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(0)); // Seed random number generator

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 init failed");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("ML Rain Predictor");
  display.display();
  delay(2000);

  // Initialize history
  for (int i = 0; i < maxTimeSteps; i++) {
    rainProbHistory[i] = 0;
  }
}

void loop() {
  // Simulate ML prediction (random 0–100% chance of rain)
  uint8_t rainProbability = random(0, 101); // 0 to 100
  String predictionLabel = rainProbability >= 50 ? "Rain" : "No Rain";

  Serial.print("Rain Prob: ");
  Serial.print(rainProbability);
  Serial.print("% - ");
  Serial.println(predictionLabel);

  // Update history with scrolling
  if (timeStep < maxTimeSteps) {
    rainProbHistory[timeStep] = rainProbability;
    timeStep++;
  } else {
    for (int i = 1; i < maxTimeSteps; i++) {
      rainProbHistory[i - 1] = rainProbHistory[i];
    }
    rainProbHistory[maxTimeSteps - 1] = rainProbability;
  }

  // Draw display
  drawRainPrediction(rainProbability, predictionLabel);
  delay(500); // Update every 0.5 sec
}

void drawRainPrediction(uint8_t prob, String label) {
  display.clearDisplay();

  // Show prediction text
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Rain Prob: ");
  display.print(prob);
  display.println("%");

  display.setCursor(0, 10);
  display.print("Prediction: ");
  display.println(label);

  // Draw graph (rain probability)
  int graphHeight = SCREEN_HEIGHT - 24;
  int baseY = SCREEN_HEIGHT - 1;

  for (int i = 1; i < timeStep; i++) {
    int x1 = i - 1;
    int x2 = i;

    int y1 = baseY - map(rainProbHistory[i - 1], 0, 100, 0, graphHeight);
    int y2 = baseY - map(rainProbHistory[i], 0, 100, 0, graphHeight);

    display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  }

  display.display();
}
