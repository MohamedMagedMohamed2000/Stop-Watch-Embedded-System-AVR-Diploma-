# Stop-Watch-Embedded-System-AVR-Diploma
# Digital Stopwatch Using ATmega32

## 📌 Project Overview

This project implements a **Digital Stopwatch System** using the ATmega32 microcontroller. The system uses Timer1 in CTC (Clear Timer on Compare Match) mode to measure elapsed time and displays it on six Common Anode 7-segment displays using multiplexing.

The stopwatch supports three main operations: Reset, Pause, and Resume, implemented using external hardware interrupts.

## 🛠️ Hardware Components

- ATmega32 Microcontroller
- Six Common Anode 7-Segment Displays
- 7447 BCD to 7-Segment Decoder
- NPN BJT Transistors
- Push Buttons
- Resistors
- 1 MHz Clock Frequency
- Power Supply

## ⚙️ System Configuration

### 1. Timer Configuration
- Timer1 configured in CTC mode.
- MCU operating frequency: 1 MHz.
- Timer1 used to generate periodic interrupts for stopwatch timekeeping.

### 2. 7-Segment Display Configuration
- Six Common Anode 7-segment displays.
- Multiplexing technique used to control all six displays.
- One 7447 decoder shared between all displays.
- NPN transistors used to enable and disable individual displays.

### 3. Microcontroller Pin Configuration

| MCU Port | Function |
|---|---|
| PORTC (First 4 Pins) | 7447 BCD inputs |
| PORTA (First 6 Pins) | 7-Segment Display Enable Control |

### 4. External Interrupts

| Interrupt | Trigger Edge | Function |
|---|---|---|
| INT0 | Falling Edge | Reset Stopwatch |
| INT1 | Rising Edge | Pause Stopwatch |
| INT2 | Falling Edge | Resume Stopwatch |

**Button Configuration:**
- INT0: Internal Pull-up resistor.
- INT1: External Pull-down resistor.
- INT2: Internal Pull-up resistor.

## 🔄 System Operation

1. The stopwatch starts counting automatically when power is supplied to the microcontroller.
2. Timer1 generates periodic interrupts to maintain accurate timekeeping.
3. The elapsed time is displayed using six multiplexed 7-segment displays.
4. INT0 resets the stopwatch time to zero.
5. INT1 pauses the stopwatch.
6. INT2 resumes counting from the paused time.

## 🔌 Display Multiplexing

The multiplexing technique allows six 7-segment displays to share a single 7447 decoder.

Only one display is enabled at a time. The microcontroller rapidly switches between the six displays using NPN transistors.

Due to the persistence of vision, all six digits appear to be continuously illuminated.

## 🎯 Project Objectives

- Understand Timer1 operation and CTC mode in ATmega32.
- Implement external interrupts.
- Apply 7-segment display multiplexing.
- Interface a 7447 BCD decoder with a microcontroller.
- Develop a stopwatch with Reset, Pause, and Resume functionality.

## 📚 Reference

Project reference video:

https://youtu.be/emp-musYxII

---

**Project:** Mini Project 2 – Digital Stopwatch  
**Microcontroller:** ATmega32  
**Clock Frequency:** 1 MHz
