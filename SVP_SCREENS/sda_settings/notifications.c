/*
Copyright (c) 2020 Stanislav Brtna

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

#include "settings.h"

extern uint8_t vol_sld_icon[];
extern uint8_t phones_icon[];
extern uint8_t vol_mute_icon[];
extern uint8_t haptic_icon[];

uint8_t haptics_off[] = {
    0x02, // Format descriptor
    0x23, // img_width
    0x1c, // img_height
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0xff,
    0x07, 0x00, 0xe0, 0xff, 0x3f, 0x00, 0x00, 0xff, 0xff, 0x01, 0x00, 0x38, 0x00, 0x0e, 0x00, 0xc0,
    0x01, 0x70, 0x00, 0x00, 0x0e, 0x80, 0x03, 0x00, 0x70, 0x00, 0x1c, 0x00, 0x80, 0x03, 0xe0, 0x00,
    0x00, 0x1c, 0x00, 0x07, 0x00, 0xe0, 0x00, 0x38, 0x00, 0x00, 0x07, 0xc0, 0x01, 0x00, 0x38, 0x00,
    0x0e, 0x00, 0xc0, 0x01, 0x70, 0x00, 0x00, 0x0e, 0x80, 0x03, 0x00, 0x70, 0x00, 0x1c, 0x00, 0x80,
    0x03, 0xe0, 0x00, 0x00, 0x1c, 0x00, 0x07, 0x00, 0xe0, 0x00, 0x38, 0x00, 0x00, 0xff, 0xff, 0x01,
    0x00, 0xf8, 0xff, 0x0f, 0x00, 0xc0, 0xff, 0x7f, 0x00, 0x00, 0xce, 0x98, 0x03, 0x00, 0x70, 0xc6,
    0x1c, 0x00, 0x80, 0xff, 0xff, 0x00, 0x00, 0xfc, 0xff, 0x07, 0x00,
};

static uint16_t btnSoundMute;
static uint16_t btnHaptics;

static uint16_t tSounds;
static uint16_t tHaptics;

static void update_sliders() {
  if (svpSGlobal.mute) {
    gr2_set_str2(btnSoundMute, vol_mute_icon, &sda_sys_con);
    gr2_set_str(tSounds, SCR_SOUND_OFF, &sda_sys_con);
  } else {
    gr2_set_str2(btnSoundMute, vol_sld_icon, &sda_sys_con);
    gr2_set_str(tSounds, SCR_SOUND_ON, &sda_sys_con);
  }

#ifdef SDA_FEATURE_NOTIF_VIBRO
  if (svpSGlobal.haptics) {
    gr2_set_str2(btnHaptics, haptic_icon, &sda_sys_con);
    gr2_set_str(tHaptics, SCR_NOTIF_HAPTICS_ON, &sda_sys_con);
  } else {
    gr2_set_str2(btnHaptics, haptics_off, &sda_sys_con);
    gr2_set_str(tHaptics, SCR_NOTIF_HAPTICS_OFF, &sda_sys_con);
  }
#endif
}

uint16_t sda_settings_notif_screen(uint8_t init) {

  // sound & notification settings
  uint16_t optNotifyScr;

  static uint16_t btnVolume;

  if (init == 1) {
    // notifiacations screen
    optNotifyScr = gr2_add_screen(&sda_sys_con);
    gr2_set_yscroll(optNotifyScr, 16, &sda_sys_con);
    gr2_set_cell_space_bottom(optNotifyScr, 4, &sda_sys_con);
    gr2_set_y_cell(optNotifyScr, 36, &sda_sys_con);

    uint8_t rel = gr2_get_relative_init(&sda_sys_con);
    int16_t y = 1;

    gr2_set_relative_init(1, &sda_sys_con);

    tSounds = gr2_add_text(3, y, 6, 1, SCR_SOUND_OFF, optNotifyScr, &sda_sys_con);
    btnSoundMute = gr2_add_button(1, y, 2, 1, "", optNotifyScr, &sda_sys_con);
    gr2_set_icon_pos(btnSoundMute, vol_sld_icon, GR2_ALIGN_CENTER, GR2_ALIGN_CENTER, &sda_sys_con);
    y++;

#ifdef SDA_FEATURE_NOTIF_VIBRO
    tHaptics = gr2_add_text(3, y, 6, 1, SCR_NOTIF_HAPTICS_ON, optNotifyScr, &sda_sys_con);
    btnHaptics = gr2_add_button(1, y, 2, 1, "", optNotifyScr, &sda_sys_con);
    gr2_set_icon_pos(btnHaptics, haptic_icon, GR2_ALIGN_CENTER, GR2_ALIGN_CENTER, &sda_sys_con);
    y++;
#endif

#ifdef SDA_FEATURE_PCM_SOUND
    y++;
    btnVolume = gr2_add_button(1, y, 7, 1, SCR_NOTIF_VOLUME, optNotifyScr, &sda_sys_con);
    gr2_text_set_align(btnVolume, GR2_ALIGN_CENTER, &sda_sys_con);
#endif

    update_sliders();
    
    gr2_set_relative_init(rel, &sda_sys_con);
    return optNotifyScr;
  }

  if (init == 2) {
    update_sliders();
    return 0;
  }

  if (gr2_clicked(btnSoundMute, &sda_sys_con)) {
    svpSGlobal.mute = 1 - svpSGlobal.mute;

    sda_set_mute(svpSGlobal.mute);
    sda_store_mute_config();
    update_sliders();
  }

#ifdef SDA_FEATURE_NOTIF_VIBRO
  if (gr2_clicked(btnHaptics, &sda_sys_con)) {
    svpSGlobal.haptics = 1 - svpSGlobal.haptics;

    sda_set_haptics(svpSGlobal.haptics);
    update_sliders();
  }
#endif

#ifdef SDA_FEATURE_PCM_SOUND
  if (gr2_clicked(btnVolume, &sda_sys_con)) {
    volume_overlay_init();
  }
#endif

  return 0;
}
