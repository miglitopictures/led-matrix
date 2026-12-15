#include "matrix.h"

bool on;
int x, y;
int i;
int dir;

Matrix m;

void setup() {

  // display initialization
  initMatrix(&m, 6, 2, 4);
  setIntensity(&m, 0x00);
  clearFrame(&m);

  x = 0, y = 0, i = 0;
  on = true;
  dir = 1;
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