
#include <LiquidCrystal.h>

#define BUZZER 13

#define c4 262
#define d4 294
#define e4 330
#define f4 349
#define g4 392
#define a4 440
#define as4 466
#define c5 523
#define b4 494
#define d5 587
#define e5 659
#define g5 784
#define f5 698

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

int LEDs[] = {10, 9, 8};
int ledNumber = 3;

const int buttonPin = 7;

// Birthday melody
int melody[] = {
  g4, g4, a4, g4, c5, b4,
  g4, g4, a4, g4, d5, c5,
  g4, g4, g5, e5, c5, b4, a4,
  f5, f5, e5, c5, d5, c5
};

int durations[] = {
  4, 8, 4, 4, 4, 2,
  4, 8, 4, 4, 4, 2,
  4, 8, 4, 4, 4, 4, 2,
  4, 8, 4, 4, 4, 2
};

// System variables
bool systemRunning = false;
bool songPlaying = false;
bool lcdVisible = true;

// Music variables
int noteIndex = 0;
unsigned long nextNoteTime = 0;

// LED variables
unsigned long previousLED = 0;

// LCD variables
unsigned long previousLCD = 0;

// Button debounce variables
int lastButtonReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40;

void setup() {

  lcd.begin(16, 2);
  lcd.print("Happy Birthday");

  pinMode(BUZZER, OUTPUT);

  pinMode(buttonPin, INPUT_PULLUP);

  for (int i = 0; i < ledNumber; i++) {
    pinMode(LEDs[i], OUTPUT);
    digitalWrite(LEDs[i], LOW);
  }

  randomSeed(analogRead(A0));
}

void loop() {

  unsigned long currentTime = millis();

  // Button reading and debounce
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonReading) {
    lastDebounceTime = currentTime;
  }

  if (currentTime - lastDebounceTime >= debounceDelay) {

    if (reading != stableButtonState) {

      stableButtonState = reading;

      // Button pressed
      if (stableButtonState == LOW) {

        systemRunning = !systemRunning;

        if (systemRunning) {

          // Start system
          noteIndex = 0;
          songPlaying = true;

          nextNoteTime = currentTime;

          previousLED = currentTime;
          previousLCD = currentTime;

          lcd.clear();
          lcd.print("Happy Birthday");
          lcd.display();

          lcdVisible = true;
        }

        else {

          // Stop system
          songPlaying = false;

          noTone(BUZZER);

          for (int i = 0; i < ledNumber; i++) {
            digitalWrite(LEDs[i], LOW);
          }

          lcd.display();
          lcd.clear();
          lcd.print("Happy Birthday");

          lcdVisible = true;
        }
      }
    }
  }

  lastButtonReading = reading;


  // Only run when system is ON

  if (systemRunning) {

    // 2. Birthday Song

    if (songPlaying && currentTime >= nextNoteTime) {

      if (noteIndex < 26) {

        int duration = 1000 / durations[noteIndex];

        tone(BUZZER, melody[noteIndex], duration);

        nextNoteTime = currentTime + duration * 1.6;

        noteIndex++;
      }

      else {

        noTone(BUZZER);
        songPlaying = false;
      }
    }


    // 3. Random LED

    if (currentTime - previousLED >= 500) {

      previousLED = currentTime;

      for (int i = 0; i < ledNumber; i++) {
        digitalWrite(LEDs[i], LOW);
      }

      int randomLED = random(0, ledNumber);

      digitalWrite(LEDs[randomLED], HIGH);
    }


    // 4. LCD Blinking

    if (currentTime - previousLCD >= 500) {

      previousLCD = currentTime;

      if (lcdVisible) {
        lcd.noDisplay();
        lcdVisible = false;
      }

      else {
        lcd.display();
        lcdVisible = true;
      }
    }
  }
}
