

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <SD.h>


// ==========================================
// REFLEX ARENA - EASY MODE
// Arduino Uno R3
// ==========================================


// ---------- LCD ----------
LiquidCrystal_I2C lcd(0x27, 20, 4);


// ---------- LED DRIVER ----------
const byte DATA_PIN = A0;
const byte CLOCK_PIN = A1;
const byte LATCH_PIN = A2;


// ---------- BUZZER ----------
const byte BUZZER_PIN = A3;


// ---------- SD CARD ----------
const byte SD_CS = 10;
bool sdReady = false;


// ---------- BUTTONS ----------
const byte buttonPins[8] = {
  2, 3, 4, 5, 6, 7, 8, 9
};


// ---------- GAME SETTINGS ----------
const byte TOTAL_ROUNDS = 10;
const byte TOTAL_BLINKS = 10;


const unsigned long BLINK_ON = 300;
const unsigned long BLINK_OFF = 300;
const unsigned long BLINK_CYCLE = 600;
const unsigned long RESPONSE_TIME = 6000;
const unsigned long DEBOUNCE_TIME = 30;


// Scoring
const int FIRST_POINTS = 100;
const int SECOND_POINTS = 60;
const int WRONG_PENALTY = 20;
const int EARLY_PENALTY = 30;


// ---------- BUTTON DEBOUNCE ----------
bool lastRaw[8];
bool stableState[8];


unsigned long lastChange[8];


// ---------- GAME STATES ----------
enum GameState {
  INTRO,
  WAITING,
  ACTIVE,
  ROUND_GAP,
  GAME_OVER
};


GameState gameState = INTRO;


// ---------- GAME VARIABLES ----------
byte roundNumber = 0;


int scores[2] = {0, 0};


byte targets[2];


bool answered[2] = {false, false};
bool falseStart[2] = {false, false};


long reactionMs[2] = {-1, -1};


byte correctCount = 0;
unsigned long firstCorrectTime = 0;


unsigned long stateStart = 0;
unsigned long activeStart = 0;
unsigned long waitDuration = 0;


unsigned long matchID = 0;


// ---------- BUZZER ----------
bool buzzerActive = false;
unsigned long buzzerEnd = 0;


// ---------- DISPLAY ----------
unsigned long lastDisplayUpdate = 0;


// ==========================================
// LED CONTROL
// ==========================================


void showLEDs(byte pattern) {
  digitalWrite(LATCH_PIN, LOW);


  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, pattern);


  digitalWrite(LATCH_PIN, HIGH);
}


// ==========================================
// BUZZER CONTROL
// ==========================================


void beep(unsigned long duration) {
  digitalWrite(BUZZER_PIN, HIGH);


  buzzerActive = true;
  buzzerEnd = millis() + duration;
}


void updateBuzzer(unsigned long now) {
  if (buzzerActive && (long)(now - buzzerEnd) >= 0) {
    digitalWrite(BUZZER_PIN, LOW);
    buzzerActive = false;
  }
}


// ==========================================
// LCD HELPERS
// ==========================================


void printLine(byte row, const char* message) {

  lcd.setCursor(0, row);

  byte i = 0;

  while (message[i] != '\0' && i < 20) {
    lcd.print(message[i]);
    i++;
  }

  while (i < 20) {
    lcd.print(' ');
    i++;
  }
}

void printLine(byte row, const __FlashStringHelper* message) {

  lcd.setCursor(0, row);

  char c;
  byte i = 0;

  PGM_P p = (PGM_P)message;

  while ((c = pgm_read_byte(p++)) != 0 && i < 20) {
    lcd.print(c);
    i++;
  }

  while (i < 20) {
    lcd.print(' ');
    i++;
  }
}


void updateDisplay(unsigned long now) {

  if (gameState == GAME_OVER) return;

  if (now - lastDisplayUpdate < 200) return;

  lastDisplayUpdate = now;

  lcd.setCursor(0, 0);
  lcd.print(F("REFLEX ARENA       "));

  lcd.setCursor(0, 1);
  lcd.print(F("ROUND: "));
  if (roundNumber < 10) lcd.print('0');
  lcd.print(roundNumber);
  lcd.print(F(" / 10          "));

  lcd.setCursor(0, 2);
  lcd.print(F("P1: "));
  if (scores[0] < 1000) lcd.print('0');
  if (scores[0] < 100) lcd.print('0');
  if (scores[0] < 10) lcd.print('0');
  lcd.print(scores[0]);

  lcd.print(F("  P2: "));

  if (scores[1] < 1000) lcd.print('0');
  if (scores[1] < 100) lcd.print('0');
  if (scores[1] < 10) lcd.print('0');
  lcd.print(scores[1]);

  lcd.print(' ');

  lcd.setCursor(0, 3);

  if (gameState == INTRO) {
    lcd.print(F("Starting soon...    "));
  }
  else if (gameState == WAITING) {
    lcd.print(F("GET READY!          "));
  }
  else if (gameState == ACTIVE) {

    unsigned long elapsed = now - activeStart;
    byte blinkNumber = elapsed / BLINK_CYCLE + 1;

    if (blinkNumber > TOTAL_BLINKS) {
      blinkNumber = TOTAL_BLINKS;
    }

    lcd.print(F("BLINK: "));
    if (blinkNumber < 10) lcd.print('0');
    lcd.print(blinkNumber);
    lcd.print(F(" / 10          "));
  }
  else if (gameState == ROUND_GAP) {
    lcd.print(F("ROUND COMPLETE!    "));
  }
}



// ==========================================
// SCORE CONTROL
// ==========================================


void addPenalty(byte player, int amount) {


  scores[player] -= amount;


  if (scores[player] < 0) {
    scores[player] = 0;
  }
}


// ==========================================
// SD CARD LOGGING
// ==========================================


void logRound() {

  Serial.println(F("LOG ROUND START"));

  if (!sdReady) {
    Serial.println(F("SD NOT READY"));
    return;
  }

  File file = SD.open("test.txt", FILE_WRITE);

  if (!file) {
    Serial.println(F("FILE OPEN FAILED"));
    return;
  }

  file.println(F("ROUND COMPLETED"));

  file.flush();
  file.close();

  lcd.backlight();

  Serial.println(F("FILE WRITE COMPLETED"));
}



void logMatch() {

  if (!sdReady) {
    Serial.println(F("SD NOT READY"));
    return;
  }

  File file = SD.open("matches.csv", FILE_WRITE);

  if (!file) {
    Serial.println(F("MATCH FILE ERROR"));
    return;
  }

  if (file.size() == 0) {
    file.println(F("MatchID,Difficulty,TotalRounds,P1Score,P2Score,Winner"));
  }

  file.print(matchID);
  file.print(',');
  file.print(F("EASY"));
  file.print(',');
  file.print(TOTAL_ROUNDS);
  file.print(',');
  file.print(scores[0]);
  file.print(',');
  file.print(scores[1]);
  file.print(',');

  if (scores[0] > scores[1]) {
    file.println(F("Player 1"));
  }
  else if (scores[1] > scores[0]) {
    file.println(F("Player 2"));
  }
  else {
    file.println(F("Draw"));
  }

  file.flush();

  bool success = !file.getWriteError();
  file.close();

  if (success) {
    Serial.println(F("MATCH SAVED!"));
  } else {
    Serial.println(F("MATCH WRITE ERROR"));
  }
}



// ==========================================
// START A NEW ROUND
// ==========================================


void startRound(unsigned long now) {


  roundNumber++;


  answered[0] = false;
  answered[1] = false;


  falseStart[0] = false;
  falseStart[1] = false;


  reactionMs[0] = -1;
  reactionMs[1] = -1;


  correctCount = 0;
  firstCorrectTime = 0;


  // Independent random targets.
  // P1 uses Q0-Q3.
  // P2 uses Q4-Q7.


  targets[0] = random(0, 4);
  targets[1] = random(4, 8);


  // Random waiting period: 2-5 seconds.
  waitDuration = random(2000, 5001);


  stateStart = now;


  gameState = WAITING;


  showLEDs(0);


  Serial.println();
  Serial.print("ROUND ");
  Serial.println(roundNumber);


  Serial.print("P1 target: Q");
  Serial.println(targets[0]);


  Serial.print("P2 target: Q");
  Serial.println(targets[1]);


  Serial.println(F("Waiting for targets..."));
}


// ==========================================
// HANDLE BUTTON PRESS
// ==========================================


void handleButtonPress(byte button, unsigned long now) {


  byte player = (button < 4) ? 0 : 1;


  // Premature press
  if (gameState == WAITING) {


    if (!falseStart[player]) {


      falseStart[player] = true;


      addPenalty(player, EARLY_PENALTY);


      beep(200);


      Serial.print("FALSE START: PLAYER ");
      Serial.println(player + 1);
    }


    return;
  }


  // Only accept responses during active round.
  if (gameState != ACTIVE) {
    return;
  }


  // Ignore additional presses after answering.
  if (answered[player]) {
    return;
  }


  // Correct button
  if (button == targets[player]) {


    answered[player] = true;


    reactionMs[player] = now - activeStart;


    // First correct response
    if (correctCount == 0) {


      scores[player] += FIRST_POINTS;


      firstCorrectTime = now;


      correctCount++;


      Serial.print("PLAYER ");
      Serial.print(player + 1);
      Serial.println(" FIRST! +100");


    }


    // Second response, or nearly simultaneous response
    else {


      if (now - firstCorrectTime <= 5) {
        scores[player] += FIRST_POINTS;


        Serial.print("PLAYER ");
        Serial.print(player + 1);
        Serial.println(" TIED FIRST! +100");
      }


      else {
        scores[player] += SECOND_POINTS;


        Serial.print("PLAYER ");
        Serial.print(player + 1);
        Serial.println(" SECOND! +60");
      }


      correctCount++;
    }


    beep(100);


    Serial.print("Reaction time: ");
    Serial.print(reactionMs[player]);
    Serial.println(" ms");
  }


  // Wrong button
  else {


    addPenalty(player, WRONG_PENALTY);


    beep(200);


    Serial.print("PLAYER ");
    Serial.print(player + 1);
    Serial.println(" WRONG BUTTON! -20");
  }
}


// ==========================================
// BUTTON SCANNING
// ==========================================


void scanButtons(unsigned long now) {


  for (byte i = 0; i < 8; i++) {


    bool reading = digitalRead(buttonPins[i]);


    if (reading != lastRaw[i]) {


      lastRaw[i] = reading;


      lastChange[i] = now;
    }


    if (now - lastChange[i] >= DEBOUNCE_TIME) {


      if (reading != stableState[i]) {


        stableState[i] = reading;


        // INPUT_PULLUP: LOW means pressed.
        if (stableState[i] == LOW) {


          handleButtonPress(i, now);
        }
      }
    }
  }
}


// ==========================================
// UPDATE TARGET LED BLINKING
// ==========================================


void updateGameLEDs(unsigned long now) {


  if (gameState != ACTIVE) {
    showLEDs(0);
    return;
  }


  unsigned long elapsed = now - activeStart;


  byte pattern = 0;


  bool ledOn = (elapsed % BLINK_CYCLE) < BLINK_ON;


  if (ledOn) {


    if (!answered[0]) {
      pattern |= (1 << targets[0]);
    }


    if (!answered[1]) {
      pattern |= (1 << targets[1]);
    }
  }


  showLEDs(pattern);
}


// ==========================================
// FINISH ROUND
// ==========================================


void finishRound(unsigned long now) {


  showLEDs(0);

  //logRound();


  gameState = ROUND_GAP;


  stateStart = now;


  Serial.println(F("ROUND FINISHED"));


  Serial.print(F("P1 SCORE: "));
  Serial.println(scores[0]);


  Serial.print(F("P2 SCORE: "));
  Serial.println(scores[1]);
}


// ==========================================
// FINISH MATCH
// ==========================================


void finishGame() {

  gameState = GAME_OVER;

  Serial.println(F("MATCH FINISHED!"));

  if (scores[0] > scores[1]) {

    showLEDs(0b00001111);

    printLine(0, "MATCH FINISHED");
    printLine(1, "PLAYER 1 WINS!");
    printLine(2, "ORANGE LED");
    printLine(3, "RESET TO PLAY");

    Serial.println(F("PLAYER 1 WINS!"));
  }

  else if (scores[1] > scores[0]) {

    showLEDs(0b11110000);

    printLine(0, "MATCH FINISHED");
    printLine(1, "PLAYER 2 WINS!");
    printLine(2, "YELLOW LED");
    printLine(3, "RESET TO PLAY");

    Serial.println(F("PLAYER 2 WINS!"));
  }

  else {

    showLEDs(0b11111111);

    printLine(0, "MATCH FINISHED");
    printLine(1, "MATCH DRAW!");
    printLine(2, "BOTH LED GROUPS");
    printLine(3, "RESET TO PLAY");

    Serial.println(F("MATCH DRAW!"));
  }

  // SD logging temporarily disabled.
  // logMatch();

  beep(500);
}




void showWinnerLEDs() {

  if (scores[0] > scores[1]) {

    // Player 1 wins: Q0-Q3
    showLEDs(0b00001111);

  }

  else if (scores[1] > scores[0]) {

    // Player 2 wins: Q4-Q7
    showLEDs(0b11110000);

  }

  else {

    // Draw: alternate both players
    for (byte i = 0; i < 5; i++) {

      showLEDs(0b00001111);
      delay(400);

      showLEDs(0b11110000);
      delay(400);

    }

  }
}

int freeRam() {
  extern int __heap_start;
  extern int *__brkval;

  int v;

  return (int)&v -
         (__brkval == 0
          ? (int)&__heap_start
          : (int)__brkval);
}

// ==========================================
// SETUP
// ==========================================



void setup() {

  Serial.begin(9600);

  // LED driver
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  showLEDs(0);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Buttons
  for (byte i = 0; i < 8; i++) {

    pinMode(buttonPins[i], INPUT_PULLUP);

    lastRaw[i] = digitalRead(buttonPins[i]);
    stableState[i] = lastRaw[i];

    lastChange[i] = millis();
  }

  // LCD
  lcd.init();
  lcd.backlight();

  printLine(0, "  REFLEX ARENA");
  printLine(1, "   EASY MODE");
  printLine(2, "   2 PLAYERS");
  printLine(3, "   GET READY!");

  // SD CARD INITIALIZATION
  Serial.println("STARTING SD CARD");

  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  SPI.begin();
  delay(500);

  Serial.print(F("FREE RAM BEFORE SD: "));
  Serial.println(freeRam());

  sdReady = SD.begin(SD_CS);

  Serial.print(F("FREE RAM AFTER SD: "));
  Serial.println(freeRam());

  Serial.print(F("SD STATUS: "));
  Serial.println(sdReady);

  if (sdReady) {
    Serial.println(F("SD CARD READY"));
  }
  else {
    Serial.println(F("SD CARD ERROR - GAME WILL CONTINUE"));
  }

  // Random number generator
  randomSeed(micros());

  Serial.println();
  Serial.println("REFLEX ARENA STARTED");
  Serial.println("EASY MODE");
  Serial.println("10 ROUNDS");

  stateStart = millis();

  gameState = INTRO;
}



// ==========================================
// MAIN LOOP
// ==========================================


void loop() {


  unsigned long now = millis();


  // Continuously scan buttons.
  scanButtons(now);


  // Update buzzer without blocking gameplay.
  updateBuzzer(now);


  // Game state machine.
  switch (gameState) {


    case INTRO:


      if (now - stateStart >= 2500) {
        matchID = now;
        startRound(now);
      }


      break;


    case WAITING:


      if (now - stateStart >= waitDuration) {


        gameState = ACTIVE;


        activeStart = now;


        showLEDs(0);


        Serial.println(F("TARGETS ACTIVE!"));
      }


      break;


    case ACTIVE: {


      unsigned long elapsed = now - activeStart;


      updateGameLEDs(now);


      // End after 10 blink cycles or when both players respond.
      if (elapsed >= TOTAL_BLINKS * BLINK_CYCLE ||
          (answered[0] && answered[1])) {


        finishRound(now);
      }


      break;
    }


    case ROUND_GAP:


      if (now - stateStart >= 1200) {


        Serial.println();
        Serial.println("ROUND GAP COMPLETE");


        if (roundNumber >= TOTAL_ROUNDS) {


          Serial.println("ALL 10 ROUNDS COMPLETED");
          finishGame();


        }
        else {


          Serial.print("STARTING ROUND ");
          Serial.println(roundNumber + 1);


          startRound(now);
        }
      }


      break;


    case GAME_OVER:


      //showLEDs(0);


      break;
  }


  // Refresh LCD.
  updateDisplay(now);
}



