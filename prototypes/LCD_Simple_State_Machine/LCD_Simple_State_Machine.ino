#include <LiquidCrystal.h>

// Version History:
// 1.0.0 - Initial LCD POC - 3/20
// 1.1.0 - Rewored the code to be more robust and handle states and button presses - 3/26
// 2.1.0 - Add rest of states, Add slider button for demo - 4/2


//TODO:
//add _s to the end of all state variables
//add custom options for max and lowest heat settings, probably a fifth menu option called settings

// Initialize the LCD
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int currentState = 0;
int nextState = 0;

int buttonState;
int sliderState;
bool alreadyPrinted = false;
unsigned long previousMillis = 0;
const unsigned long interval = 3000;  // 3 seconds

//states
const int powerUp = 0;
const int menuSelect1 = 1;
const int menuSelect2 = 2;
const int menuSelect3 = 3;
const int menuSelect4 = 4;

const int inputTemp = 5;
const int inputTempDisplay = 6;
const int settingTemp = 7;

const int displaySetTemp = 8;
const int displayTempRed = 9;
const int displayTempBlue = 10;

const int currentWeight = 11;
const int weightMenuSelect1 = 12;
const int weightMenuSelect2 = 13;
const int taredConfirmation = 14;
const int scaleResetConfirmation = 15;
const int resetting = 16;


//retired states
const int menu1 = 999;
const int menu2 = 1000;

//pins
const int buttonPin = 7;
const int sliderPin = 8;

//values
int currentTemperature_v = 70;
int realWeight_v = 50;
int currentWeight_v = realWeight_v;



//unique characters created at
//https://arduinointro.com/lcdcustomcharacter/

byte inverseOne[] = {
  B11011,
  B10011,
  B11011,
  B11011,
  B11011,
  B11011,
  B10001,
  B11111,
};

byte inverseTwo[] = {
  B10001,
  B01110,
  B11110,
  B11101,
  B11011,
  B10111,
  B00000,
  B11111,
};

byte inverseThree[] = {
  B00000,
  B11101,
  B11011,
  B11101,
  B11110,
  B01110,
  B10001,
  B11111,
};

byte inverseFour[] = {
  B11101,
  B11001,
  B10101,
  B01101,
  B00000,
  B11101,
  B11101,
  B11111,
};




void setup() {
  lcd.begin(16, 2);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(sliderPin, INPUT_PULLUP);
  previousMillis = millis();  // Start the timer

  lcd.createChar(1, inverseOne);
  lcd.createChar(2, inverseTwo);
  lcd.createChar(3, inverseThree);
  lcd.createChar(4, inverseFour);

}

void loop() {
  unsigned long currentMillis = millis();
  buttonState = digitalRead(buttonPin);
  sliderState = digitalRead(sliderPin);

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
        nextState = menuSelect1;
      }
      break;

    case menuSelect1:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1 pos 1
        lcd.write(1); //inverse 1
        lcd.setCursor(1,0); //row 1, pos 2
        lcd.print(": Set Temp");
        lcd.setCursor(0, 1); //row 2, pos 1
        lcd.print("2: Current Temp");
        alreadyPrinted = true;
      }
  
      //state logic
      if (sliderState == LOW) {
        nextState = menuSelect2;
      } else if (buttonState == LOW) {
        nextState = inputTemp;
      }
      break;

    case menuSelect2:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1, pos 1
        lcd.print("1 : Set Temp");
        lcd.setCursor(0,1); //row 2 pos 1
        lcd.write(2); //inverse 2
        lcd.setCursor(1, 1); //row 2 pos 2
        lcd.print(": Current Temp");
        alreadyPrinted = true;
      }

      //state logic
      if (sliderState == LOW) {
        nextState = menuSelect3;
      } else if (buttonState == LOW) {
        nextState = displayTempRed;
      }
      break;

    case menuSelect3:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1 pos 1
        lcd.write(3); //inverse 3
        lcd.setCursor(1,0); //row 1, pos 2
        lcd.print(": Weighing");
        lcd.setCursor(0, 1); //row 2, pos 1
        lcd.print("4: Reset");
        alreadyPrinted = true;
      }

      //state logic
      if (sliderState == LOW) {
        nextState = menuSelect4;
      } else if (buttonState == LOW) {
        nextState = currentWeight;
      }
      break;

    case menuSelect4:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1, pos 1
        lcd.print("3: Weighing");
        lcd.setCursor(0,1); //row 2 pos 1
        lcd.write(4); //inverse 4
        lcd.setCursor(1, 1); //row 2 pos 2
        lcd.print(": Reset");
        alreadyPrinted = true;
      }

      //state logic
      if (sliderState == LOW) {
        nextState = menuSelect1;
      } else if (buttonState == LOW) {
        nextState = resetting;
      }
      break;

    case inputTemp:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Input");
        lcd.setCursor(0, 1);
        lcd.print("Temperature:");
        alreadyPrinted = true;
      }

      //state logic
      if (sliderState == LOW) {
        nextState = inputTempDisplay;
      }
      break;

    case inputTempDisplay:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("You input:");
        lcd.setCursor(0, 1);
        lcd.print(String(currentTemperature_v) + " degF");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = settingTemp;
      }

      //misc logic
      if (sliderState == LOW) {
        //keeps the temperature range between 70 and 90
        currentTemperature_v = currentTemperature_v + 1;
        if (currentTemperature_v > 90) {
          currentTemperature_v = 70;
        }
        //we want to print again if we have updated our temperature
        alreadyPrinted = false;
      }
      break;

    case settingTemp:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Setting...");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = menuSelect1;
      }
      break;

    case displayTempRed:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Current Temp:");
        lcd.setCursor(0, 1);
        lcd.print(String(currentTemperature_v) + " degF");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = displaySetTemp;
      }
      break;

    //case displayTempBlue:

    case displaySetTemp:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Set Temp:");
        lcd.setCursor(0, 1);
        lcd.print(String(currentTemperature_v) + " degF");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = menuSelect2;
      }
      break;

    
    case currentWeight:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Current Weight:");
        lcd.setCursor(0, 1);
        lcd.print(String(currentWeight_v) + " lbs");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = weightMenuSelect1;
      }

      //DEMO add weight functionality and reprint
      if (sliderState == LOW) {
        currentWeight_v = currentWeight_v + 5;
        realWeight_v = realWeight_v + 5;
        alreadyPrinted = false;
      }
      break;

    case weightMenuSelect1:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.write(1); //inverse 1
        lcd.setCursor(1, 0);
        lcd.print(": Tare");
        lcd.setCursor(0, 1);
        lcd.print("2: Reset Scale");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = taredConfirmation;
      } else if (sliderState == LOW) {
        nextState = weightMenuSelect2;
      }
      break;

    case weightMenuSelect2:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("1: Tare");
        lcd.setCursor(0, 1);
        lcd.write(2); //inverse 2
        lcd.setCursor(1, 1);
        lcd.print(": Reset Scale");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = scaleResetConfirmation;
      } else if (sliderState == LOW) {
        nextState = weightMenuSelect1;
      }
      break;

    case taredConfirmation:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Succesfully");
        lcd.setCursor(0, 1);
        lcd.print("tared");
        alreadyPrinted = true;
      }
      
      //state logic
      if (buttonState == LOW) {
        nextState = currentWeight;
      } 

      //misc logic
      currentWeight_v = 0;
      break;

    case scaleResetConfirmation:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Scale has been");
        lcd.setCursor(0, 1);
        lcd.print("reset");
        alreadyPrinted = true;
      }

      //state logic
      if (buttonState == LOW) {
        nextState = menuSelect3;
      }

      currentWeight_v = realWeight_v;
      break;

    case resetting:
      if (!alreadyPrinted) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Resetting...");
        alreadyPrinted = true;

        //misc logic
        realWeight_v = 50;
        currentWeight_v = realWeight_v;
        currentTemperature_v = 70;

      }

      //state logic
      if (buttonState == LOW) {
        nextState = powerUp;
      }
      break;

      //misc logic is in the print if-statement

      

  } //end switch statement
  
  //if we are changing states, we want to print again
  if (currentState != nextState) {
    alreadyPrinted = false;
  }
  currentState = nextState;  // Move to the next state
  delay(100);
}