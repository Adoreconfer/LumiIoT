#include <Adafruit_NeoPixel.h>

#define LED_PIN       5
#define NUM_LEDS      192
#define BUTTON_PIN    13 

// Piny enkodera
#define ENCODER_CLK   12 
#define ENCODER_DT    14 
 
// Używamy NEO_RGB dla taśmy WS2811
Adafruit_NeoPixel ledStrip = Adafruit_NeoPixel(NUM_LEDS, LED_PIN, NEO_RGB + NEO_KHZ800);

const int sensorPin = 4; 

bool ledState = false;         
bool lastButtonState = LOW;   
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; 

// Zmienne enkodera
int lastCLKState;
int currentBrightness = 255; // Początkowa jasność na max (od 5 do 255)

bool stateChanged = true; 

void setup() {
  Serial.begin(115200);
  delay(1000); // Krótkie opóźnienie na start stabilizujące piny
  pinMode(sensorPin, INPUT);
  pinMode(BUTTON_PIN, INPUT); 

  // Konfiguracja enkodera
  pinMode(ENCODER_CLK, INPUT_PULLDOWN);
  pinMode(ENCODER_DT, INPUT_PULLDOWN);
  lastCLKState = digitalRead(ENCODER_CLK);

  ledStrip.begin();            
  ledStrip.setBrightness(255); // Jasność ogólna zostaje na 255, będziemy sterować składowymi RGB
  ledStrip.show();             
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);
  Serial.println("Hej");

  if (reading == HIGH && lastButtonState == LOW) {
    if (millis() - lastDebounceTime > debounceDelay) {
      ledState = !ledState; 
      stateChanged = true;  
      lastDebounceTime = millis();
    }
  }
  lastButtonState = reading;

  int currentCLKState = digitalRead(ENCODER_CLK);
  if (currentCLKState != lastCLKState && currentCLKState == HIGH) {
    if (digitalRead(ENCODER_DT) != currentCLKState) {
      currentBrightness += 15; // Zwiększanie jasności
      if (currentBrightness > 255) currentBrightness = 255; // Blokada na max 255
    } else {
      currentBrightness -= 15; // Zmniejszanie jasności
      if (currentBrightness < 5) currentBrightness = 5; // Blokada na min 5, aby całkiem nie zgasła
    }
    
    if (ledState) {
      stateChanged = true;
    }
  }
  lastCLKState = currentCLKState;

  static unsigned long lastLogTime = 0;
  if (millis() - lastLogTime > 500) {
    int lightValue = analogRead(sensorPin);
    int lightPercent = map(lightValue, 0, 4095, 0, 100);
    Serial.printf("Stan LED: %s | Jasność (0-255): %d | Czujnik: %d%%\n", ledState ? "Włączony" : "Wyłączony", currentBrightness, lightPercent); 
    lastLogTime = millis();
  }

  if (stateChanged) {
    if (ledState) {
      ledStrip.fill(ledStrip.Color(currentBrightness, currentBrightness, currentBrightness)); 
    } else {
      ledStrip.clear();
    }
    ledStrip.show();
    stateChanged = false; 
  }

//  delay(2);
}