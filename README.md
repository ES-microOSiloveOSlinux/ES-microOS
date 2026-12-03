# E-microOS / ES-microOS

A mini interactive operating system for Arduino boards, designed to manage 16x2 LCD displays, navigable menus, minigames, power saving, a music jukebox, and advanced features (such as USB HID macro commands and the integrated LED matrix on the UNO R4).

---

## 📂 Version Overview

* **v0.5 (Tinkercad Edition):** Initial simulation version, equipped with a standard parallel LCD display and 6 basic functions.
* **v1.0 (Hardware Edition):** Transition to the I2C LCD display (`0x27`), introduction of the passive buzzer and the Music App.
* **v2.0 (Dino Edition):** Custom characters (Dino and Cactus), paginated text, a 4-track jukebox, and the *Dino Jump* minigame.
* **v3.0 / ES-microOS (CPU, Stream & LED Edition):** 
  * *Nano / UNO:* 9-item menu with the "CPU Wheel" and "Guess CPU Temp" minigames.
  * *Pro Micro (Stream Edition):* Native USB HID features to turn the board into a PC *Stream Deck*.
  * *R4 WiFi (Beta LED Edition):* Utilizes the integrated 12x8 LED matrix for real-time customizable icons.

---

## 🧩 Required Components

* 1x Arduino Board (UNO, Nano, Pro Micro, or UNO R4 WiFi)
* 1x 16x2 LCD Display (with integrated I2C backpack module from v1.0 onwards)
* 1x Passive buzzer
* 2x Tactile pushbuttons
* Jumper wires and breadboard

---

## 📦 Required Libraries

Install these libraries via the Arduino IDE **Library Manager**:
* **LiquidCrystal_I2C** (by Frank de Brabander) — *mandatory from v1.0 to v3.0*
* **Arduino_LED_Matrix** — *already included in the official package for Arduino UNO R4, required only for v3.0 R4*

---

## ⚡ Electrical Wiring Diagram (v1.0 -> v3.0)

The buttons use the internal `INPUT_PULLUP` resistor: connect one leg of the button to the digital pin and the other directly to **GND**.

| Component | Arduino Pin (UNO / Nano) | Notes |
| :--- | :--- | :--- |
| **Down / Scroll Button** | `Pin 5` | The other end goes to `GND` |
| **Select Button** | `Pin 7` | The other end goes to `GND` (Double-click to exit Super Power Saving) |
| **Passive Buzzer (+)** | `Pin 9` | The negative terminal (`-`) goes to `GND` |
| **I2C LCD Display (SDA)** | `Pin A4` | VCC to `5V`, GND to `GND` (I2C Address: `0x27`) |
| **I2C LCD Display (SCL)** | `Pin A5` | VCC to `5V`, 
GND to `GND` |
