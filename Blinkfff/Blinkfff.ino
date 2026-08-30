#include <TM1637Display.h>

// Define pins for LED signals
int signal1[] = {29, 27, 25}; // Red, Green, Yellow,  LEDs for signal 1
int signal2[] = {32, 30, 28}; // Red, Green, Yellow,  LEDs for signal 2
int signal3[] = {22, 24, 26}; // Red, Green, Yellow,  LEDs for signal 3
int signal4[] = {5, 4, 3};    // Red, Green, Yellow,  LEDs for signal 4

// Define pins for IR sensors
int sensor1[] = {A3, A4, A5}; // IR sensors for signal 1
int sensor2[] = {A6, A7, A8}; // IR sensors for signal 2  
int sensor3[] = {A9, A10, A11}; // IR sensors for signal 3
int sensor4[] = {A0, A1, A2}; // IR sensors for signal 4

// Define pins for TM1637 displays
TM1637Display display1(13, 12); // TM1637 display for signal 1
TM1637Display display2(7, 6);   // TM1637 display for signal 2
TM1637Display display3(8, 9);   // TM1637 display for signal 3
TM1637Display display4(11, 10); // TM1637 display for signal 4

// Time durations for each state in milliseconds
int redDelay = 5000;
int yellowDelay = 2000;

void setup() {
  // Initialize IR sensor pins as inputs
  for (int i = 0; i < 3; i++) {
    pinMode(sensor1[i], INPUT);
    pinMode(sensor2[i], INPUT);
    pinMode(sensor3[i], INPUT);
    pinMode(sensor4[i], INPUT);
  }
  
  // Initialize LED pins as outputs
  for (int i = 0; i < 3; i++) {
    pinMode(signal1[i], OUTPUT);
    pinMode(signal2[i], OUTPUT);
    pinMode(signal3[i], OUTPUT);
    pinMode(signal4[i], OUTPUT);
  }

  // Initialize TM1637 displays
  display1.setBrightness(0x0f); // set brightness level
  display2.setBrightness(0x0f);
  display3.setBrightness(0x0f);
  display4.setBrightness(0x0f);
}

void loop() {
  // Read sensor values
  int density1 = readDensity(sensor1);
  int density2 = readDensity(sensor2);
  int density3 = readDensity(sensor3);
  int density4 = readDensity(sensor4);

  // Control traffic lights based on density
  controlTraffic(signal1, density1, display1);
  controlTraffic(signal2, density2, display2);
  controlTraffic(signal3, density3, display3);
  controlTraffic(signal4, density4, display4);
}

// Function to read density from IR sensors
int readDensity(int sensor[]) {
  int density = 0;
  for (int i = 0; i < 3; i++) {
    if (digitalRead(sensor[i]) == LOW) {
      density++; // Increment density if sensor detects an object
    }
  }
  return density;
}

// Function to control traffic lights based on density
void controlTraffic(int signal[], int density, TM1637Display display) {
  // Making Green LED ON, Red and Yellow LEDs OFF
  digitalWrite(signal[0], HIGH);
  digitalWrite(signal[1], LOW);
  digitalWrite(signal[2], LOW);
  display.showNumberDec(0, false); // Display "0" for green

  delay(redDelay);

  // If density is high, switch to yellow for 2 seconds
  if (density > 0) {
    digitalWrite(signal[0], LOW);
    digitalWrite(signal[1], HIGH);
    display.showNumberDec(0, false); // Display "0" for yellow
    delay(yellowDelay);
    digitalWrite(signal[1], LOW);
  }

  // Making Red LED ON, Green and Yellow LEDs OFF
  digitalWrite(signal[0], LOW);
  digitalWrite(signal[1], LOW);
  digitalWrite(signal[2], HIGH);
  display.showNumberDec(0, false); // Display "0" for red
}
