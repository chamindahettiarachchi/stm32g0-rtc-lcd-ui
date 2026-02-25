# STM32G0 RTC LCD UI

## 📌 Overview
Modular firmware architecture for STM32G030C8T6.

This project demonstrates:
- RTC using external 32.768 kHz LSE crystal
- Button-driven time/date editing
- Field blinking during edit mode
- Modular architecture (App / Buttons / RTC_UI / Display)
- ST7567 graphical LCD interface
- Clean layered design

---

## 🧠 Architecture

main  
 └── App  
     ├── Buttons  
     ├── RTC_UI  
     └── Display  

---

## ⚙️ Hardware

- MCU: STM32G030C8T6
- RTC Clock: 32.768 kHz LSE crystal
- Display: ST7567 LCD
- Buttons: 5 push-buttons (active low with pull-up)
- Backup Battery for RTC

---

## ✨ Features

- Normal mode (time display)
- Edit mode (hour/min/date/month/year)
- Debounced button engine
- Blink engine for selected field
- Clean modular separation
- Ready for extension

---

## 🚀 Future Improvements

- Alarm support
- Long-press detection
- Settings storage in backup registers
- Low-power sleep mode
- Interrupt-driven button system

---

## 👨‍💻 Author

Chaminda Hettiarachchi  
Embedded Systems Developer
