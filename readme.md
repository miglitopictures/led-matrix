**minimal code for working with a single MAX7219 8x8 LED Matrix Module without the use of libraries.**
- by miguel duarte de barros (miglito)

## why?
/*
  I recently started learning electronics and embedded programming, just to relax a little bit after my third semester finals.
  A hobby that keeps programming fun after 4 months of AI-focused Spring Boot Java programming.
*/

## reference
/*
https://www.analog.com/media/en/technical-documentation/data-sheets/max7219-max7221.pdf - datasheet for the MAX7219
https://components101.com/sites/default/files/component_datasheet/max7219-8x8-led-matrix-module-datasheet.pdf - 8x8 matrix module docs (diagram in pg.6 helped a lot)
https://docs.arduino.cc/language-reference/en/functions/advanced-io/shiftOut/ - shiftOut() function docs
https://www.youtube.com/watch?v=K88pgWhEb1M - Build an Arduino EEPROM programmer [by Ben Eater] (great for understanding shift registers (specifically the SN74HC595 that came with my electronics fun kit!) and it totally helped with understanding the serial communication of the MAX7219)
https://www.ti.com/lit/ds/symlink/sn74hc595.pdf - SN74HC595 8-Bit Shift Register docs
*/

## inspiration and recommendation
/*
I was inspired by and highly recommend LedControl.h (by Eberhard Fahle). I used it before trying to write my own code for controlling the MAX7219, and it's great!
It is WAAAYYY better than what you see here. You should totally use it -> https://github.com/wayoda/LedControl
The basic setCol, setRow and setLed API inspired my implementation and worked great for my tests!
*/

// made for fun and education