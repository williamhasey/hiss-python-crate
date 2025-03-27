#include <LiquidCrystal.h>

// Version History:
// 1.0.0 - Initial LCD POC - 3/20
// 1.1.0 - Rewored the code to be more robust and handle states and button presses - 3/26

// Initialize the LCD
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int currentState = 0;
int nextState = 0;

int buttonState;
bool alreadyPrinted = false;
unsigned long previousMillis = 0;
const unsigned long interval = 3000;  // 3 seconds

const int powerUp = 0;
const int menu1 = 1;
const int menu2 = 2;

const int buttonPin = 7;

void setup() {
  lcd.begin(16, 2);
  pinMode(buttonPin, INPUT_PULLUP);
  previousMillis = millis();  // Start the timer
}

void loop() {
  unsigned long currentMillis = millis();
  buttonState = digitalRead(buttonPin);

  switch (currentState) {
    
    case powerUp:
      //printing stuff
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.print("Powering Up");
        alreadyPrinted = true;
      }
      
      //state logic
      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;  // Reset timer at power-up
        nextState = menu1;
      }
      break;
    
    case menu1:
      //printing stuff
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.print("1: Set Temp");
        lcd.setCursor(0, 1);
        lcd.print("2: Current Temp");
        alreadyPrinted = true;
      }
    
      //state logic
    
      //timer orto advance to the other menu screen
      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;  // Reset timer
        nextState = menu2;
      }
      //selected 1
      else if () {
      
      }
      break;

    case menu2:
      //printing stuff
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.print("3: Weighing");
        lcd.setCursor(0, 1);
        lcd.print("4: Reset");
        alreadyPrinted = true;
      }
    
      //state logic
    
      //timer to advance to the other menu screen
      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;  // Reset timer
        nextState = menu1;
      }
      break;
  }
  
  //if we are changing states, we want to print again
  if (currentState != nextState) {
    alreadyPrinted = false;
  }
  currentState = nextState;  // Move to the next state
}