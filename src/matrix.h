#ifndef MATRIX_H
#define MATRIX_H

#include "Arduino.h"

struct Matrix {
  byte frame_buffer[8];
  uint8_t data_pin; 
  uint8_t clock_pin;
  uint8_t load_pin;
};

void clearFrame(Matrix *matrix);
void setFrame(byte frame[8], Matrix *matrix);
void setRow(int row, byte data, Matrix *matrix);
void setCol(int col, byte data, Matrix *matrix);
void setPixel(int col, int row, bool state, Matrix *matrix);
bool getPixel(int col, int row, Matrix *matrix);

#endif