#ifndef SDA_JPG_H
#define SDA_JPG_H
#include "../../SDA_OS.h"

uint8_t sda_draw_jpg(int16_t x, int16_t y, int16_t scale, uint8_t *filename);
uint16_t sda_jpg_get_wh(uint8_t *filename, uint16_t *w, uint16_t *h);

#endif