/*
Copyright (c) 2021 Stanislav Brtna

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

#include "sda_system_overlays.h"

// power options overlay
uint16_t batt_overlay;
uint8_t batt_overlay_flag;
#include <math.h>

extern uint8_t overlayRedrawFlag;

static const uint8_t bl_icon[] = {
    0x02, // Format descriptor
    0x18, // img_width
    0x18, // img_height
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x30, 0xff, 0x0c,
    0xf0, 0xff, 0x0f, 0xe0, 0x8f, 0x07, 0xe0, 0x0f, 0x06, 0xf0, 0x0f, 0x0e, 0xf0, 0x0f, 0x0c,
    0xf0, 0x0f, 0x0c, 0xff, 0x0f, 0xfc, 0xff, 0x0f, 0xfc, 0xf0, 0x0f, 0x0c, 0xf0, 0x0f, 0x0c,
    0xf0, 0x0f, 0x0e, 0xe0, 0x0f, 0x06, 0xe0, 0x8f, 0x07, 0xf0, 0xff, 0x0f, 0x30, 0xff, 0x0c,
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00,
};

const uint8_t bl_auto[] = {
    0x02, // Format descriptor
    0x18, // img_width
    0x18, // img_height
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x30, 0xff, 0x0c,
    0xf0, 0xff, 0x0f, 0xe0, 0xff, 0x07, 0xe0, 0xe7, 0x07, 0xf0, 0xe3, 0x0f, 0xf0, 0xc3, 0x0f,
    0xf0, 0xc9, 0x0f, 0xff, 0x99, 0xff, 0xff, 0x99, 0xff, 0xf0, 0x80, 0x0f, 0xf0, 0x3c, 0x0f,
    0x70, 0x3e, 0x0f, 0x60, 0x7e, 0x06, 0xe0, 0xff, 0x07, 0xf0, 0xff, 0x0f, 0x30, 0xff, 0x0c,
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00,
};

// TBR??
uint8_t vol_up_icon[] = {
    0x02, // Format descriptor
    0x20, // img_width
    0x20, // img_height
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x80, 0x01, 0x02, 0x00, 0xc0, 0x01, 0x02,
    0x00, 0xe0, 0x01, 0x06, 0x00, 0xf0, 0x01, 0x06, 0x00, 0xf8, 0x11, 0x06, 0x00, 0xfc, 0x31, 0x0e,
    0xe0, 0xff, 0x21, 0x0e, 0xe0, 0xff, 0x21, 0x0e, 0xe0, 0xff, 0x21, 0x0e, 0xe0, 0xff, 0x21, 0x0e,
    0xe0, 0xff, 0x21, 0x0e, 0xe0, 0xff, 0x21, 0x0e, 0xe0, 0xff, 0x21, 0x0e, 0x00, 0xfc, 0x21, 0x06,
    0x00, 0xf8, 0x31, 0x06, 0x00, 0xf0, 0x11, 0x06, 0x00, 0xe0, 0x01, 0x06, 0x00, 0xc0, 0x01, 0x02,
    0x00, 0x80, 0x01, 0x02, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

uint8_t vol_sld_icon[] = {
    0x02, // Format descriptor
    0x15, // img_width
    0x16, // img_height
    0x00, 0x18, 0x00, 0x80, 0x03, 0x00, 0x78, 0x08, 0x80, 0x0f, 0x02, 0xf8, 0xc1, 0x80, 0x3f,
    0x18, 0xf8, 0x27, 0xf3, 0xff, 0x64, 0xfe, 0x9f, 0xcc, 0xff, 0x93, 0xf9, 0x7f, 0x32, 0xff,
    0x4f, 0xe6, 0xff, 0xc9, 0xfc, 0x3f, 0x19, 0xf8, 0x27, 0x03, 0xfe, 0x60, 0x80, 0x1f, 0x0c,
    0xe0, 0x83, 0x00, 0x78, 0x08, 0x00, 0x0e, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00,
};

uint8_t vol_mute_icon[] = {
  0x02, // Format descriptor
  0x15, // img_width
  0x16, // img_height
  0x01, 0x18, 0x60, 0x80, 0x03, 0x18, 0x78, 0x00, 
  0x86, 0x0f, 0x80, 0xf9, 0x01, 0xe0, 0x3f, 0x00, 
  0xf8, 0x07, 0x70, 0xfe, 0x00, 0x9e, 0x1f, 0xc0, 
  0xe7, 0x03, 0xf8, 0x79, 0x00, 0x7f, 0x0e, 0xe0, 
  0x9f, 0x01, 0xfc, 0x67, 0x00, 0xf8, 0x19, 0x00, 
  0x7e, 0x06, 0x80, 0x9f, 0x01, 0xe0, 0x63, 0x00, 
  0x78, 0x18, 0x00, 0x0e, 0x06, 0x80, 0x01, 0x00, 
  0x00, 0x00, 
};

uint8_t haptic_icon[] = {
    0x02, // Format descriptor
    0x23, // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0xff,
    0x07, 0x00, 0xe0, 0xff, 0x3f, 0x00, 0x00, 0xff, 0xff, 0x01, 0x00, 0x38, 0x00, 0x0e, 0x80, 0xc4,
    0x01, 0x70, 0x24, 0x26, 0x0e, 0x80, 0x23, 0xb3, 0x71, 0x00, 0x1c, 0x9b, 0x8e, 0x03, 0xe0, 0xb8,
    0x36, 0x1c, 0x00, 0x87, 0xbd, 0xe1, 0x00, 0x38, 0xec, 0x0d, 0x07, 0xc0, 0x61, 0x67, 0x38, 0x00,
    0x0e, 0x33, 0xc3, 0x01, 0x70, 0x98, 0x1b, 0x0e, 0x80, 0xc3, 0xde, 0x70, 0x00, 0x1c, 0xf6, 0x86,
    0x03, 0xe0, 0xb0, 0x75, 0x1c, 0x00, 0xc7, 0x65, 0xe3, 0x00, 0x38, 0x36, 0x1b, 0xff, 0xff, 0xb1,
    0xd0, 0xf8, 0xff, 0x8f, 0x04, 0xc0, 0xff, 0x7f, 0x00, 0x00, 0xce, 0x98, 0x03, 0x00, 0x70, 0xc6,
    0x1c, 0x00, 0x80, 0xff, 0xff, 0x00, 0x00, 0xfc, 0xff, 0x07, 0x00,
};

uint8_t perf_icon[] = {
    0x02, // Format descriptor
    0x1a, // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x63, 0x00, 0x60, 0x8c, 0x01, 0x80, 0x31, 0x06,
    0xe0, 0xff, 0xff, 0xc1, 0xff, 0xff, 0x0f, 0xff, 0xff, 0x3f, 0xfc, 0x87, 0xff, 0xfc, 0x07, 0xf8,
    0xff, 0x07, 0x80, 0x3f, 0x1f, 0x3f, 0x3e, 0x3c, 0xfe, 0xf1, 0xf0, 0xfc, 0xcf, 0xf3, 0xf1, 0x37,
    0xfe, 0xc7, 0xcf, 0xf8, 0xfc, 0x0f, 0xff, 0xf0, 0x1f, 0xfc, 0xc3, 0x7f, 0xf8, 0xcf, 0xff, 0xe1,
    0xff, 0xff, 0x87, 0xff, 0xf3, 0x3f, 0xff, 0xc3, 0xff, 0xff, 0x0f, 0xff, 0xff, 0x3f, 0xf8, 0xff,
    0x7f, 0x00, 0xc6, 0x18, 0x00, 0x18, 0x63, 0x00, 0x60, 0x8c, 0x01,
};

uint8_t batt_full_icon[] = {
    0x02, // Format descriptor
    0x0e, // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x80, 0x7f, 0xe0, 0x1f, 0xfe, 0xdf, 0xff, 0xff, 0xff, 0xff,
    0xff, 0x07, 0xf8, 0x00, 0x3e, 0x80, 0x1f, 0xe0, 0xff, 0xff, 0xff, 0x7f, 0x80,
    0x0f, 0xe0, 0x03, 0xf8, 0x01, 0xfe, 0xff, 0xff, 0xff, 0x07, 0xf8, 0x00, 0x3e,
    0x80, 0x1f, 0xe0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfb, 0x7f,
};

uint8_t batt_60_icon[] = {
    0x02, // Format descriptor
    0xe,  // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x80, 0x7f, 0xe0, 0x1f, 0xfe, 0xdf, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x7f, 0x80,
    0x0f, 0xe0, 0x03, 0xf8, 0x01, 0xfe, 0xff, 0xff, 0xff, 0x07, 0xf8, 0x00, 0x3e,
    0x80, 0x1f, 0xe0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfb, 0x7f,
};

uint8_t batt_30_icon[] = {
    0x02, // Format descriptor
    0xe,  // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x80, 0x7f, 0xe0, 0x1f, 0xfe, 0xdf, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x07, 0xf8, 0x00, 0x3e,
    0x80, 0x1f, 0xe0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfb, 0x7f,
};

uint8_t batt_0_icon[] = {
    0x02, // Format descriptor
    0xe,  // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x80, 0x7f, 0xe0, 0x1f, 0xfe, 0xdf, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x3f,
    0xc0, 0x1f, 0xe0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfb, 0x7f,
};

uint8_t phones_icon[] = {
    0x02, // Format descriptor
    0x18, // img_width
    0x16, // img_height
    0x00, 0x7c, 0x00, 0x80, 0xff, 0x01, 0xc0, 0x83, 0x07, 0xe0, 0x00, 0x0e, 0x70, 0x00,
    0x1c, 0x30, 0x00, 0x18, 0x18, 0x00, 0x30, 0x18, 0x00, 0x30, 0x18, 0x00, 0x30, 0x0c,
    0x00, 0x60, 0x0c, 0x00, 0x60, 0x0c, 0x00, 0x60, 0x0c, 0x00, 0x60, 0x3c, 0x00, 0x78,
    0x7e, 0x00, 0xfc, 0xfe, 0x00, 0xfe, 0xfe, 0x00, 0xfe, 0xfe, 0x00, 0xfe, 0xfe, 0x00,
    0xfe, 0xfe, 0x00, 0xfe, 0x7e, 0x00, 0xfc, 0x3c, 0x00, 0x78,
};

uint8_t pwr_icon[] = {
    0x02, // Format descriptor
    0x18, // img_width
    0x18, // img_height
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00,
    0x60, 0x18, 0x06, 0xe0, 0x18, 0x07, 0x70, 0x18, 0x0e, 0x38, 0x18, 0x0c, 0x38, 0x18, 0x1c,
    0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00, 0x18, 0x38, 0x00, 0x1c,
    0x38, 0x00, 0x1c, 0x70, 0x00, 0x0e, 0xe0, 0x00, 0x07, 0xe0, 0xc3, 0x07, 0x80, 0xff, 0x01,
    0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

static uint16_t ovrY2;

void sda_batt_overlay_init() {
  if (batt_overlay_flag == 0) {
    destroyOverlay();
    ovrY2 = batt_overlay_handle(1) + 80;
    setOverlayScreen(batt_overlay, &sda_sys_con);
    setOverlayDestructor(sda_batt_overlay_destructor);
    batt_overlay_flag = 1;
    setOverlayY2(ovrY2);
  }
}

void sda_batt_overlay_destructor() {
  gr2_destroy(batt_overlay, &sda_sys_con);
  setRedrawFlag();
  batt_overlay_flag = 0;
  batt_overlay = 0xFFFF;
  overlayDestructorDone();
}

uint8_t sda_batt_overlay_shown() { return batt_overlay_flag; }

static uint16_t backlightOk;

static uint16_t backlightSlider;
static uint16_t volumeSlider;
static uint16_t volumeOpts;
static uint16_t soundEnable;
static uint16_t hapticEnable;
static uint16_t autoBlEnable;

static uint16_t perfText;
static uint16_t battImage;
static uint16_t perfScr;
static uint16_t perfBtn;
static uint16_t perfPerfBtn;
static uint16_t perfEcoBtn;
static uint16_t perfAutoBtn;

static uint16_t pwrBtn;

static uint8_t perfTextStr[32];

static void moveButtons(int16_t val) {

#ifdef SDA_FEATURE_NOTIF_VIBRO
  gr2_set_y1(hapticEnable, gr2_get_y1(hapticEnable, &sda_sys_con) + val, &sda_sys_con);
  gr2_set_y2(hapticEnable, gr2_get_y2(hapticEnable, &sda_sys_con) + val, &sda_sys_con);
#endif

  gr2_set_y1(soundEnable, gr2_get_y1(soundEnable, &sda_sys_con) + val, &sda_sys_con);
  gr2_set_y2(soundEnable, gr2_get_y2(soundEnable, &sda_sys_con) + val, &sda_sys_con);

  gr2_set_y1(backlightOk, gr2_get_y1(backlightOk, &sda_sys_con) + val, &sda_sys_con);
  gr2_set_y2(backlightOk, gr2_get_y2(backlightOk, &sda_sys_con) + val, &sda_sys_con);

  gr2_set_y1(pwrBtn, gr2_get_y1(pwrBtn, &sda_sys_con) + val, &sda_sys_con);
  gr2_set_y2(pwrBtn, gr2_get_y2(pwrBtn, &sda_sys_con) + val, &sda_sys_con);
}

static void setVolIcon() {
  if (svpSGlobal.mute) {
    gr2_set_ghost(soundEnable, 0, &sda_sys_con);
    gr2_set_grayout(volumeSlider, 1, &sda_sys_con);
  } else {
    gr2_set_ghost(soundEnable, 1, &sda_sys_con);
    gr2_set_grayout(volumeSlider, 0, &sda_sys_con);
  }
}

static void perfTextUpdate(uint8_t init) {
  static uint8_t percentage;
  static uint16_t freq;
  uint8_t buff[16];

  if (svpSGlobal.battPercentage == percentage && svpSGlobal.systemClock == freq && init == 0) {
    return;
  }

  percentage = svpSGlobal.battPercentage;
  freq = svpSGlobal.systemClock;

  sda_int_to_str(buff, svpSGlobal.battPercentage, sizeof(buff));

  sda_strcp(buff, perfTextStr, sizeof(buff));

  sda_str_add(perfTextStr, "% ");

#ifdef SDA_FEATURE_FREQ_SCALING
  sda_int_to_str(buff, svpSGlobal.systemClock, sizeof(buff));

  sda_str_add(perfTextStr, buff);

  sda_str_add(perfTextStr, "MHz");
#endif

  gr2_set_modified(perfText, &sda_sys_con);

  if (svpSGlobal.battPercentage > 60) {
    gr2_set_str(battImage, batt_full_icon, &sda_sys_con);
  } else if (svpSGlobal.battPercentage > 30) {
    gr2_set_str(battImage, batt_60_icon, &sda_sys_con);
  } else if (svpSGlobal.battPercentage > 10) {
    gr2_set_str(battImage, batt_30_icon, &sda_sys_con);
  } else {
    gr2_set_str(battImage, batt_0_icon, &sda_sys_con);
  }

  gr2_set_modified(battImage, &sda_sys_con);
}

void perfBtnsUpdate() {
  gr2_set_ghost(perfPerfBtn, 1, &sda_sys_con);
  gr2_set_ghost(perfEcoBtn, 1, &sda_sys_con);
  gr2_set_ghost(perfAutoBtn, 1, &sda_sys_con);

  if (svpSGlobal.pwrClockScalingMode == PERFORMANCE) {
    gr2_set_ghost(perfPerfBtn, 0, &sda_sys_con);
  }

  if (svpSGlobal.pwrClockScalingMode == POWERSAVE) {
    gr2_set_ghost(perfEcoBtn, 0, &sda_sys_con);
  }

  if (svpSGlobal.pwrClockScalingMode == AUTO) {
    gr2_set_ghost(perfAutoBtn, 0, &sda_sys_con);
  }
}

int16_t batt_overlay_handle(uint8_t init) {
  static uint8_t backlightOld;
  static sdaPCMOutputType outputOld;

  if (init == 1) {
    uint8_t relInit = gr2_get_relative_init(&sda_sys_con);
    gr2_set_relative_init(1, &sda_sys_con);
    int16_t y1 = 1;
    int16_t xpos = 1;

    batt_overlay = gr2_add_screen(&sda_sys_con);
    gr2_set_yscroll(batt_overlay, 4, &sda_sys_con);
    gr2_set_x_cell(batt_overlay, 16, &sda_sys_con);
    gr2_set_y_cell(batt_overlay, 17, &sda_sys_con);

#ifdef SDA_FEATURE_AMB_LIGHT_SENS
    autoBlEnable = gr2_add_button(1, y1, 2, 2, "", batt_overlay, &sda_sys_con);

    gr2_set_str2(autoBlEnable, bl_auto, &sda_sys_con);
    gr2_set_x_offset(autoBlEnable, 2, &sda_sys_con);
    gr2_set_y_offset(autoBlEnable, 4, &sda_sys_con);
    gr2_set_ghost(autoBlEnable, 1 - svpSGlobal.autoBacklight, &sda_sys_con);

    if (svpSGlobal.autoBacklight) {
      gr2_set_str2(autoBlEnable, bl_auto, &sda_sys_con);
    } else {
      gr2_set_str2(autoBlEnable, bl_icon, &sda_sys_con);
    }

    xpos += 3;
#endif

    backlightSlider = gr2_add_slider_h(xpos,
                                       y1,
                                       15 - xpos,
                                       2,
                                       255 - MIN_BACKLIGHT_VALUE,
                                       svpSGlobal.lcdBacklight - MIN_BACKLIGHT_VALUE,
                                       batt_overlay,
                                       &sda_sys_con);
    gr2_set_str2(backlightSlider, bl_icon, &sda_sys_con);
    gr2_set_y_offset(backlightSlider, 0, &sda_sys_con);
    y1 += 3;
    xpos = 1;

#ifdef SDA_FEATURE_PCM_SOUND
    volumeOpts = gr2_add_button(1, y1, 2, 2, "", batt_overlay, &sda_sys_con);

    gr2_set_icon_pos(volumeOpts, vol_sld_icon, GR2_ALIGN_CENTER, GR2_ALIGN_CENTER, &sda_sys_con);

    volumeSlider = gr2_add_slider_h(
        4, y1, 11, 2, MAX_VOLUME_SLIDER_VALUE, sda_get_volume(), batt_overlay, &sda_sys_con);

    if (svpSGlobal.outputPCM == SPEAKER) {
      gr2_set_icon_pos(volumeSlider, vol_sld_icon, GR2_ALIGN_CENTER, GR2_ALIGN_CENTER, &sda_sys_con);
    } else {
      gr2_set_icon_pos(volumeSlider, phones_icon, GR2_ALIGN_CENTER, GR2_ALIGN_CENTER, &sda_sys_con);
    }

    y1 += 3;
    xpos = 1;
#endif

    battImage = gr2_add_image(xpos, y1, 2, 2, batt_full_icon, batt_overlay, &sda_sys_con);

    xpos++;

    perfTextUpdate(1);
    perfText = gr2_add_text(xpos, y1, 3, 2, perfTextStr, batt_overlay, &sda_sys_con);

    xpos += 4;

#ifdef SDA_FEATURE_FREQ_SCALING

    gr2_set_x_offset(perfText, 10, &sda_sys_con);
    gr2_set_x2(perfText, 9, &sda_sys_con);

    perfBtn = gr2_add_button(11, y1, 4, 2, "", batt_overlay, &sda_sys_con);
    gr2_set_x_offset(perfBtn, 16, &sda_sys_con);

    gr2_set_str2(perfBtn, perf_icon, &sda_sys_con);

    y1 += 3;
    xpos = 1;

    perfScr = gr2_add_screen_ext(1, y1, 14, 2, batt_overlay, &sda_sys_con);

    gr2_set_cell_space_bottom(perfScr, 2, &sda_sys_con);
    gr2_set_cell_space_left(perfScr, 2, &sda_sys_con);
    gr2_set_x_cell(perfScr, 36, &sda_sys_con);
    gr2_set_xscroll(perfScr, -3, &sda_sys_con);
    gr2_set_yscroll(perfScr, -2, &sda_sys_con);

    perfPerfBtn = gr2_add_button(0, 0, 2, 1, "Perf.", perfScr, &sda_sys_con);
    perfEcoBtn = gr2_add_button(2, 0, 2, 1, "Eco.", perfScr, &sda_sys_con);
    perfAutoBtn = gr2_add_button(4, 0, 2, 1, "Auto", perfScr, &sda_sys_con);

    perfBtnsUpdate();

    gr2_set_visible(perfScr, 0, &sda_sys_con);
#endif
    pwrBtn = gr2_add_button(xpos, y1, 2, 2, "", batt_overlay, &sda_sys_con);

    gr2_set_str2(pwrBtn, pwr_icon, &sda_sys_con);
    gr2_set_x_offset(pwrBtn, 2, &sda_sys_con);
    gr2_set_y_offset(pwrBtn, 4, &sda_sys_con);

    xpos += 3;

    soundEnable = gr2_add_button(xpos, y1, 2, 2, "", batt_overlay, &sda_sys_con);

    gr2_set_str2(soundEnable, vol_mute_icon, &sda_sys_con);
    gr2_set_x_offset(soundEnable, 4, &sda_sys_con);
    gr2_set_y_offset(soundEnable, 6, &sda_sys_con);

    xpos += 3;

#ifdef SDA_FEATURE_NOTIF_VIBRO
    hapticEnable = gr2_add_button(xpos, y1, 3, 2, "", batt_overlay, &sda_sys_con);

    gr2_set_str2(hapticEnable, haptic_icon, &sda_sys_con);
    gr2_set_x_offset(hapticEnable, 4, &sda_sys_con);
    gr2_set_ghost(hapticEnable, 1 - svpSGlobal.haptics, &sda_sys_con);

    xpos += 4;
#endif

    backlightOk = gr2_add_button(xpos, y1, 15 - xpos, 2, OVRL_OK, batt_overlay, &sda_sys_con);
    gr2_text_set_align(backlightOk, GR2_ALIGN_CENTER, &sda_sys_con);

    y1 += 2;

    setVolIcon();
    gr2_set_relative_init(relInit, &sda_sys_con);
    return 16 * y1;
  }

  if (gr2_get_event(backlightSlider, &sda_sys_con)) {
    if ((gr2_get_value(backlightSlider, &sda_sys_con) + MIN_BACKLIGHT_VALUE) > 255) {
      svpSGlobal.lcdBacklight = 255;
    } else {
      svpSGlobal.lcdBacklight =
          (uint8_t)(gr2_get_value(backlightSlider, &sda_sys_con) + MIN_BACKLIGHT_VALUE);
    }
    svp_set_backlight(svpSGlobal.lcdBacklight);

    svpSGlobal.autoBacklightOverride = 1;
  }
  gr2_set_event(backlightSlider, EV_NONE, &sda_sys_con);

  if (svpSGlobal.systemPwrLongPress == 1) {
    svpSGlobal.systemPwrLongPress = 0;
    svpSGlobal.lcdBacklight = 255;
    svp_set_backlight(svpSGlobal.lcdBacklight);
    gr2_set_value(backlightSlider, svpSGlobal.lcdBacklight - MIN_BACKLIGHT_VALUE, &sda_sys_con);
  }

#ifdef SDA_FEATURE_FREQ_SCALING
  perfTextUpdate(0);
  if (gr2_clicked(perfBtn, &sda_sys_con)) {
    if (gr2_get_visible(perfScr, &sda_sys_con)) {
      // hide
      gr2_set_visible(perfScr, 0, &sda_sys_con);
      moveButtons(-3);
      setOverlayY2(ovrY2);
      overlayRedrawFlag = 1;
    } else {
      // show
      gr2_set_visible(perfScr, 1, &sda_sys_con);
      moveButtons(3);
      setOverlayY2(ovrY2 + 48);
    }
    setRedrawFlag();
  }

  if (gr2_clicked(perfPerfBtn, &sda_sys_con)) {
    sda_set_perf_mode(PERFORMANCE);
    perfBtnsUpdate();
  }

  if (gr2_clicked(perfEcoBtn, &sda_sys_con)) {
    sda_set_perf_mode(POWERSAVE);
    perfBtnsUpdate();
  }

  if (gr2_clicked(perfAutoBtn, &sda_sys_con)) {
    sda_set_perf_mode(AUTO);
    perfBtnsUpdate();
  }
#endif

  if (gr2_get_event(backlightOk, &sda_sys_con) == EV_RELEASED || svpSGlobal.lcdState == LCD_OFF) {
    batt_overlay_flag = 0;
    setRedrawFlag();
    destroyOverlay();
    return 0;
  }
  gr2_set_event(backlightOk, EV_NONE, &sda_sys_con);

#ifdef SDA_FEATURE_NOTIF_VIBRO
  if (gr2_clicked(hapticEnable, &sda_sys_con)) {
    sda_set_haptics(1 - svpSGlobal.haptics);
    gr2_set_ghost(hapticEnable, 1 - svpSGlobal.haptics, &sda_sys_con);
    if (svpSGlobal.haptics) {
      svp_haptic_fb(50);
    }
  }
#endif

  if (gr2_clicked(soundEnable, &sda_sys_con)) {
    sda_set_mute(1 - svpSGlobal.mute);
    sda_store_mute_config();
    setVolIcon();
  }

#ifdef SDA_FEATURE_PCM_SOUND
  if (gr2_get_event(volumeSlider, &sda_sys_con)) {
    sda_set_volume(gr2_get_value(volumeSlider, &sda_sys_con), svpSGlobal.outputPCM);
  }
  if (gr2_get_event(volumeSlider, &sda_sys_con) == EV_RELEASED) {
    sda_store_pcm_config();
  }
  gr2_set_event(volumeSlider, EV_NONE, &sda_sys_con);
#endif

  if (svpSGlobal.lcdBacklight != backlightOld) {
    gr2_set_value(backlightSlider, svpSGlobal.lcdBacklight - MIN_BACKLIGHT_VALUE, &sda_sys_con);
    backlightOld = svpSGlobal.lcdBacklight;
  }

#ifdef SDA_FEATURE_PCM_SOUND
  if (svpSGlobal.outputPCM != outputOld) {
    if (svpSGlobal.outputPCM == SPEAKER) {
      gr2_set_str2(volumeSlider, vol_sld_icon, &sda_sys_con);
    } else {
      gr2_set_str2(volumeSlider, phones_icon, &sda_sys_con);
    }
    gr2_set_value(volumeSlider, sda_get_volume(), &sda_sys_con);
    gr2_set_modified(volumeSlider, &sda_sys_con);
    outputOld = svpSGlobal.outputPCM;
  }

  if (gr2_clicked(volumeOpts, &sda_sys_con)) {
    volume_overlay_init();
    return;
  }
#endif

#ifdef SDA_FEATURE_AMB_LIGHT_SENS
  if (gr2_get_event(autoBlEnable, &sda_sys_con) == EV_RELEASED) {
    sda_set_auto_bl(1 - svpSGlobal.autoBacklight);
    if (svpSGlobal.autoBacklight) {
      svpSGlobal.autoBacklightOverride = 0;
      gr2_set_str2(autoBlEnable, bl_auto, &sda_sys_con);
    } else {
      gr2_set_str2(autoBlEnable, bl_icon, &sda_sys_con);
    }
    gr2_set_ghost(autoBlEnable, 1 - svpSGlobal.autoBacklight, &sda_sys_con);
  }
  gr2_set_event(autoBlEnable, EV_NONE, &sda_sys_con);
#endif

  if (gr2_clicked(pwrBtn, &sda_sys_con)) {
    shutdown_overlay_init();
    return;
  }

  sda_screen_button_handler(batt_overlay, backlightOk, &sda_sys_con);

  return 0;
}