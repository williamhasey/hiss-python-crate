# H.I.S.S.: The Heated and Intelligent Snake System

Controller code for a heated, self-weighing transport crate for a reticulated python, built for the Detroit Zoo as a University of Michigan robotics capstone (Winter 2025).

**Team:** William Hasey, Audrey Armstrong, Anish Balaji, Isabella Garcia

The crate uses heat, darkness, and a narrow entryway to draw the snake in on its own, then weighs it with a load cell array so keepers no longer have to carry and restrain the animal. The full design, testing, and results are in [`paper/HISS_Final_Report.pdf`](paper/HISS_Final_Report.pdf).

## Controller

William Hasey wrote the controller code. `firmware/PythonCageButtons/` is the final Arduino sketch. It runs an 18-state menu-driven state machine that:

- **Weighs the snake:** reads a 4-cell load cell array through an HX711 ADC, with tare and reset options.
- **Holds the temperature:** reads DS18B20 probes over 1-Wire every 5 seconds and switches the heat panel through a relay to keep the crate within 1 °F of a set point, with alarms below 70 °F and above 90 °F.
- **Takes keeper input:** a rotary encoder and push button, each debounced in its own small class (`RotaryEncoder`, `PushButton`), navigate the menus on a 16x2 LCD.

## Layout

```
firmware/PythonCageButtons/      final controller (open PythonCageButtons.ino in the Arduino IDE)
prototypes/LCD_Simple_State_Machine/   early LCD menu prototype (versions 1.1.0 and 2.1.0 in the history)
paper/HISS_Final_Report.pdf      final report
```

## Building

Open `firmware/PythonCageButtons/PythonCageButtons.ino` in the Arduino IDE, install the `LiquidCrystal`, `OneWire`, `DallasTemperature`, and `HX711` libraries from the Library Manager, and upload to an Arduino Mega (the load cell uses pins 51 and 53).
