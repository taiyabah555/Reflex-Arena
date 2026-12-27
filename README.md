# REFLEX ARENA
### Two-Player Arduino Reaction Game

**Reflex Arena** is a two-player competitive reaction-time game developed using an Arduino Uno R3. Players compete by pressing their assigned buttons as quickly as possible when their target LEDs activate.

The project combines hardware interaction, reaction-time measurement, score calculation, LCD output, LED indicators, buzzer feedback, and SD card data logging.

---

## 1. Project Overview

The main objective is to test and compare the reaction speeds of two players through multiple rounds.

The current development focuses on **Easy Mode**, which consists of 10 rounds.

### Main Features

- Two-player competitive gameplay.
- Eight target buttons and eight LEDs.
- Random target activation.
- Reaction-time measurement in milliseconds.
- Automatic score calculation.
- 20x4 I2C LCD display.
- Buzzer feedback.
- Final winner determination.
- SD card logging (integration in progress).

---

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno R3 | 1 |
| 20x4 I2C LCD | 1 |
| Push Buttons | 8 |
| LEDs | 8 |
| 74HC595 Shift Register | 1 |
| Buzzer | 1 |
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
- Player 1 uses buttons Q0–Q3.
- Player 2 uses buttons Q4–Q7.
- Each player receives a target.
- Players must press their corresponding target button after activation.
- The game measures their reaction times.
- The first correct response receives more points than the second response.

### Scoring System

| Event | Score |
|---|---:|
| First correct response | +100 |
| Second correct response | +60 |
| Wrong button press | -20 |
| False start | -30 |

The final scores are compared after Round 10 to determine the winner.

---

## 5. Winner Indication

The intended final result display is:

- **Player 1 wins:** Orange LED group (Q0–Q3) remains ON.
- **Player 2 wins:** Yellow LED group (Q4–Q7) remains ON.
- **Draw:** Both LED groups remain ON.

The LCD should display the match result and the winning player's name.

The winner indication should remain visible until the Arduino is reset.

*Final winner indication is still undergoing testing.*

---

## 6. Current Development Progress

### Implemented and Tested

- Arduino Uno hardware setup.
- LCD initialization and text display.
- Button input detection.
- LED control through the 74HC595 shift register.
- Buzzer functionality.
- Two-player target assignment.
- Reaction-time measurement.
- Score calculation.
- Easy Mode with 10 rounds.
- Completion of all 10 rounds when SD logging calls are disabled.

### Pending / Under Testing

- Final winner LED indication.
- Reliable final winner display on the LCD.
- SD card integration with the main game.
- Saving individual round results and reaction times.
- Saving final match results.
- Testing the complete game with SD logging enabled.

**Important:** SD card initialization and a standalone file-writing test have succeeded. However, enabling SD logging in the main game has caused freezing during gameplay. Logging is temporarily disabled while this issue is investigated.

---

## 7. SD Card Logging

The planned logging system will maintain two CSV files:

**rounds.csv**
- Round number.
- Player 1 reaction time.
- Player 2 reaction time.
- Round scores.
- Round result.

**matches.csv**
- Final Player 1 score.
- Final Player 2 score.
- Match winner.
- Match summary.

These records will allow match results to be reviewed after gameplay.

---

## 8. Software and Development Environment

- Arduino IDE
- Arduino Uno R3
- C/C++ (Arduino)
- LiquidCrystal_I2C library
- SD library
- SPI library

---

## 9. How to Run

1. Connect the hardware according to the pin configuration.
2. Insert the SD card into the SD card module (when testing logging).
3. Connect the Arduino Uno to the computer.
4. Open the Reflex Arena `.ino` file in Arduino IDE.
5. Select **Arduino Uno** as the board.
6. Select the correct COM port.
7. Upload the sketch.
8. Start playing and complete the 10 rounds.

---

## 10. Future Development

After Easy Mode is fully stabilized, planned improvements include:

- Reliable SD card logging.
- Additional difficulty levels.
- Improved match result presentation.
- High-score tracking.
- Match history storage.

---

**Project:** Reflex Arena  
**Platform:** Arduino Uno R3  
**Current Development Stage:** Easy Mode – Finalization and Testing