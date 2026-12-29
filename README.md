# REFLEX ARENA
### Two-Player Arduino Reaction Game

**Reflex Arena** is a two-player competitive reaction-time game developed using an **Arduino Uno R3**. Players compete to press their assigned buttons as quickly as possible when their randomly assigned target LEDs activate.

The project combines embedded programming, digital input/output, reaction-time measurement, score calculation, LCD interaction, LED control, buzzer feedback, and SD card data logging.

---

## 1. Project Overview

The objective of Reflex Arena is to test and compare the reaction speeds of two players over multiple rounds.

Each player receives a randomly selected LED target. Once the targets become active, players must press their corresponding buttons as quickly as possible. The system measures reaction time, calculates scores, and determines the winner after the match.

### Main Features

- Two-player competitive gameplay.
- 8 push buttons (4 for each player).
- 8 target LEDs.
- Random target assignment.
- Random waiting period before each round.
- LED blinking to indicate active targets.
- Reaction-time measurement in milliseconds.
- Automatic score calculation and penalties.
- 20×4 I2C LCD display.
- Buzzer feedback.
- Final winner determination.
- Persistent winner indication using LEDs and LCD.
- SD card data logging using CSV files.
- Serial Monitor output for debugging and monitoring.

---

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno R3 | 1 |
| 20×4 I2C LCD | 1 |
| Push Buttons | 8 |
| LEDs | 8 |
| 74HC595 Shift Register | 1 |
| ULN2803A Darlington Array | 1 |
| Active Buzzer | 1 |
| Micro SD Card Module | 1 |
| Micro SD Card | 1 |
| Resistors | As required |
| Breadboard and jumper wires | As required |

---

## 3. Pin Configuration

### Push Buttons

| Button | Arduino Pin | Player |
|---|---|---|
| Q0 | 2 | Player 1 |
| Q1 | 3 | Player 1 |
| Q2 | 4 | Player 1 |
| Q3 | 5 | Player 1 |
| Q4 | 6 | Player 2 |
| Q5 | 7 | Player 2 |
| Q6 | 8 | Player 2 |
| Q7 | 9 | Player 2 |

### Other Components

| Component | Arduino Pin |
|---|---|
| 74HC595 Data | A0 |
| 74HC595 Clock | A1 |
| 74HC595 Latch | A2 |
| Buzzer | A3 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| SD Card CS | 10 |
| SD Card MOSI | 11 |
| SD Card MISO | 12 |
| SD Card SCK | 13 |

---

## 4. Gameplay

### Easy Mode

- Total rounds: **10**
- Each round contains 10 LED blinking cycles.
- Player 1 uses buttons Q0–Q3.
- Player 2 uses buttons Q4–Q7.
- Each player receives an independently randomized target.
- A random waiting period occurs before the targets activate.
- Players have a limited response period to press their assigned buttons.
- Reaction times and scores are calculated automatically.

### Scoring System

| Event | Score |
|---|---:|
| First correct response | +100 |
| Second correct response | +60 |
| Nearly simultaneous correct responses | +100 each |
| Wrong button press | -20 |
| False start | -30 |

A player's score cannot decrease below zero.

After completing all 10 rounds, the system compares the final scores and determines the match winner.

---

## 5. Winner Indication

At the end of the match, the system displays the final result on the LCD and indicates the winner through the LED groups.

- **Player 1 Wins:** Orange LED group (Q0–Q3) remains ON.
- **Player 2 Wins:** Yellow LED group (Q4–Q7) remains ON.
- **Draw:** Both LED groups remain ON.

The LCD displays the match result and the winning player's name.

The final winner indication remains active until the Arduino is reset.

---

## 6. SD Card Data Logging

Reflex Arena uses a Micro SD Card Module to store game records in CSV (Comma-Separated Values) format.

Two CSV files are used to organize the game data.

### rounds.csv

Stores individual round information.

| Field | Description |
|---|---|
| MatchID | Unique match identifier |
| Round | Round number |
| P1Target | Player 1 assigned target |
| P1Reaction | Player 1 reaction time |
| P2Target | Player 2 assigned target |
| P2Reaction | Player 2 reaction time |
| P1Score | Player 1 cumulative score |
| P2Score | Player 2 cumulative score |

### matches.csv

Stores the final match summary.

| Field | Description |
|---|---|
| MatchID | Unique match identifier |
| Difficulty | Game difficulty |
| TotalRounds | Number of rounds |
| P1Score | Final Player 1 score |
| P2Score | Final Player 2 score |
| Winner | Match winner or draw |

The CSV files can be opened on a computer using spreadsheet applications such as Microsoft Excel or Google Sheets.

---

## 7. Software and Development Environment

- Arduino IDE
- Arduino Uno R3
- C/C++ (Arduino)
- LiquidCrystal_I2C library
- SPI library
- SD library

---

## 8. How to Run

1. Assemble the hardware according to the circuit connections and pin configuration.
2. Insert a compatible Micro SD Card into the SD Card Module.
3. Connect the Arduino Uno R3 to your computer.
4. Open `Final.ino` in Arduino IDE.
5. Select **Arduino Uno** as the board.
6. Select the correct COM port.
7. Upload the program.
8. Open the Serial Monitor at **9600 baud** to observe system messages.
9. Start the game and compete through all 10 rounds.
10. After the match, remove the SD card safely and open the CSV files on a computer to review the recorded results.

---

## 9. Testing and Completion

The project has been implemented and tested with the following functionalities:

- Arduino hardware initialization.
- LCD initialization and display updates.
- Push-button detection and debouncing.
- LED control through the 74HC595 shift register.
- Buzzer feedback.
- Random target generation.
- Two-player reaction-time measurement.
- Score calculation and penalty handling.
- Complete 10-round gameplay.
- Final winner determination.
- Persistent winner indication.
- SD card initialization.
- CSV file creation and writing.
- Round data logging using `rounds.csv`.
- Reading and displaying CSV file contents through the Serial Monitor.

---

## 10. Project Information

**Project Name:** Reflex Arena  
**Project Type:** Embedded Systems / Arduino Project  
**Platform:** Arduino Uno R3  
**Programming Language:** C/C++  
**Game Mode:** Two-Player Easy Mode  
**Total Rounds:** 10  
**Data Storage:** Micro SD Card (CSV Format)  
**Project Status:** Completed

---

*Developed as an embedded systems project to demonstrate hardware interfacing, real-time input processing, timing, control logic, and external data storage using Arduino.*