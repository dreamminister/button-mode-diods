#include <Arduino.h>

const int redLED = 6; 
const int blueLED = 16;
const int extButtonPin = 17;
const int bootButtonPin = 0;

// Змінні для режиму
int mode = 0; // 0 - по черзі, 1 - разом

int extButtonState;             
int lastExtButtonState = LOW;   
unsigned long lastExtDebounceTime = 0; 

int bootButtonState;             
int lastBootButtonState = HIGH; // Для BOOT стандартний стан HIGH
unsigned long lastBootDebounceTime = 0; 

const unsigned long debounceDelay = 50; 

void setup() {
  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(extButtonPin, INPUT);
  pinMode(bootButtonPin, INPUT_PULLUP);
}

void loop() {
  // --- ОБРОБКА ЗОВНІШНЬОЇ КНОПКИ (GPIO 17) ---
  int readingExt = digitalRead(extButtonPin);
  if (readingExt != lastExtButtonState) {
    lastExtDebounceTime = millis();
  }
  if ((millis() - lastExtDebounceTime) > debounceDelay) {
    if (readingExt != extButtonState) {
      extButtonState = readingExt;
      if (extButtonState == HIGH) {
        mode = 1;
      }
    }
  }
  lastExtButtonState = readingExt;

  // --- ОБРОБКА КНОПКИ BOOT (GPIO 0) ---
  int readingBoot = digitalRead(bootButtonPin);
  if (readingBoot != lastBootButtonState) {
    lastBootDebounceTime = millis();
  }
  if ((millis() - lastBootDebounceTime) > debounceDelay) {
    if (readingBoot != bootButtonState) {
      bootButtonState = readingBoot;
      if (bootButtonState == LOW) { 
        mode = 0; 
      }
    }
  }
  lastBootButtonState = readingBoot;

  // --- ЛОГІКА МИГОТІННЯ ---
  if (mode == 1) {
    // Режим: Разом (активується зовнішньою кнопкою)
    digitalWrite(redLED, HIGH);
    digitalWrite(blueLED, HIGH);
    delay(150); 
    digitalWrite(redLED, LOW);
    digitalWrite(blueLED, LOW);
    delay(150);
  } 
  else {
    // Режим: По черзі (активується кнопкою BOOT)
    digitalWrite(redLED, HIGH); 
    digitalWrite(blueLED, LOW); 
    delay(200); 
    digitalWrite(redLED, LOW); 
    delay(100); 
    digitalWrite(blueLED, HIGH); 
    delay(200); 
    digitalWrite(blueLED, LOW);
    delay(100);
  }
}