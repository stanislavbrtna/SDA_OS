/*
Copyright (c) 2026 Stanislav Brtna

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

extern gr2context sda_sys_con;

extern uint8_t vol_sld_icon[];
extern uint8_t phones_icon[];
extern uint8_t vol_mute_icon[];

static uint16_t screen;
static uint16_t btnOk;
static uint16_t sldMediaSpeaker;
static uint16_t sldMediaPhones;
static uint16_t sldNotififcationsSpeaker;
static uint16_t sldNotififcationsPhones;
static uint16_t povId;
static uint16_t povDone;
static uint16_t btnMute;

uint16_t volume_overlay_init() {
  destroyOverlay();

  uint8_t rInit = gr2_get_relative_init(&sda_sys_con);
  gr2_set_relative_init(1, &sda_sys_con);

  screen = gr2_add_screen(&sda_sys_con);

  gr2_set_y_offset(screen, 8, &sda_sys_con);
  gr2_set_y_cell(screen, 17, &sda_sys_con);

  gr2_add_text(1, 0, 7, 2, OVRL_SND_MEDIA, screen, &sda_sys_con);

  sldMediaSpeaker = gr2_add_slider_h(
      1, 2, 6, 2, MAX_VOLUME_SLIDER_VALUE, svpSGlobal.volumeSpeaker, screen, &sda_sys_con);

  gr2_set_str2(sldMediaSpeaker, vol_sld_icon, &sda_sys_con);

  sldMediaPhones = gr2_add_slider_h(
      1, 5, 6, 2, MAX_VOLUME_SLIDER_VALUE, svpSGlobal.volumeHeadphones, screen, &sda_sys_con);

  gr2_set_str2(sldMediaPhones, phones_icon, &sda_sys_con);

  gr2_add_text(1, 7, 7, 2, OVRL_SND_NOTIFICATIONS, screen, &sda_sys_con);

  sldNotififcationsSpeaker = gr2_add_slider_h(
      1, 9, 6, 2, MAX_VOLUME_SLIDER_VALUE, svpSGlobal.volumeSpeakerNotif, screen, &sda_sys_con);

  gr2_set_str2(sldNotififcationsSpeaker, vol_sld_icon, &sda_sys_con);

  sldNotififcationsPhones = gr2_add_slider_h(
      1, 12, 6, 2, MAX_VOLUME_SLIDER_VALUE, svpSGlobal.volumeHeadphonesNotif, screen, &sda_sys_con);

  gr2_set_str2(sldNotififcationsPhones, phones_icon, &sda_sys_con);

  btnMute = gr2_add_button(1, 15, 1, 2, "", screen, &sda_sys_con);

  gr2_set_str2(btnMute, vol_mute_icon, &sda_sys_con);
  gr2_set_x_offset(btnMute, 4, &sda_sys_con);
  gr2_set_y_offset(btnMute, 6, &sda_sys_con);
  gr2_set_ghost(btnMute, 1 - svpSGlobal.mute, &sda_sys_con);

  btnOk = gr2_add_button(5, 15, 2, 2, OVRL_OK, screen, &sda_sys_con);

  gr2_text_set_align(btnOk, GR2_ALIGN_CENTER, &sda_sys_con);

  povId = setOverlayScreen(screen, &sda_sys_con);

  gr2_set_x_offset(screen, 0, &sda_sys_con);

  setOverlayY2(17 * 22);

  gr2_set_relative_init(rInit, &sda_sys_con);

  return povId;
}

uint8_t volume_overlay_shown() {
  if (povId == getOverlayId() && povId != 0) {
    return 1;
  }

  return 0;
}

void volume_overlay_update() {

  if (povId != getOverlayId() || getOverlayId() == 0) {
    return;
  }

  // Media

  if (gr2_get_event(sldMediaSpeaker, &sda_sys_con)) {
    sda_set_volume(gr2_get_value(sldMediaSpeaker, &sda_sys_con), SPEAKER);
  }

  if (gr2_get_event(sldMediaSpeaker, &sda_sys_con) == EV_RELEASED) {
    sda_store_pcm_config();
  }
  gr2_set_event(sldMediaSpeaker, EV_NONE, &sda_sys_con);

  if (gr2_get_event(sldMediaPhones, &sda_sys_con)) {
    sda_set_volume(gr2_get_value(sldMediaPhones, &sda_sys_con), HEADPHONES);
  }

  if (gr2_get_event(sldMediaPhones, &sda_sys_con) == EV_RELEASED) {
    sda_store_pcm_config();
  }
  gr2_set_event(sldMediaPhones, EV_NONE, &sda_sys_con);

  // Notifications

  if (gr2_get_event(sldNotififcationsSpeaker, &sda_sys_con)) {
    sda_set_volume_notif(gr2_get_value(sldNotififcationsSpeaker, &sda_sys_con), SPEAKER);
  }

  if (gr2_get_event(sldNotififcationsSpeaker, &sda_sys_con) == EV_RELEASED) {
    sda_store_pcm_config();
  }
  gr2_set_event(sldNotififcationsSpeaker, EV_NONE, &sda_sys_con);

  if (gr2_get_event(sldNotififcationsPhones, &sda_sys_con)) {
    sda_set_volume_notif(gr2_get_value(sldNotififcationsPhones, &sda_sys_con), HEADPHONES);
  }

  if (gr2_get_event(sldNotififcationsPhones, &sda_sys_con) == EV_RELEASED) {
    sda_store_pcm_config();
  }
  gr2_set_event(sldNotififcationsPhones, EV_NONE, &sda_sys_con);

  // Mute, Ok

  if (gr2_clicked(btnMute, &sda_sys_con)) {
    sda_set_mute(1 - svpSGlobal.mute);
    sda_store_mute_config();
    gr2_set_ghost(btnMute, 1 - svpSGlobal.mute, &sda_sys_con);
  }

  if (gr2_clicked(btnOk, &sda_sys_con)) {
    setRedrawFlag();
    destroyOverlay();
    return;
  }

  sda_screen_button_handler(screen, btnOk, &sda_sys_con);
}