#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- CONFIGURAZIONE DISPLAY ---
#define I2C_ADDR 0x27 
LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

// --- CONFIGURAZIONE HARDWARE ---
const int PIN_BTN_DOWN = 6;    // Pulsante per scorrere il menu
const int PIN_BTN_SELECT = 7;  // Pulsante per confermare / selezionare
const int PIN_BUZZER = 4;      // Uscita audio per l'App Musica

// Voci del Menu Principale (7 Elementi)
const int TOTAL_ITEMS = 7;
const char* menuItems[TOTAL_ITEMS] = {
  "1. Info Sistema",
  "2. Test RAM",
  "3. Tempo Utilizzo",
  "4. Gioco Riflessi",
  "5. Super Risparmio",
  "6. Easter Egg",
  "7. Musica"
};

int currentSelection = 0;
bool lastStateDown = HIGH;
bool lastStateSelect = HIGH;

void setup() {
  pinMode(PIN_BTN_DOWN, INPUT_PULLUP);
  pinMode(PIN_BTN_SELECT, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  
  Wire.begin(8, 9);
  lcd.init();          
  lcd.backlight();     
  
  lcd.setCursor(0, 0);
  lcd.print("   E-microOS    ");
  lcd.setCursor(0, 1);
  lcd.print("Avvio in corso...");
  delay(2000);
  
  updateMenuDisplay();
}

void loop() {
  int readingDown = digitalRead(PIN_BTN_DOWN);
  if (readingDown == LOW && lastStateDown == HIGH) {
    currentSelection = (currentSelection + 1) % TOTAL_ITEMS;
    updateMenuDisplay();
    delay(200);
  }
  lastStateDown = readingDown;

  int readingSelect = digitalRead(PIN_BTN_SELECT);
  if (readingSelect == LOW && lastStateSelect == HIGH) {
    executeAction(currentSelection);
    if (currentSelection != 4) {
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
    lcd.setCursor(0, 0);
    lcd.print("E-microOS v1.0");
    lcd.setCursor(0, 1);
    lcd.print("Dual-Core da 240 MHz ");
    delay(3000);
  } 
  else if (option == 1) {
    lcd.setCursor(0, 0);
    lcd.print("RAM Libera:");
    lcd.setCursor(0, 1);
    lcd.print(freeRam());
    lcd.print(" Bytes");
    delay(3000);
  } 
  else if (option == 2) {
    unsigned long totalSecs = millis() / 1000;
    unsigned long mins = totalSecs / 60;
    unsigned long secs = totalSecs % 60;
    
    lcd.setCursor(0, 0);
    lcd.print("Uptime Attivo:");
    lcd.setCursor(0, 1);
    lcd.print(mins);
    lcd.print("m ");
    lcd.print(secs);
    lcd.print("s");
    delay(3000);
  } 
  else if (option == 3) {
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
    lcd.clear();
    bool superMode = true;
    
    while (superMode) {
      unsigned long totalSecs = millis() / 1000;
      unsigned long mins = totalSecs / 60;
      unsigned long secs = totalSecs % 60;
      
      lcd.setCursor(0, 0);
      lcd.print("SUPER RISPARMIO");
      lcd.setCursor(0, 1);
      lcd.print("Tempo: ");
      if(mins < 10) lcd.print("0");
      lcd.print(mins);
      lcd.print(":");
      if(secs < 10) lcd.print("0");
      lcd.print(secs);
      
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
  else if (option == 5) {
    String message = "   * BENVENUTO IN E-MICRO-OS! *   ";
    int loops = 0;
    
    while (loops < 2) {
      for (int i = 0; i <= message.length() - 16; i++) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("EASTER EGG MODE");
        lcd.setCursor(0, 1);
        lcd.print(message.substring(i, i + 16));
        delay(300);
      }
      loops++;
    }
    delay(1000);
  }
  else if (option == 6) {
    // 7. App Musica: Retro Medley (Super Mario + Pac-Man)
    lcd.setCursor(0, 0);
    lcd.print("App Musica");
    lcd.setCursor(0, 1);
    lcd.print("Super Mario...");
    playSuperMario();
    
    delay(500);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("App Musica");
    lcd.setCursor(0, 1);
    lcd.print("Pac-Man Intro...");
    playPacMan();
    
    delay(1500);
  }
}

// Funzione per suonare Super Mario Theme (principale)
void playSuperMario() {
  int notes[] = {660, 660, 660, 510, 660, 770, 380, 510, 380, 320, 440, 480, 450, 430, 380, 660, 760, 880, 690, 770, 660, 510, 580, 480};
  int durations[] = {120, 120, 240, 120, 240, 480, 480, 240, 240, 240, 240, 240, 240, 120, 240, 120, 120, 240, 120, 240, 120, 120, 120, 120};
  
  for (int i = 0; i < 24; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay(durations[i] * 1.3); // Ritmo leggermente staccato
  }
  noTone(PIN_BUZZER);
}

// Funzione per suonare la intro di Pac-Man
void playPacMan() {
  int notes[] = {988, 988, 988, 659, 784, 659, 523, 784, 659};
  int durations[] = {100, 100, 100, 100, 150, 100, 100, 150, 300};
  
  for (int i = 0; i < 9; i++) {
    tone(PIN_BUZZER, notes[i], durations[i]);
    delay(durations[i] * 1.3);
  }
  noTone(PIN_BUZZER);
}
// DOPO (da mettere al posto)
int freeRam() {
  return (int) ESP.getFreeHeap();
}
