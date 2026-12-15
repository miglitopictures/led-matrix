// minimal code for working with a single* MAX7219 8x8 LED Matrix Module without the use of libraries.
// by miguel duarte de barros (miglito)

// why?
/*
  I recently started learning eletronics and embedded programming, just to relax a little bit after my third semester finals.
  A hobby that keeps programming fun after 4 months of AI-focused Spring Boot Java programming.
*/

// reference
/*
https://www.analog.com/media/en/technical-documentation/data-sheets/max7219-max7221.pdf - datasheet for the MAX7219
https://components101.com/sites/default/files/component_datasheet/max7219-8x8-led-matrix-module-datasheet.pdf - 8x8 matrix module docs (diagram in pg.6 helped a lot)
https://docs.arduino.cc/language-reference/en/functions/advanced-io/shiftOut/ - shiftOut() function docs
https://www.youtube.com/watch?v=K88pgWhEb1M - Build an Arduino EEPROM programmer [by Ben Eater] (great for understanding a shift registers (specifically the SN74HC595 that came with my eletronics fun kit!) and it totally helped with understanting the serial communication of the MAX7219)
https://www.ti.com/lit/ds/symlink/sn74hc595.pdf - SN74HC595 8-Bit Shift Register docs
*/

// inspiration and recommendation
/*
I was inspired by and highly recommend LedControl.h (by Eberhard Fahle). I used it before trying to write my own code for controlling the MAX7219, and ts great!
It is WAAAYYY better than what you see here. You should totally use it -> https://github.com/wayoda/LedControl
The basic setCol, setRow and setLed API inspired my implementation andworked great for my tests!
*/

// made for fun and education

#include <Arduino.h>
#include "matrix.h"

// pulses the LOAD pin, latching the last 16 bits (8-bit address + 8-bit data) clocked into the shift register onto the addressed register.
void loadData(Matrix *matrix) {
  digitalWrite(matrix->load_pin, HIGH);
  digitalWrite(matrix->load_pin, LOW);
}

// shitfs 16 bits of `data` to a specified register
void shiftData(Matrix *matrix, byte address, byte data) {
  shiftOut(matrix->data_pin, matrix->clock_pin, MSBFIRST, address);
  shiftOut(matrix->data_pin, matrix->clock_pin, MSBFIRST, data);
  loadData(matrix);
}

void setShutdownMode(Matrix *matrix, bool on) { 
  shiftData(matrix, 0x0C, (byte) !on); // i'm inverting the 'on' bool to match expectd data. (0 == shutdown mode | 1 == normal operation)
}

// sets the code B decode mode (seven segment display BCD functionality) for the specified digits (0 - 7) in the 'register' byte.
// NOTE(mig): This function must be revised once I get a MAX7219-powered seven segment display test it with. For now we only use "No-Decode" for all digits.
/* examples:
    No decode for digits 7–0     == B00000000
    Code B decode for digit 0    == B00000001
    Code B decode for digits 3–0 == B00001111
    Code B decode for digits 7–0 == B11111111
*/
void setDecodeMode(Matrix *matrix, byte digits) {
  shiftData(matrix, 0x09, digits);
}

void setDisplayTestMode(Matrix *matrix, bool on) { 
  shiftData(matrix, 0x0F, (byte) on);
}

void setScanLimit(Matrix *matrix, byte scan_limit) { 
  shiftData(matrix, 0x0B, scan_limit);
}

void setIntensity(Matrix *matrix, byte intensity) {
  shiftData(matrix, 0x0A, intensity); // 0xX0 - 0x0F (00 is min)
}

void initMatrix(Matrix *matrix, uint8_t data_pin, uint8_t clock_pin, uint8_t load_pin) {

  for (int row = 0; row < 8; row++) {
    matrix->frame_buffer[row] = B00000000;
  }

  matrix->data_pin = data_pin;
  matrix->clock_pin = clock_pin;
  matrix->load_pin = load_pin;

  pinMode(matrix->data_pin,  OUTPUT);
  pinMode(matrix->clock_pin, OUTPUT);
  pinMode(matrix->load_pin,  OUTPUT);

  digitalWrite(matrix->data_pin, LOW);
  digitalWrite(matrix->clock_pin, LOW);
  digitalWrite(matrix->load_pin, LOW);

  setShutdownMode(matrix, false);
  setDecodeMode(matrix, B00000000);
  setDisplayTestMode(matrix, false);
  setScanLimit(matrix, 0x07);
}

void setRow(int row, byte data, Matrix *matrix) {
  // update framebuffer
  matrix->frame_buffer[row] = data;
  // update display
  shiftData(matrix, 1 + row, data);
}

void clearFrame(Matrix *matrix) {
  for (int row = 0; row < 8; row++) {
    setRow(row, 0, matrix);
  }
}

void setFrame(byte frame[8], Matrix *matrix) {
  for (int row = 0; row < 8; row++) {
    setRow(row, frame[row], matrix);
  }
}

void setCol(int col, byte data, Matrix *matrix) {

  int col_mask = 1 << (7 - col); // 0100 0000 // col = 1

  for (int row = 0; row < 8; row++) {
    byte c_data = data >> col;
    setRow(row, (c_data & col_mask) | (matrix->frame_buffer[row] & ~col_mask), matrix);
    data = data << 1;
  }
}

void setPixel(int col, int row, bool state, Matrix *matrix) {
  int col_mask = 1 << (7 - col); // 0100 0000 // col = 1

  int data = state << (7 - col); // 0100 0000 // col = 1

  setRow(row, data | (matrix->frame_buffer[row] & ~col_mask), matrix);
}

bool getPixel(int col, int row, Matrix *matrix) {
  return matrix->frame_buffer[row] & (1 << (7 - col));
}