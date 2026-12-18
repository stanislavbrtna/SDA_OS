/*
Copyright (c) 2018 Stanislav Brtna

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef SDA_MISC_H
#define SDA_MISC_H
#include "../SDA_OS.h"

uint8_t sda_get_keyboard_key_flag(); //returns 1 when key is ready, key is stored in global struct
uint16_t sda_get_uptime();
uint8_t sda_get_time_update_flag();
void sda_set_time_update_flag();

void sda_keyboard_show();
void sda_keyboard_hide();

void set_sda_counter(uint16_t val);
uint16_t get_sda_counter();

void gr2_error_callback(uint8_t *str, gr2context * c);

void sda_clr_button_ev();

gr2EventType sda_wrap_get_button(uint8_t num);
void sda_wrap_clear_button(uint8_t num);
void sda_store_buttons();

void sda_draw_overlay_shadow(
  int16_t overlayX1,
  int16_t overlayY1,
  int16_t overlayX2,
  int16_t overlayY2,
  gr2context *c
);

void sda_set_time(
  uint16_t year,
  uint8_t  day,
  uint8_t  wkday,
  uint8_t  month,
  uint8_t  hour,
  uint8_t  min,
  uint8_t  sec
);

void sda_check_fs();

void sda_set_landscape(uint8_t val);
void sda_set_init_struct_defaults();

void sda_precache();

void sda_set_device_lock(uint8_t locked);

uint32_t sda_get_log_volume(uint16_t vol);

void sda_set_volume(uint16_t vol, sdaPCMOutputType out);
void sda_set_volume_notif(uint16_t vol, sdaPCMOutputType out);
uint16_t sda_get_volume();
uint16_t sda_get_volume_notif();
void sda_set_pcm_output_type(sdaPCMOutputType t);
void sda_apply_media_volume(sdaPCMOutputType t, uint8_t mediaType);
#endif
