#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- CONFIGURAZIONE DISPLAY ---
#define I2C_ADDR 0x27 
LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

// --- CONFIGURAZIONE HARDWARE ---
const int PIN_BTN_DOWN = 6;    // Pulsante per scorrere menu / cambiare pagine / cambiare brano
const int PIN_BTN_SELECT = 7;  // Pulsante per confermare / selezionare / saltare / uscire
const int PIN_BUZZER = 4;      // Uscita audio per l'App Musica

// Voci del Menu Principale (8 Elementi - v2.0 Dino Edition)
const int TOTAL_ITEMS = 8;
const char* menuItems[TOTAL_ITEMS] = {
  "1. Info Sistema",
  "2. Specifiche",
  "3. Tempo Utilizzo",
  "4. Gioco Riflessi",
  "5. Dino Jump",
  "6. Super Risparmio",
  "7. Easter Egg Dino",
  "8. Musica"
};

int currentSelection = 0;
bool lastStateDown = HIGH;
bool lastStateSelect = HIGH;

// Caratteri personalizzati (Dinosauro e Cactus)
byte dinoChar[8] = {
  B01111,
  B01111,
  B01100,
  B11111,
  B11100,
  B11111,
  B01010,
  B01010
};

byte cactoChar[8] = {
  B00100,
  B00101,
  B10101,
  B10111,
  B11100,
  B00100,
  B00100,
  B00100
};

void setup() {
  pinMode(PIN_BTN_DOWN, INPUT_PULLUP);
  pinMode(PIN_BTN_SELECT, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  
  Wire.begin(8, 9);
  lcd.init();          
  lcd.backlight();     
  
  // Registra i caratteri personalizzati
  lcd.createChar(0, dinoChar);
  lcd.createChar(1, cactoChar);
  
  // Schermata di avvio v2.0 Dino Edition
  lcd.setCursor(0, 0);
  lcd.print(" E-microOS v2.0 ");
  lcd.setCursor(0, 1);
  lcd.print("  Dino Edition  ");
  delay(2500);
  
  updateMenuDisplay();
}

void loop() {
  // Gestione pulsante Scorrimento (Pin 5)
  int readingDown = digitalRead(PIN_BTN_DOWN);
  if (readingDown == LOW && lastStateDown == HIGH) {
    currentSelection = (currentSelection + 1) % TOTAL_ITEMS;
    updateMenuDisplay();
    delay(200);
  }
  lastStateDown = readingDown;

  // Gestione pulsante Seleziona (Pin 7)
  int readingSelect = digitalRead(PIN_BTN_SELECT);
  if (readingSelect == LOW && lastStateSelect == HIGH) {
    executeAction(currentSelection);
    if (currentSelection != 5) { // Se non siamo nel Super Risparmio, aggiorna il menu
      updateMenuDisplay();
    }
    delay(300);
  }
  lastStateSelect = readingSelect;
}

void updateMenuDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(">");
  lcd.print(menuItems[currentSelection]);
  
  int nextItem = (currentSelection + 1) % TOTAL_ITEMS;
  lcd.setCursor(1, 1);
  lcd.print(menuItems[nextItem]);
}

void executeAction(int option) {
  lcd.clear();
  
  if (option == 0) {
    // 1. Info Sistema
    const char* infoPages[] = {
      "OS: E-microOS v2",
      "Dev: ESP32-S3-WROOM N16R8 CAM",
      "Novita: App nuove",
      "Jukebox & Animaz.",
      "Premi Select esci"
    };
    showPaginatedText("--- INFO OS ---", infoPages, 5);
  } 
  else if (option == 1) {
    // 2. Specifiche Hardware
    const char* specPages[] = {
      "CPU: Dual-Core da 240 MHz ",
      "RAM: 8 MB",
      "Flash: 16 MB",
      "Display: I2C 16x2",
      "Audio: Buzzer Pin 9"
    };
    showPaginatedText("--- SPECIFICHE ---", specPages, 5);
  } 
  else if (option == 2) {
    // 3. Tempo di Utilizzo (Uptime)
    unsigned long totalSecs = millis() / 1000;
    unsigned long mins = totalSecs / 60;
    unsigned long secs = totalSecs % 60;
    
    lcd.setCursor(0, 0);
    lcd.print("Tempo Utilizzo:");
    lcd.setCursor(0, 1);
    lcd.print(mins);
    lcd.print(" min e ");
    lcd.print(secs);
    lcd.print(" sec");
    delay(3000);
  } 
  else if (option == 3) {
    // 4. Gioco Riflessi
    lcd.setCursor(0, 0);
    lcd.print("Pronto... Attendi");
    delay(random(2000, 4000));
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PREMI ORA! (Pin7)");
    unsigned long startTime = millis();
    
    bool pressed = false;
    while (millis() - startTime < 3000) {
      if (digitalRead(PIN_BTN_SELECT) == LOW) {
        unsigned long reactionTime = millis() - startTime;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Tempo: ");
        lcd.print(reactionTime);
        lcd.print("ms");
        pressed = true;
        delay(3000);
        break;
      }
    }
    if (!pressed) {
      lcd.clear();
      lcd.print("Tempo scaduto!");
      delay(2000);
    }
  } 
  else if (option == 4) {
    // 5. Dino Jump Mini-Game
    playDinoJump();
  }
  else if (option == 5) {
    // 6. Super Risparmio Energetico
    lcd.clear();
    bool superMode = true;
    
    while (superMode) {
      unsigned long totalSecs = millis() / 1000;
      unsigned long mins = totalSecs / 60;
      unsigned long secs = totalSecs % 60;
      
      lcd.setCursor(0, 0);
      lcd.print("SUPER RISPARMIO");
      lcd.setCursor(0, 1);
      lcd.print("T:");
      lcd.print(mins);
      lcd.print("m ");
      lcd.print(secs);
      lcd.print("s ");
      lcd.write(byte(0));
      
      if (digitalRead(PIN_BTN_SELECT) == LOW) {
        delay(50);
        unsigned long pressTime = millis();
        bool secondPress = false;
        
        while (millis() - pressTime < 400) {
          if (digitalRead(PIN_BTN_SELECT) == LOW) {
            secondPress = true;
            break;
          }
        }
        
        if (secondPress) {
          superMode = false;
          lcd.clear();
          lcd.print("Risveglio OS...");
          delay(1000);
        } else {
          while(digitalRead(PIN_BTN_SELECT) == LOW);
        }
      }
      delay(200);
    }
  }
  else if (option == 6) {
    // 7. Easter Egg Dino corretto (Testo in basso, Dino salta sopra e cammina)
    playEasterEggDino();
  }
  else if (option == 7) {
    // 8. Jukebox Musica aggiornato
    playJukebox();
  }
}

// --- FUNZIONE PER LETTURA TESTI A PAGINE ---
void showPaginatedText(const char* title, const char* pages[], int totalPages) {
  while (digitalRead(PIN_BTN_SELECT) == LOW || digitalRead(PIN_BTN_DOWN) == LOW) { delay(50); }
  delay(200);

  int page = 0;
  bool viewing = true;
  bool lastStateDownPage = HIGH;
  bool lastStateSelectPage = HIGH;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(title);
  lcd.setCursor(0, 1);
  lcd.print(pages[page]);

  while (viewing) {
    int readingDown = digitalRead(PIN_BTN_DOWN);
    if (readingDown == LOW && lastStateDownPage == HIGH) {
      page = (page + 1) % totalPages;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(title);
      lcd.setCursor(0, 1);
      lcd.print(pages[page]);
      delay(250);
    }
    lastStateDownPage = readingDown;

    int readingSelect = digitalRead(PIN_BTN_SELECT);
    if (readingSelect == LOW && lastStateSelectPage == HIGH) {
      viewing = false;
      delay(250);
    }
    lastStateSelectPage = readingSelect;
    
    delay(50);
  }
}

// --- MINI-GIOCO: DINO JUMP ---
void playDinoJump() {
  while (digitalRead(PIN_BTN_SELECT) == LOW) { delay(50); }
  delay(200);

  int dinoPos = 1; 
  int obstaclePos = 15;
  int score = 0;
  bool gameOver = false;

  while (!gameOver) {
    lcd.clear();
    
    if (digitalRead(PIN_BTN_SELECT) == LOW && dinoPos == 1) {
      dinoPos = 0;
    }

    lcd.setCursor(obstaclePos, 1);
    if (obstaclePos >= 0 && obstaclePos < 16) {
      lcd.write(byte(1)); 
    }

    lcd.setCursor(1, dinoPos);
    lcd.write(byte(0)); 

    if (obstaclePos == 1 && dinoPos == 1) {
      gameOver = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("GAME OVER!");
      lcd.setCursor(0, 1);
      lcd.print("Score: ");
      lcd.print(score);
      delay(2500);
      break;
    }

    obstaclePos--;
    if (obstaclePos < 0) {
      obstaclePos = 15;
      score++;
      if (dinoPos == 0) dinoPos = 1; 
    }

    delay(300);
  }
}

// --- EASTER EGG DINOSAURO CORRETTO ---
void playEasterEggDino() {
  while (digitalRead(PIN_BTN_SELECT) == LOW) { delay(50); }
  delay(200);

  lcd.clear();
  // Il nome resta fisso in basso (a terra)
  lcd.setCursor(0, 1);
  lcd.print("microOS Dino Edit");

  // Il dinosauro cammina, salta sopra la scritta (riga 0) e poi riscende
  for (int pos = 0; pos < 16; pos++) {
    lcd.setCursor(0, 0);
    lcd.print("                "); // Pulisce riga superiore
    
    int row = 1; // A terra
    if (pos >= 2 && pos <= 13) {
      row = 0; // Salta sopra la scritta
    }

    lcd.setCursor(pos, row);
    lcd.write(byte(0));
    delay(220);
  }
  delay(1000);
}

// --- JUKEBOX MUSICA (Con Tetris e Nokia Tune) ---
void playJukebox() {
  while (digitalRead(PIN_BTN_SELECT) == LOW || digitalRead(PIN_BTN_DOWN) == LOW) { delay(50); }
  delay(200);

  int currentSong = 0;
  const int totalSongs = 4;
  const char* songNames[totalSongs] = {
    "1. Super Mario",
    "2. Pac-Man Intro",
    "3. Tetris Theme",
    "4. Nokia Tune"
  };

  bool selecting = true;
  bool lastDownJ = HIGH;
  bool lastSelectJ = HIGH;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scegli Brano:");
  lcd.setCursor(0, 1);
  lcd.print(songNames[currentSong]);

  while (selecting) {
    int rDown = digitalRead(PIN_BTN_DOWN);
    if (rDown == LOW && lastDownJ == HIGH) {
      currentSong = (currentSong + 1) % totalSongs;
      lcd.setCursor(0, 1);
      lcd.print("                ");
      lcd.setCursor(0, 1);
      lcd.print(songNames[currentSong]);
      delay(250);
    }
    lastDownJ = rDown;

    int rSel = digitalRead(PIN_BTN_SELECT);
    if (rSel == LOW && lastSelectJ == HIGH) {
      delay(250);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Riproduco...");
      lcd.setCursor(0, 1);
      lcd.print(songNames[currentSong]);
      
      if (currentSong == 0) playSuperMario();
      else if (currentSong == 1) playPacMan();
      else if (currentSong == 2) playTetris();
      else if (currentSong == 3) playNokia();
      
      selecting = false;
      break;
    }
    lastSelectJ = rSel;
    delay(50);
  }
  delay(1000);
}

// --- CANZONI COMPLETE E PULITE ---

void playSuperMario() {
  int notes[] = {660, 660, 660, 510, 660, 770, 380, 510, 380, 320, 440, 480, 450, 430, 380, 660, 760, 880, 690, 770, 660, 510, 580, 480};
  int durations[] = {120, 120, 240, 120, 240, 480, 480, 240, 240, 240, 240, 240, 240, 120, 240, 120, 120, 240, 120, 240, 120, 120, 120, 120};
  for (int i = 0; i < 24; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay(durations[i] * 1.3);
  }
  noTone(PIN_BUZZER);
}

void playPacMan() {
  int notes[] = {988, 988, 988, 659, 784, 659, 523, 784, 659, 523, 784, 659};
  int durations[] = {100, 100, 100, 100, 150, 100, 100, 150, 300, 100, 150, 300};
  for (int i = 0; i < 12; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay(durations[i] * 1.3);
  }
  noTone(PIN_BUZZER);
}

void playTetris() {
  int notes[] = {659, 494, 523, 587, 523, 494, 440, 440, 523, 659, 587, 523, 494, 523, 587, 659, 523, 440, 440};
  int durations[] = {250, 125, 125, 250, 125, 125, 250, 125, 125, 250, 125, 125, 250, 125, 125, 250, 250, 250, 250};
  for (int i = 0; i < 19; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay(durations[i] * 1.3);
  }
  noTone(PIN_BUZZER);
}

void playNokia() {
  int notes[] = {659, 587, 370, 415, 554, 493, 277, 330, 493, 440, 330};
  int durations[] = {150, 150, 300, 300, 150, 150, 300, 300, 150, 150, 400};
  for (int i = 0; i < 11; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay(durations[i] * 1.3);
  }
  noTone(PIN_BUZZER);
}

// DOPO (da mettere al posto)
int freeRam() {
  return (int) ESP.getFreeHeap();
}