# 🖥️ ES-microOS

<p align="center">
  <b>A lightweight, intuitive Micro-OS for Arduino & ESP32-S3 microcontrollers</b><br>
  16x2 I2C LCD • Mini-Games • 8-bit Audio • LED Matrix • Wi-Fi Web Controls
</p>

---

## 📖 Overview

**E-microOS** (and **ES-microOS**) is a collection of **16 custom firmware variants** designed to bring a clean, menu-driven micro-operating system experience to accessible microcontroller hardware. Whether you are testing a classic **16x2 I2C LCD** menu, playing built-in mini-games, triggering 8-bit buzzer sounds, lighting up an LED matrix, or exploring Wi-Fi web controls on supported boards, everything is organized for fast tinkering and easy flashing.

---

## 📸 Hardware & LCD Gallery

![E-microOS full hardware setup with 16x2 LCD, red LED matrix, breadboard, buzzer, and joystick](IMG_20261223_232409.jpg)
![E-microOS 16x2 I2C LCD menu screen](IMG_20261223_232444.jpg)
![E-microOS close-up of red LED matrix, microcontroller board, wiring, and LCD](IMG_20261223_232452.jpg)

---

## ✨ Key Features

- 🧭 **Interactive Menu System** — Browse system info, specs, and tools cleanly on a 16x2 I2C LCD screen.
- 🎮 **Built-in Mini-Games** — Play interactive character-display mini-games right on your desk setup.
- 🎵 **8-bit Buzzer Audio** — Beeps, alerts, and retro melodies through a piezo buzzer.
- 🔴 **LED Matrix Visuals** — Eye-catching matrix feedback and animations on supported setups.
- 🌐 **Wi-Fi & Web Features** — Extra capabilities on Wi-Fi-capable boards such as **ESP32-S3** and **Arduino UNO R4 WiFi**.
- 🧩 **16 Firmware Variants** — Organized sketches under `ino_output/` so you can pick the build that fits your hardware.

---

## 🛠️ Supported Hardware

| Board / Component | Role in Setup |
| :--- | :--- |
| **Arduino & ESP32-S3 Boards** | Microcontroller targets across the 16 firmware variants |
| **16x2 LCD (I2C)** | Main text interface (`SDA` / `SCL`, typically `0x27`) |
| **LED Matrix** | Visual status and matrix animations |
| **Joystick / Push Buttons** | Menu navigation and in-game controls |
| **Piezo Buzzer** | Sound effects and retro tones |

---

## 📂 Repository Structure

```text
├── ino_output/               # 16 firmware sketch folders (.ino)
├── IMG_20261223_232409.jpg   # Full setup overview
├── IMG_20261223_232444.jpg   # 16x2 LCD menu close-up
├── IMG_20261223_232452.jpg   # LED matrix and wiring close-up
├── README.md                 # Project documentation
└── LICENSE                   # MIT License
