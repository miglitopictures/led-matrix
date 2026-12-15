#include "matrix.h"
Matrix m;

byte smile[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

void setup() {
  // display initialization
  initMatrix(&m, 6, 2, 4);
  setIntensity(&m, 0x00);
  clearFrame(&m);

  // draw a smile
  setFrame(smile, &m);
}

void loop() { 
}