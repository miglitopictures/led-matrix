#include <Arduino.h>
#include "matrix.h"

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
