# E-microOS / ES-microOS

Un mini sistema operativo interattivo per schede Arduino, progettato per gestire display LCD 16x2, menu navigabili, minigiochi, risparmio energetico, Jukebox musicale e funzionalità avanzate (come i macro comandi USB HID e la matrice LED integrata su UNO R4).

---

## 📂 Panoramica delle Versioni

* **v0.5 (Tinkercad Edition):** Versione iniziale per simulazione, dotata di display LCD parallelo standard e 6 funzioni base[cite: 1].
* **v1.0 (Hardware Edition):** Passaggio al display LCD I2C (`0x27`), introduzione del buzzer passivo e dell'App Musica[cite: 2, 3, 4, 5].
* **v2.0 (Dino Edition):** Caratteri personalizzati (Dino e Cactus), testi a pagine, Jukebox a 4 brani e minigioco *Dino Jump*[cite: 6, 7, 8, 9].
* **v3.0 / ES-microOS (CPU, Stream & LED Edition):** 
  * *Nano / UNO:* Menu a 9 voci con i minigiochi "Ruota delle CPU" e "Indovina Temp CPU"[cite: 11, 13].
  * *Pro Micro (Stream Edition):* Funzionalità USB HID native per trasformare la scheda in un *Stream Deck* per PC[cite: 12].
  * *R4 WiFi (Beta LED Edition):* Sfrutta la matrice LED integrata 12x8 per icone personalizzabili in tempo reale[cite: 10].

---

## 🧩 Componenti Necessari

* 1x Scheda Arduino (UNO, Nano, Pro Micro o UNO R4 WiFi)[cite: 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13]
* 1x Display LCD 16x2 (con modulo I2C backpack integrato dalla v1.0 in poi)[cite: 1, 2, 10]
* 1x Buzzer passivo[cite: 2, 10]
* 2x Pulsanti tattili (Pushbutton)[cite: 1, 2, 10]
* Cavi di collegamento (Jumper wires) e breadboard

---

## 📦 Librerie Richieste

Installa queste librerie tramite il **Gestore Librerie** dell'IDE Arduino:
* **LiquidCrystal_I2C** (di Frank de Brabander) — *obbligatoria dalla v1.0 alla v3.0*[cite: 2, 10, 11, 12, 13]
* **Arduino_LED_Matrix** — *già inclusa nel pacchetto ufficiale per Arduino UNO R4, richiesta solo per la v3.0 R4*[cite: 10]

---

## ⚡ Schema dei Collegamenti Elettrici (v1.0 -> v3.0)

I pulsanti utilizzano la resistenza `INPUT_PULLUP` interna: collega un piedino del pulsante al pin digitale e l'altro direttamente a **GND**[cite: 2, 6, 10, 11, 12, 13].

| Componente | Pin Arduino (UNO / Nano) | Note |
| :--- | :--- | :--- |
| **Pulsante Giù / Scorri** | `Pin 5` | L'altro capo va a `GND`[cite: 2, 6, 10, 11, 12, 13] |
| **Pulsante Seleziona** | `Pin 7` | L'altro capo va a `GND` (Doppio clic per uscire dal Super Risparmio)[cite: 2, 6, 10, 11, 12, 13] |
| **Buzzer Passivo (+)** | `Pin 9` | Il terminale negativo (`-`) va a `GND`[cite: 2, 6, 10, 11, 12, 13] |
| **Display LCD I2C (SDA)** | `Pin A4` | VCC a `5V`, GND a `GND` (Indirizzo I2C: `0x27`)[cite: 2, 10] |
| **Display LCD I2C (SCL)** | `Pin A5` | VCC a `5V`, GND a `GND`[cite: 2, 10] |
