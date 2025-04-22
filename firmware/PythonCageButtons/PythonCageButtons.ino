#include <LiquidCrystal.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <HX711.h>
#include "RotaryEncoder.h"
#include "PushButton.h"


// LCD pins: RS, E, D4, D5, D6, D7
const int rs = 7, en = 8, d4 = 9, d5 = 10, d6 = 11, d7 = 12;
//encoder pins. Encoder A, 3 | Encoder B, 2
const uint8_t BUTTON_DOWN_PIN = 2;
const uint8_t BUTTON_UP_PIN = 3;
const int ONE_WIRE_BUS = 13;
//button pin
const uint8_t BUTTON_PIN = 6;
const int RELAY_PIN = 4;
//Load Cell Pins
const int LOADCELL_DOUT_PIN = 51;
const int LOADCELL_SCK_PIN = 53;

//parameters
const unsigned long BUTTON_DEBOUNCE_TIME_MS = 20;
const unsigned long ENCODER_DEBOUNCE_TIME_MS = 20;
const int MAX_TEMPERATURE_FAHRENHEIT = 90; //maximum temperature for the alarm
const int MIN_TEMPERATURE_FAHRENHEIT = 70; //minimum temperature for the alarm
const long PRINT_DEBOUNCE_TIME_MS = 500; //how many milliseconds between reprinting
const float DESIRED_TEMP_INCREMENT_FAHRENHEIT = 0.5; //how many degrees to change the desired temp by per step of the encoder. 0.1 for final, 0.5 for demo
const unsigned long TEMP_GET_DEBOUNCE_TIME_MS = 5000; //5 seconds
const float TEMP_MARGIN = 1; //how many degrees fahrenheit within the desired temp is okay.
const float LOAD_CELL_SCALE_FACTOR = 11721.32857; //Scale factor for converting voltage into lbs.
const unsigned long WEIGHT_GET_DEBOUNCE_TIME_MS = 5000; //5 seconds

//states
const int startingState = 0;

const int mainMenuSelectSetTempState = 1;
const int mainMenuSelectViewTempState = 2;
const int mainMenuSelectWeightState = 3;
const int mainMenuSelectResetState = 4;

const int setTempMenuState = 5;
const int setTempDisplayScreenState = 6;
const int setTempConfirmScreenState = 7; //goes back to State 1

const int viewCurrentTempMenuState = 8;
const int viewDesiredTempMenuState = 9;

const int weightMenuSelectViewWeightState = 10;
const int weightMenuSelectTareWeightState = 11;
const int weightMenuSelectResetScaleState = 12;
const int weightMenuSelectGoBackState = 13; //goes back to state 3

const int weightMenuTareConfirmState = 14; //from state 11
const int weightMenuResetConfirmState = 15; //from state 12
const int weightMenuViewWeightState = 16; //from state 10

const int resetScreenState = 17; //goes back to State 1 and resets all variables. Comes from state 4

//data variables
float currentTemperature; //the temperature being read from DS18B20
float rawWeight = 0; //the weight being read by the load cells.
float prevRawWeight = rawWeight; //the previous raw weight from the last run through. Used to update tared weight

//user variables
float desiredTemperature = MIN_TEMPERATURE_FAHRENHEIT; //the temperature that the user has set. Resets to 
float taredWeight = rawWeight; //the weight being shown after using the tare function. Resets to rawWeight in the reset function

//state variables
bool buttonPressed;
bool buttonReleased;
bool upButtonPressed;
bool upButtonReleased;
bool downButtonPressed;
bool downButtonReleased;
int currentState = 1; //start the program in main menu state
int nextState = 1;
long encoderPosition = 0; //Unused
long encoderPrevPosition = encoderPosition; //Unused
long encoderDelta = encoderPosition = encoderPrevPosition; //Unused
int encoderDirection = 0;
long timeOfLastPrint = 0;
long timeOfLastTempGet = 0;
long timeOfLastWeightGet = 0;
bool printAgain = true;
bool relayIsOn = true;

//LCD characters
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


LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
//RotaryEncoder encoder(ENCODER_PIN_A, ENCODER_PIN_B);
PushButton button(BUTTON_PIN, BUTTON_DEBOUNCE_TIME_MS);
PushButton upButton(BUTTON_UP_PIN, BUTTON_DEBOUNCE_TIME_MS);
PushButton downButton(BUTTON_DOWN_PIN, BUTTON_DEBOUNCE_TIME_MS);

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

HX711 scale;


void setup() {
  Serial.begin(9600);
  //encoder.begin();
  lcd.begin(16, 2);
  button.begin();
  upButton.begin();
  downButton.begin();
  sensors.begin();

  //attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_A), isr, CHANGE);
  //attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_B), isr, CHANGE);

  lcd.print("Setup State");
  lcd.setCursor(0, 1);
  lcd.print("Reset If Static");

  lcd.createChar(1, inverseOne);
  lcd.createChar(2, inverseTwo);
  lcd.createChar(3, inverseThree);
  lcd.createChar(4, inverseFour);

  //Relay
  pinMode(RELAY_PIN, OUTPUT);

  //Load Cells
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(LOAD_CELL_SCALE_FACTOR);
  scale.tare(); //tare the scale at start.

}

//TODO: add interface with Relay based on temperature alarm
//TODO: add absolute temperature alarm.
//DONE: add scale reset
//DONE: add scale taring

void loop() {
  unsigned long now = millis();
  // put your main code here, to run repeatedly:
  button.update();  // Call this as often as possible
  upButton.update();
  downButton.update();
  //encoder.update();

  buttonPressed = button.wasPressed();
  upButtonPressed = upButton.wasPressed();
  downButtonPressed = downButton.wasPressed();

  //encoderTest();
  
  buttonReleased = button.wasReleased();
  upButtonReleased = upButton.wasReleased();
  downButtonReleased = downButton.wasReleased();

  //encoderPrevPosition = encoderPosition; //take last position value, Unused
  //encoderPosition = encoder.getPosition(); //Unused
  //encoderDirection = encoder.getDirection(); //1 = CW, -1 = CCW, 0 = none
  //encoderDelta = encoderPosition - encoderPrevPosition; //Unused
  

  //Temperature and Heat Panel Control

  //Get temperature
  if (now - timeOfLastTempGet > TEMP_GET_DEBOUNCE_TIME_MS) {
    sensors.requestTemperatures();
    currentTemperature = (sensors.getTempCByIndex(0) * 9.0) / 5.0 + 32.0;
    timeOfLastTempGet = now;
    //Serial.println(currentTemperature);
  }
  //temperatureTest();

  //alarms for too high, and for turning it off at desired temp
  if (relayIsOn &&
      (currentTemperature > (desiredTemperature + TEMP_MARGIN) ||
       currentTemperature > MAX_TEMPERATURE_FAHRENHEIT)) {
    digitalWrite(RELAY_PIN, LOW);
    relayIsOn = false;
    Serial.println("Relay turned OFF");
  }

  // Turn ON the relay (set HIGH) if it's off and temperature is too low
  else if (!relayIsOn &&
           currentTemperature < (desiredTemperature - TEMP_MARGIN)) {
    digitalWrite(RELAY_PIN, HIGH);
    relayIsOn = true;
    Serial.println("Relay turned ON");
  }

  //Load Cells
  //Get Weight
  if (now - timeOfLastWeightGet > WEIGHT_GET_DEBOUNCE_TIME_MS) {
    rawWeight = scale.get_units(10);
    //float weightChange = rawWeight - prevRawWeight;
    //taredWeight = taredWeight + weightChange;
    timeOfLastWeightGet = now;
    //prevRawWeight = rawWeight;
    Serial.println(rawWeight);
  }




  //define a state as a different screen to print
  switch (currentState) {

    case mainMenuSelectSetTempState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1 pos 1
        lcd.write(1); //inverse 1
        lcd.setCursor(1,0); //row 1, pos 2
        lcd.print(": Set Temp");
        lcd.setCursor(0, 1); //row 2, pos 1
        lcd.print("2: Current Temp");
        printAgain = false;
        timeOfLastPrint = now;
      }


      //button press overrides encoders in case encoder has noise
      if (buttonPressed) {
        nextState = setTempMenuState;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = mainMenuSelectViewTempState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = mainMenuSelectResetState;
      }

      break;

    case mainMenuSelectViewTempState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1, pos 1
        lcd.print("1: Set Temp");
        lcd.setCursor(0,1); //row 2 pos 1
        lcd.write(2); //inverse 2
        lcd.setCursor(1, 1); //row 2 pos 2
        lcd.print(": Current Temp");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //button press overrides encoders in case encoder has noise
      if (buttonPressed) {
        nextState = viewCurrentTempMenuState;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = mainMenuSelectWeightState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = mainMenuSelectSetTempState;
      }

      break;

    case mainMenuSelectWeightState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1 pos 1
        lcd.write(3); //inverse 3
        lcd.setCursor(1,0); //row 1, pos 2
        lcd.print(": Weighing");
        lcd.setCursor(0, 1); //row 2, pos 1
        lcd.print("4: Reset");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //button press overrides encoders in case encoder has noise
      if (buttonPressed) {
        nextState = weightMenuSelectViewWeightState;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = mainMenuSelectResetState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = mainMenuSelectViewTempState;
      }

      break;

    case mainMenuSelectResetState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1, pos 1
        lcd.print("3: Weighing");
        lcd.setCursor(0,1); //row 2 pos 1
        lcd.write(4); //inverse 4
        lcd.setCursor(1, 1); //row 2 pos 2
        lcd.print(": Reset");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //button press overrides encoders in case encoder has noise
      if (buttonPressed) {
        nextState = resetScreenState;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = mainMenuSelectSetTempState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = mainMenuSelectWeightState;
      }

      break;

    case setTempMenuState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Input");
        lcd.setCursor(0, 1);
        lcd.print("Temperature:");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = setTempDisplayScreenState;
      }

      break;

    case setTempDisplayScreenState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Current Input:");
        lcd.setCursor(0, 1);
        lcd.print(String(desiredTemperature) + " degF");
        printAgain = false;
        timeOfLastPrint = now;
      }

      if (buttonPressed) {
        nextState = setTempConfirmScreenState;
      }


      //setting desired temp
      if (upButtonPressed)
        desiredTemperature = desiredTemperature + DESIRED_TEMP_INCREMENT_FAHRENHEIT;
      else if (downButtonPressed)
        desiredTemperature = desiredTemperature - DESIRED_TEMP_INCREMENT_FAHRENHEIT;
      if (desiredTemperature < MIN_TEMPERATURE_FAHRENHEIT)
        desiredTemperature = MIN_TEMPERATURE_FAHRENHEIT;
      else if (desiredTemperature > MAX_TEMPERATURE_FAHRENHEIT)
        desiredTemperature = MAX_TEMPERATURE_FAHRENHEIT;
    

      break;

    case setTempConfirmScreenState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Setting to:");
        lcd.setCursor(0, 1);
        lcd.print(String(desiredTemperature) + " degF");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = mainMenuSelectSetTempState;
      }

      break;

    case viewCurrentTempMenuState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Current Temp:");
        lcd.setCursor(0, 1);
        lcd.print(String(currentTemperature) + " degF");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = mainMenuSelectViewTempState;
      }

      break;


    
    case viewDesiredTempMenuState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Desired Temp:");
        lcd.setCursor(0, 1);
        lcd.print(String(desiredTemperature) + " degF");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = mainMenuSelectSetTempState;
      }

      break;
    
    case weightMenuSelectViewWeightState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1 pos 1
        lcd.write(1); //inverse 1
        lcd.setCursor(1,0); //row 1, pos 2
        lcd.print(": View Weight");
        lcd.setCursor(0, 1); //row 2, pos 1
        lcd.print("2: Tare Scale");
        printAgain = false;
        timeOfLastPrint = now;
      }

      if (buttonPressed) {
        nextState = weightMenuViewWeightState;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = weightMenuSelectTareWeightState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = weightMenuSelectGoBackState;
      }

      break;
    case weightMenuSelectTareWeightState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1, pos 1
        lcd.print("1: View Weight");
        lcd.setCursor(0,1); //row 2 pos 1
        lcd.write(2); //inverse 2
        lcd.setCursor(1, 1); //row 2 pos 2
        lcd.print(": Tare Scale");
        printAgain = false;
        timeOfLastPrint = now;
      }

      if (buttonPressed) {
        nextState = weightMenuTareConfirmState;
        //tare logic in here so that it only happens once:
        //taredWeight = 0;
        scale.tare();
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = weightMenuSelectResetScaleState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = weightMenuSelectViewWeightState;
      }

      break;
    case weightMenuSelectResetScaleState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1 pos 1
        lcd.write(3); //inverse 3
        lcd.setCursor(1,0); //row 1, pos 2
        lcd.print(": Reset Scale");
        lcd.setCursor(0, 1); //row 2, pos 1
        lcd.print("4: Go Back");
        printAgain = false;
        timeOfLastPrint = now;
      }

      if (buttonPressed) {
        nextState = weightMenuResetConfirmState;
        //Reset scale logic in here so that it only happens once:
        //taredWeight = rawWeight;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = weightMenuSelectGoBackState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = weightMenuSelectTareWeightState;
      }

      break;
    case weightMenuSelectGoBackState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0,0); //row 1, pos 1
        lcd.print("3: Reset Scale");
        lcd.setCursor(0,1); //row 2 pos 1
        lcd.write(4); //inverse 4
        lcd.setCursor(1, 1); //row 2 pos 2
        lcd.print(": Go Back");
        printAgain = false;
        timeOfLastPrint = now;
      }

      if (buttonPressed) {
        nextState = mainMenuSelectWeightState;
      } 
      else if (upButtonPressed) {
        //clockwise
        nextState = weightMenuSelectViewWeightState;
      } 
      else if (downButtonPressed) {
        //counter clockwise
        nextState = weightMenuSelectResetScaleState;
      }

      break;
    case weightMenuTareConfirmState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Succesfully");
        lcd.setCursor(0, 1);
        lcd.print("tared");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = weightMenuSelectTareWeightState;
      }

      //TARE LOGIC
      //taken care of in weightMenuSelectTareWeightState

      break;
    case weightMenuResetConfirmState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Scale has been");
        lcd.setCursor(0, 1);
        lcd.print("reset");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = weightMenuSelectResetScaleState;
      }

      //Scale Reset Logic
      //careful with setting it in this state, then it is looped through and will continue to reset until no longer in this state
      //taken care of in weightMenuSelectResetScaleState

      break;
    case weightMenuViewWeightState:
      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Current Weight:");
        lcd.setCursor(0, 1);
        lcd.print(String(rawWeight) + " lbs");
        printAgain = false;
        timeOfLastPrint = now;
      }

      if (buttonPressed || upButtonPressed || downButtonPressed) {
        nextState = weightMenuSelectViewWeightState;
      }

      break;
    case resetScreenState:

      if (printAgain) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Resetting...");
        printAgain = false;
        timeOfLastPrint = now;
      }

      //go to next state with any input
      if (upButtonPressed || downButtonPressed || buttonPressed) {
        nextState = mainMenuSelectSetTempState;
        desiredTemperature = MIN_TEMPERATURE_FAHRENHEIT;
        //taredWeight = rawWeight;
      }

      //reset variables logic
      //since everything is resetting we can then continually reset stuff, but im going to throw it all up above on the state transition like the other variable changes.

      break;

  } // END switch

  //if we are changing states, we want to print again
  //we also want to print again conditionally in some states where values are updated
  if (currentState != nextState) {
    printAgain = true;
  }

  //if the time elapsed is greater than our print debounce, print again. For bug fixing, try disabling this. 
  if (now - timeOfLastPrint > PRINT_DEBOUNCE_TIME_MS) {
    printAgain = true;
  }

  currentState = nextState;
  
}

// void isr() {
//   encoder.update();
// }

// void encoderTest() {
//   long encoderPosition = encoder.getPosition();
//   int encoderDirection = encoder.getDirection(); //1 = CW, 0 = nothing, -1 = CCW

//   if (encoderDirection != 0) {
//     Serial.print("Position: ");
//     Serial.print(encoderPosition);
//     Serial.print("  Direction: ");
//     Serial.println(encoderDirection == 1 ? "CW" : "CCW");
//   }

// }

void buttonTest() {
    if (upButton.wasPressed()) {
        Serial.println("Button was pressed");
    }

    if (upButton.wasReleased()) {
        Serial.println("Button was released");
    }
}

void temperatureTest() {
  // Send the command to get temperatures
  sensors.requestTemperatures();
  //print the temperature in Celsius
  Serial.print("Temperature: ");
  Serial.print(sensors.getTempCByIndex(0));
  Serial.print((char)176);//shows degrees character
  Serial.print("C  |  ");

  //print the temperature in Fahrenheit
  Serial.print((sensors.getTempCByIndex(0) * 9.0) / 5.0 + 32.0);
  Serial.print((char)176);//shows degrees character
  Serial.println("F");
  
  delay(500);
}

