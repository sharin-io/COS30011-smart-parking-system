/**
 * @file smart_parking_uno.ino
 * @brief Physical Sensing & Actuation Firmware for 6-Spot Smart Parking System
 * @version 1.0.0
 * @date 2026-05-17
 * @author Shin Thant Thi Ri
 * * @hardware Arduino Uno R3, 2x 74HC595 Shift Registers, 1x 20x4 I2C LCD, 2x MFRC522 RFID Modules, 6x LDRs, 1x MQ-135 Gas Sensor, 2x SG90 Servos
 * * @description Manages physical hardware layers, samples 6 analog parking slots via non-blocking milli-timers, handles SPI dual-RFID handshakes,and shifts 16-bit binary streams to drive 12 discrete state LEDs. Acts as a pure execution client responding to Edge Server commands.
 * * @note Adheres strictly to non-blocking asynchronous state machines. Zero delay() loops.
 */

// --- HARDWARE PIN CONFIGURATION ---
#define PIN_SR_DATA      4   // Pin 14 on 74HC595 (SER)
#define PIN_SR_LATCH     5   // Pin 12 on 74HC595 (RCLK)
#define PIN_SR_CLOCK     6   // Pin 11 on 74HC595 (SRCLK)
#define PIN_SERVO_ENTRY  7   // PWM control for Entrance Barrier Gate
#define PIN_SERVO_EXIT   8   // PWM control for Exit Barrier Gate

void setup() {
  // Initialize hardware interfaces and non-blocking timers.
}

void loop() {
  // Main asynchronous state machine.
}
