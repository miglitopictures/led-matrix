/* snake game (wip) */
// by miglito

// Inspired by Daniel shiffman`s implementation in Basic
// for the Apple II (https://www.youtube.com/watch?v=7r83N3c2kPw).
#include "matrix.h"

#define UP 3
#define DOWN 4
#define LEFT 5
#define RIGHT 2

#define HEAD 0

struct Snake {
  int x[64], y[64];
  int size;
  int dx, dy;
};

struct Food {
  int x, y;
};

Matrix m;
Snake snake;
Food food;

int w = 8, h = 8;

void setup() {

  // display initialization
  initMatrix(&m, 12, 10, 11);
  setIntensity(&m, 0x00);
  clearFrame(&m);

  pinMode(UP, INPUT_PULLUP);
  pinMode(DOWN, INPUT_PULLUP);
  pinMode(LEFT, INPUT_PULLUP);
  pinMode(RIGHT, INPUT_PULLUP);

  snake.size = 1;

  snake.dx = 0;
  snake.dy = 0;

  snake.x[HEAD] = w / 2;
  snake.y[HEAD] = h / 2;

  food.x = 2;
  food.y = 2;
  
  setPixel(food.x,food.y,true,&m);
}

void loop() {
  /* Update */
  // get input
  if (digitalRead(UP) == LOW) { 
    snake.dx = 0; snake.dy = -1;
  }
  if (digitalRead(DOWN) == LOW) { 
    snake.dx = 0; snake.dy = 1;
  }

  if (digitalRead(LEFT) == LOW) { 
    snake.dx = -1; snake.dy = 0;
  }
  if (digitalRead(RIGHT) == LOW) { 
    snake.dx = 1; snake.dy = 0;
  }

  // save last tail piece position
  int last_x = snake.x[snake.size - 1];
  int last_y = snake.y[snake.size - 1];

  // move snake tail one foward
  for (int i = snake.size - 1; i > 0; i--) {
    snake.x[i] = snake.x[i - 1];
    snake.y[i] = snake.y[i - 1];
  }

  // update head position
  snake.x[HEAD] = snake.x[HEAD] + snake.dx;
  snake.y[HEAD] = snake.y[HEAD] + snake.dy;

  snake.x[HEAD] = snake.x[HEAD] < 0 ? w - 1 : (snake.x[HEAD] % w);
  snake.y[HEAD] = snake.y[HEAD] < 0 ? h - 1 : (snake.y[HEAD] % h);

  setPixel(last_x, last_y, false, &m);

  // check collision
  if (snake.x[HEAD] == food.x && snake.y[HEAD] == food.y) {
    snake.size += 1;
    snake.x[snake.size - 1] = last_x;
    snake.y[snake.size - 1] = last_y;
    setPixel(last_x, last_y, true, &m);

    food.x = random() % 8;
    food.y = random() % 8;
    setPixel(food.x,food.y,true,&m);
  }

  /* Draw */
  setPixel(snake.x[HEAD],snake.y[HEAD],true,&m);
  delay(180);  
}