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

struct Matrix {
  byte frame_buffer[8];
  uint8_t data_pin; 
  uint8_t clock_pin;
  uint8_t load_pin;
};

void setRow(int row, byte data, Matrix *matrix) {

  // update framebuffer
  matrix->frame_buffer[row] = data;

  // update display
  shiftOut(matrix->data_pin, matrix->clock_pin, MSBFIRST, 1 + row);
  shiftOut(matrix->data_pin, matrix->clock_pin, MSBFIRST, data);

  digitalWrite(matrix->load_pin, HIGH);
  digitalWrite(matrix->load_pin, LOW);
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

byte smile[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B01111110
};

bool on;
int x, y;
int i;
int dir;

Matrix m;

void setup() {

  x = 0, y = 0, i = 0;
  on = true;
  dir = 1;


  for (int row = 0; row < 8; row++) {
    m.frame_buffer[row] = B00000000;
  }

  m.data_pin = 6;
  m.clock_pin = 2;
  m.load_pin = 4;

  // init_matrix
  pinMode(m.data_pin,  OUTPUT);
  pinMode(m.clock_pin, OUTPUT);
  pinMode(m.load_pin,  OUTPUT);

  digitalWrite(m.data_pin, LOW);
  digitalWrite(m.clock_pin, LOW);
  digitalWrite(m.load_pin, LOW);

  // shutdown register (1 = on | 0 = off)
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x0C);
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, B00000001);

  digitalWrite(m.load_pin, HIGH);
  digitalWrite(m.load_pin, LOW);

  // decode mode off
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x09);
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, B00000000);

  digitalWrite(m.load_pin, HIGH);
  digitalWrite(m.load_pin, LOW);

  // display test
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x0F);
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, B00000000);

  digitalWrite(m.load_pin, HIGH);
  digitalWrite(m.load_pin, LOW);

  // scan limit
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x0B);
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x07); //

  digitalWrite(m.load_pin, HIGH);
  digitalWrite(m.load_pin, LOW);

  // set intensity
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x0A);
  shiftOut(m.data_pin, m.clock_pin, MSBFIRST, 0x00); // 0xX0 - 0x0F (00 is min)

  digitalWrite(m.load_pin, HIGH);
  digitalWrite(m.load_pin, LOW);

  clearFrame(&m);
  setFrame(smile, &m);

  
}

void loop() {
  if (i >= 64) {
    i = 0;
    on = !on;
  }

  x = i % 8;
  y = i / 8;

  
  setPixel(x,y,on,&m);

  i += dir;

  delay(30);  
}
