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

#include "sda_misc.h"
#include <math.h>

// globals
extern uint8_t timeUpdateFlag;
extern volatile uint16_t sdaAppCounter;

static gr2EventType keyEvLocal[6];

uint8_t sda_get_keyboard_key_flag() {
  if (svpSGlobal.kbdFlag == 1) {
    svpSGlobal.kbdFlag = 0;
    return 1;
  }
  return 0;
}


uint16_t sda_get_uptime() {
  return svpSGlobal.uptime;
}


uint8_t sda_get_time_update_flag() {
  return timeUpdateFlag;
}


void sda_set_time_update_flag() {
  timeUpdateFlag = 1;
}


void sda_keyboard_show() {
  if (svpSGlobal.kbdVisible == 0) {
    svpSGlobal.kbdKeyStr[0] = 0;
  }
  svpSGlobal.kbdVisible = 1;
}


void sda_keyboard_hide() {
  gr2_text_deactivate(&sda_sys_con);
  gr2_text_deactivate(&sda_app_con);
  svpSGlobal.kbdKeyStr[0] = 0;
  svpSGlobal.kbdVisible = 0;
}


void set_sda_counter(uint16_t val) {
  sdaAppCounter = val;
}


uint16_t get_sda_counter() {
  return sdaAppCounter;
}


void gr2_error_callback(uint8_t *str, gr2context * c) {
  if (c == &sda_sys_con) {
    // error occured in system gui, perform reset
    printf("PSCG Error (system): %s\n", str);
    svs_hardErrHandler();
  } else {
    // error occured inside application
    // kill app, show error
    printf("PSCG Error (app): %s\n", str);
    svmSetError(str);
    svmKillRunning();
  }
}


void sda_clr_button_ev() {
  svpSGlobal.keyEv[0] = EV_NONE;
  svpSGlobal.keyEv[1] = EV_NONE;
  svpSGlobal.keyEv[2] = EV_NONE;
  svpSGlobal.keyEv[3] = EV_NONE;
  svpSGlobal.keyEv[4] = EV_NONE;
  svpSGlobal.keyEv[5] = EV_NONE;
}


gr2EventType sda_wrap_get_button(uint8_t num) {
  if (svpSGlobal.lcdLandscape == 0) {
    return keyEvLocal[num];
  } else {
    if (num == BUTTON_A || num == BUTTON_B) {
      return keyEvLocal[num];
    }
    if (num == BUTTON_LEFT)  return keyEvLocal[BUTTON_UP];
    if (num == BUTTON_UP)    return keyEvLocal[BUTTON_RIGHT];
    if (num == BUTTON_DOWN)  return keyEvLocal[BUTTON_LEFT];
    if (num == BUTTON_RIGHT) return keyEvLocal[BUTTON_DOWN];
  }

  return EV_NONE;
}


void sda_wrap_clear_button(uint8_t num) {
  if (svpSGlobal.lcdLandscape == 0) {
    keyEvLocal[num] = EV_NONE;
  } else {
    if (num == 0 || num == 5) {
      keyEvLocal[num] = EV_NONE;
    }
    if (num == BUTTON_LEFT)  keyEvLocal[BUTTON_UP]    = EV_NONE;
    if (num == BUTTON_UP)    keyEvLocal[BUTTON_RIGHT] = EV_NONE;
    if (num == BUTTON_DOWN)  keyEvLocal[BUTTON_LEFT]  = EV_NONE;
    if (num == BUTTON_RIGHT) keyEvLocal[BUTTON_DOWN]  = EV_NONE;
  }
}


void sda_store_buttons() {
  for (uint16_t i = 0; i < 6; i++) {
    keyEvLocal[i] = svpSGlobal.keyEv[i];
  }
}


uint16_t sda_get_shadow_color16(uint16_t color) {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
  uint8_t round, round_light;
  r = (uint8_t)(((float)((color >> 11) & 0x1F) / 32) * 256);
  g = (uint8_t)(((float)(((color & 0x07E0) >> 5) & 0x3F) / 64) * 256);
  b = (uint8_t)(((float)(color & 0x1F) / 32) * 256);

  round = (uint8_t)(((uint16_t)r + (uint16_t)g + (uint16_t)b) / 4);
  round_light = (uint8_t)(((uint16_t)r + (uint16_t)g + (uint16_t)b) / 3);

  if ((round - round_light) < 20) {
    round += 20;
  }

  return LCD_MixColor(round, round, round);
}


void sda_draw_overlay_shadow(
  int16_t overlayX1,
  int16_t overlayY1,
  int16_t overlayX2,
  int16_t overlayY2,
  gr2context *c
) {
  LCD_drawArea area;

  LCD_getDrawArea(&area);
  LCD_setDrawArea(overlayX1, overlayY1, overlayX2 + 11, overlayY2 +11);
  int16_t y2 = overlayY2;
  
  if (svpSGlobal.kbdVisible && overlayY2 > 479 - 160*svpSGlobal.lcdLandscape - 160) {
    y2 = 479 - 160*svpSGlobal.lcdLandscape - 160 - 1;
  }

  LCD_FillRect(
        overlayX2 + 1,
        overlayY1 + 10,
        overlayX2 + 11,
        y2 + 1,
        sda_get_shadow_color16(c->backgroundColor)
  );

  if (!svpSGlobal.kbdVisible || overlayY2 + 11 < 479 - 160*svpSGlobal.lcdLandscape - 160) {
    LCD_FillRect(
        overlayX1 + 10,
        overlayY2 + 1,
        overlayX2 + 11,
        overlayY2 + 11,
        sda_get_shadow_color16(c->backgroundColor)
    );
  }
  LCD_setDrawAreaS(&area);
}


void sda_sw_halt_screen(uint8_t * message) {
  LCD_Fill(LCD_MixColor(255, 0, 0));
  LCD_DrawText_ext(32, 100, 0xFFFF, (uint8_t *)"SDA Error:");
  LCD_DrawText_ext(32, 130, 0xFFFF, message);

  LCD_DrawText_ext(32, 320, 0xFFFF, (uint8_t *)"SDA-OS v."SDA_OS_VERSION);

  printf("%s: %s\n", __FUNCTION__, message);
#ifdef PC
  getchar();
#else
  while(1);
#endif
}


void sda_check_fs() {
  // check for config file
  if (svp_fexists((uint8_t *)"svp.cfg") == 0) {
    printf("Config file not found!, going with defaults\n");

    // create new empty conf file, sda_load_config() will fill it with defaults
    if (sda_fs_touch((uint8_t *)"svp.cfg")) {
      sda_sw_halt_screen((uint8_t *)"Cannot create system config file!\nFix SD card and press Reset.");
    }
  }

  // create main directories
  if(
    sda_fs_check_and_create_dir((uint8_t *)"APPS")
    || sda_fs_check_and_create_dir((uint8_t *)"DATA")
    || sda_fs_check_and_create_dir((uint8_t *)"DATA/appdata")
    || sda_fs_check_and_create_dir((uint8_t *)"DATA/settings")
    || sda_fs_check_and_create_dir((uint8_t *)"APPS/cache")
    || sda_fs_check_and_create_dir((uint8_t *)"APPS/cache/pre")
    || sda_fs_check_and_create_dir((uint8_t *)"APPS/lib")
    || sda_fs_check_and_create_dir((uint8_t *)"APPS/Icons")
  ) {
    sda_sw_halt_screen((uint8_t *)"Cannot create system files!\nFix SD card and press Reset.");
  }    
}


void sda_precache() {
  svp_csvf f_list;
  uint8_t appname[APP_NAME_LEN + 1];

  if(!svp_fexists((uint8_t*) "precache.lst")) {
    printf("%s: No precache.lst, nothing to do.\n", __FUNCTION__);
    return;
  }

  if (svp_csv_open(&f_list, (uint8_t*) "precache.lst") == 0) {
    printf("%s: Could not open precache.lst\n", __FUNCTION__);
    return;
  }

  printf("%s: Precaching:\n", __FUNCTION__);

  do {
    svp_csv_get_cell(&f_list, 0, (uint8_t *)"", appname, APP_NAME_LEN);
    if(!svp_fexists((uint8_t*) appname)) {
      printf("%s: Missing file %s, nothing to do.\n", __FUNCTION__, appname);
      continue;;
    }
    svmPrecacheFile(appname);
  } while(svp_csv_next_line(&f_list));

  printf("%s: Done\n", __FUNCTION__);
}


void sda_set_landscape(uint8_t val) {
  if (val == 1) {
    LCD_set_orientation(OR_ROT_RIGHT);
    //TODO: fix this mess...
    svpSGlobal.lcdLandscape = 1;
    svpSGlobal.lcdOrientation = OR_ROT_RIGHT;
  } else {
    LCD_set_orientation(OR_NORMAL);
    svpSGlobal.lcdLandscape = 0;
    svpSGlobal.lcdOrientation = OR_NORMAL;
  }
  setRedrawFlag();
}


void sda_set_time(
  uint16_t year,
  uint8_t  day,
  uint8_t  wkday,
  uint8_t  month,
  uint8_t  hour,
  uint8_t  min,
  uint8_t  sec
) {
  #ifdef PLATFORM_PC
  printf("setting time: %u:%u %u. %u. %u (Only date setting works in simulation)\n", hour, min, day, month, year);
  svpSGlobal.day = day;
  svpSGlobal.month = month;
  if (year > 2005) {
    svpSGlobal.year = year;
  }
  #else
  printf("Old time: y:%u d:%u wkd:%u mon:%u %u:%u \n",svpSGlobal.year, svpSGlobal.day, svpSGlobal.weekday, svpSGlobal.month, svpSGlobal.hour, svpSGlobal.min);
  rtc_set_time(year, day, wkday, month, hour, min, sec);
  printf("New time: y:%u d:%u wkd:%u mon:%u %u:%u \n",svpSGlobal.year, svpSGlobal.day, svpSGlobal.weekday, svpSGlobal.month, svpSGlobal.hour, svpSGlobal.min);
  #endif

  svpSGlobal.dateUpdated = 1;
}


void sda_set_init_struct_defaults() {
  svpSGlobal.uptime = 0;
  svpSGlobal.lcdOnTime = 0;
  svpSGlobal.dateUpdated = 0;
  svpSGlobal.systemRedraw = 0;
  svpSGlobal.lcdLandscape = 0;
  svpSGlobal.systemXBtnClick = 0;
  svpSGlobal.systemXBtnVisible = 1;
  svpSGlobal.kbdVisible = 0;
  svpSGlobal.mute = 0;
  svpSGlobal.haptics = 0;
  svpSGlobal.ambLightValue = 0;
  svpSGlobal.autoBacklight = 0;
  svpSGlobal.autoBacklightOverride = 0;

  // 101 is non-valid init value, displays questionmark
  svpSGlobal.battPercentage = 101;
  svpSGlobal.battString[0]  = '?';
  svpSGlobal.battString[1]  = 'V';
  svpSGlobal.battString[2]  = 0;

  svpSGlobal.powerSource    = POWER_BATT;
  svpSGlobal.powerMode      = SDA_PWR_MODE_NORMAL;
  svpSGlobal.pwrClockScalingMode = AUTO;
  svpSGlobal.systemClock    = 167;
  svpSGlobal.lcdBacklight   = 255;
  svpSGlobal.sdaDeviceLock  = DEVICE_UNLOCKED;

  svpSGlobal.inputMethod    = ON_SCREEN_KEYBOARD;

  svpSGlobal.breakP16Draw   = 0;

  svpSGlobal.usePinForLock  = 0;
  svpSGlobal.unlockCounter  = 0;
}


void sda_set_device_lock(uint8_t locked) {
  if (locked) {
    if(sda_crypto_get_if_after_dkl() == 0) {
      printf("Warn: Trying to lock the device without initialized crypto functionality.\n");
      return;
    }
    svpSGlobal.sdaDeviceLock = DEVICE_LOCKED;
    rtc_write_locked(1);
  } else {
    svpSGlobal.sdaDeviceLock = DEVICE_UNLOCKED;
    rtc_write_locked(0);
  }
}

uint32_t sda_get_log_volume(uint16_t vol) {
  uint32_t min = MIN_PCM_VOLUME_VALUE;
  uint32_t max = MAX_PCM_VOLUME_VALUE;

  if(svpSGlobal.outputPCM == HEADPHONES) {
    min = MIN_PCM_VOLUME_PHONES;
    max = MAX_PCM_VOLUME_PHONES;
  }

  uint16_t nvol = (uint16_t) (((float) vol / (float)MAX_VOLUME_SLIDER_VALUE)*(float)(max - min) + min);

  float t = (float)(nvol - min) / (float)(max - min);
  return (uint16_t) ((float)min * pow((float)max / (float)min, t));
}

void sda_set_volume(uint16_t vol, sdaPCMOutputType out) {
  if(out == SPEAKER) {
    svpSGlobal.volumeSpeaker = vol;
  } else {
    svpSGlobal.volumeHeadphones = vol;
  }

  if(out != svpSGlobal.outputPCM) {
    return;
  }

  if(svpSGlobal.mute == 0) {
    svp_set_volume(sda_get_log_volume(vol));
  } else {
    svp_set_volume(0);
  }
}

void sda_set_volume_notif(uint16_t vol, sdaPCMOutputType out) {
  if(out == SPEAKER) {
    svpSGlobal.volumeSpeakerNotif = vol;
  } else {
    svpSGlobal.volumeHeadphonesNotif = vol;
  }
}

uint16_t sda_get_volume() {
  if(svpSGlobal.outputPCM == SPEAKER) {
    return svpSGlobal.volumeSpeaker;
  } else {
    return svpSGlobal.volumeHeadphones;
  }
}

uint16_t sda_get_volume_notif() {
  if(svpSGlobal.outputPCM == SPEAKER) {
    return svpSGlobal.volumeSpeaker;
  } else {
    return svpSGlobal.volumeHeadphones;
  }
}

void sda_set_pcm_output_type(sdaPCMOutputType t) {
  svpSGlobal.outputPCM = t;
  if(svpSGlobal.mute == 0) {
    svp_set_volume(sda_get_log_volume(sda_get_volume()));
  } else {
    svp_set_volume(0);
  }
}

void sda_apply_media_volume(sdaPCMOutputType t, uint8_t mediaType) {
  uint16_t val = 0;

  if (svpSGlobal.mute == 1) {
    svp_set_volume(0);
    return;
  }

  if(t == HEADPHONES) {
    if(mediaType == SDA_MEDIA_TYPE_MEDIA) {
      val = svpSGlobal.volumeHeadphones;
    } else {
      val = svpSGlobal.volumeHeadphonesNotif;
    }
  } else {
    if(mediaType == SDA_MEDIA_TYPE_MEDIA) {
      val = svpSGlobal.volumeSpeaker;
    } else {
      val = svpSGlobal.volumeSpeakerNotif;
    }
  }

  svp_set_volume(sda_get_log_volume(val));
}