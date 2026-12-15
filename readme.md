# led-matrix

**Minimal code for working with a single\* MAX7219 8x8 LED matrix module, without using any libraries.**

by Miguel Duarte de Barros ([miglito](https://github.com/miglitopictures))

<sub>\* no support for daisy-chained modules yet</sub>

---

## Why?

I recently started learning electronics and embedded programming, just to relax a little bit after my third semester finals.
A hobby that keeps programming fun after 4 months of AI-focused Spring Boot Java programming.

## References

- [MAX7219 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max7219-max7221.pdf)
- [8x8 matrix module docs](https://components101.com/sites/default/files/component_datasheet/max7219-8x8-led-matrix-module-datasheet.pdf) (the diagram on page 6 helped a lot)
- [`shiftOut()` function docs](https://docs.arduino.cc/language-reference/en/functions/advanced-io/shiftOut/)
- [Build an Arduino EEPROM programmer](https://www.youtube.com/watch?v=K88pgWhEb1M), by Ben Eater: great for understanding shift registers (specifically the SN74HC595 that came with my electronics fun kit!), and it totally helped with understanding the serial communication of the MAX7219
- [SN74HC595 8-bit shift register datasheet](https://www.ti.com/lit/ds/symlink/sn74hc595.pdf)

## Inspiration and recommendation

I was inspired by, and highly recommend, [**LedControl**](https://github.com/wayoda/LedControl) by Eberhard Fahle. I used it before trying to write my own code for controlling the MAX7219, and it's great!

It is WAAAYYY better than what you see here. You should totally use it.

Its basic `setRow`, `setCol` and `setLed` API inspired my implementation and worked great for my tests!

---

*Made for fun and education.*