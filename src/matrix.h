#ifndef MATRIX_H
#define MATRIX_H

#include "Arduino.h"

struct Matrix {
  byte frame_buffer[8];
  uint8_t data_pin; 
  uint8_t clock_pin;
  uint8_t load_pin;
};

// pulses the LOAD pin, latching the last 16 bits (8-bit address + 8-bit data) clocked into the shift register onto the addressed register.
void loadData(Matrix *matrix);
// shitfs 16 bits of `data` to a specified register
void shiftData(Matrix *matrix, byte address, byte data);

void setDisplayTestMode(Matrix *matrix, bool on);
void setScanLimit(Matrix *matrix, byte scan_limit);
void setIntensity(Matrix *matrix, byte intensity); // 0x00 - 0x0F (00 is min)
void setShutdownMode(Matrix *matrix, bool on);
void setDecodeMode(Matrix *matrix, byte digits);

void initMatrix(Matrix *matrix, uint8_t data_pin, uint8_t clock_pin, uint8_t load_pin);

void clearFrame(Matrix *matrix);
void setFrame(byte frame[8], Matrix *matrix);
void setRow(int row, byte data, Matrix *matrix);
void setCol(int col, byte data, Matrix *matrix);
void setPixel(int col, int row, bool state, Matrix *matrix);
bool getPixel(int col, int row, Matrix *matrix);

#endif