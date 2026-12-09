#include <Adafruit_NeoPixel.h>

#define LED_PIN           5
#define NUM_LEDS          192
#define BUTTON_PIN        13 

#define ENCODER_CLK       12 
#define ENCODER_DT        14 

#define BRIGHTNESS_STEP   5    // Wielkość kroku (było 15; zmniejsz na 2 lub 3 dla jeszcze drobniejszej regulacji)
#define ENCODER_DEBOUNCE  25   // Minimalny odstęp w ms między impulsami (większa wartość = mniejsza czułość)
#define TICKS_PER_STEP    1    // Ile kliknięć pokrętła przypada na 1 krok zmiany (1 = każdy klik, 2 = co drugi klik)
 
// Używamy NEO_RGB dla taśmy WS2811
Adafruit_NeoPixel ledStrip = Adafruit_NeoPixel(NUM_LEDS, LED_PIN, NEO_RGB + NEO_KHZ800);

const int sensorPin = 4; 

bool ledState = false;         
int buttonState = LOW;
int lastReading = LOW;   
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; 

// Zmienne enkodera
int lastCLKState;
int currentBrightness = 255; // Początkowa jasność na max (od 5 do 255)
int encoderTicks = 0;
unsigned long lastEncoderTime = 0;

bool stateChanged = true; 

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(sensorPin, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLDOWN); 

  pinMode(ENCODER_CLK, INPUT_PULLDOWN);
  pinMode(ENCODER_DT, INPUT_PULLDOWN);
  lastCLKState = digitalRead(ENCODER_CLK);

  ledStrip.begin();            
  ledStrip.setBrightness(255); 
  ledStrip.clear();
  ledStrip.show();             
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == HIGH) {
        ledState = !ledState; 
        stateChanged = true;  
      }
    }
  }
  lastReading = reading;

  int currentCLKState = digitalRead(ENCODER_CLK);
  if (currentCLKState != lastCLKState && currentCLKState == HIGH) {
    if (millis() - lastEncoderTime > ENCODER_DEBOUNCE) {
      if (digitalRead(ENCODER_DT) != currentCLKState) {
        if (encoderTicks < 0) encoderTicks = 0; 
        encoderTicks++;
      } else {
        if (encoderTicks > 0) encoderTicks = 0;
        encoderTicks--;
      }

      if (encoderTicks >= TICKS_PER_STEP) {
        currentBrightness += BRIGHTNESS_STEP;
        if (currentBrightness > 255) currentBrightness = 255;
        encoderTicks = 0;
        if (ledState) stateChanged = true;
      } else if (encoderTicks <= -TICKS_PER_STEP) {
        currentBrightness -= BRIGHTNESS_STEP;
        if (currentBrightness < 0) currentBrightness = 0;
        encoderTicks = 0;
        if (ledState) stateChanged = true;
      }

      lastEncoderTime = millis();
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
}