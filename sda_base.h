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

File description:
	This file stores platform-dependent data types.
*/

#ifndef SDA_BASE_H
#define SDA_BASE_H

// system random
uint32_t svp_random();

//time&alarm functions
void     set_sda_counter(uint16_t val);
uint16_t get_sda_counter();

uint8_t  sda_get_time_update_flag();
void     sda_set_time_update_flag();
uint16_t sda_get_uptime();

// [HW] Beeper
void svp_beep(uint8_t mediaType);
void svp_beep_set_t(uint16_t time);
void svp_beep_set_pf(uint16_t val);
void svp_beep_set_def();

// [HW] PCM Sound
void svp_set_volume(uint16_t val);
void sda_base_media_pause(uint8_t pause_on, uint32_t mediaId);
void sda_base_media_play(uint8_t* fname, uint32_t mediaId);
void sda_base_media_stop(uint32_t mediaId);
uint8_t  sda_base_media_seek(uint32_t s, uint32_t mediaId);
uint32_t sda_base_media_getPos(uint32_t mediaId);
uint32_t sda_base_media_getSampleRate(uint8_t *fname);
uint32_t sda_base_media_getBitRate(uint8_t *fname);
uint32_t sda_base_media_getDuration(uint8_t *fname);

// [HW] Haptic feedback
void svp_haptic_fb(uint16_t time);

// [HW] Battery
uint8_t sda_is_battery_measured();
float   sda_get_battery_voltage();

// [HW] led
void led_set_pattern(ledPatternType pat);
void sda_set_led(uint8_t set);

// [HW] clock management
void system_clock_set_low(void);
void system_clock_set_normal(void);

// [HW] LCD
void svp_set_lcd_state(lcdStateType state);
void svp_set_backlight(uint8_t val);
void sda_calibrate();

// [HW] Expansion serial port
void sda_serial_init_bd(uint32_t bd);
void sda_serial_enable();
void sda_serial_disable();

uint8_t sda_serial_recieve(uint8_t *str, uint32_t len, uint32_t timeout);
void    sda_serial_transmit(uint8_t *str, uint32_t len);
uint8_t sda_serial_is_enabled();

uint8_t  sda_serial_recieve_init();
uint8_t  sda_serial_get_rdy();
uint16_t sda_serial_get_str(uint8_t *str);

uint8_t  sda_serial_get_spec();

// [HW] Expansion
void    sda_internal_pin_def(uint8_t pinNum, uint8_t pinType, uint8_t pull);
void    sda_internal_pin_set(uint8_t pinNum, uint8_t val);
uint8_t sda_internal_pin_get(uint8_t pinNum);
void    sda_external_pin_def(uint8_t pinNum, uint8_t pinType, uint8_t pull);
void    sda_external_pin_set(uint8_t pinNum, uint8_t val);
uint8_t sda_external_pin_get(uint8_t pinNum);
float   sda_external_ADC_get();

// [HW] Debug serial port
uint8_t sda_dbg_serial_is_enabled();
void    sda_dbg_serial_disable();
void    sda_dbg_serial_enable();

// [HW] USB serial port
uint8_t  sda_usb_serial_is_enabled();
void     sda_usb_serial_disable();
void     sda_usb_serial_enable();
void     sda_usb_serial_init_bd(uint32_t bd);
uint8_t  sda_usb_serial_recieve(uint8_t *str, uint32_t len, uint32_t timeout);
void     sda_usb_serial_transmit(uint8_t *str, uint32_t len);
uint8_t  sda_usb_serial_recieve_init();
uint8_t  sda_usb_serial_get_rdy();
uint16_t sda_usb_serial_get_str(uint8_t *str);
void     sda_usb_enable_for_dbg(uint8_t val);
uint8_t  sda_usb_get_enable_for_dbg();

// [HW] System
void    svp_set_calibration_data(touchCalibDataStruct input);
uint8_t svp_getLcdCalibrationFlag();
uint8_t sda_card_inserted();
void    sda_set_perf_mode(sdaPwrModeType mode);

void    sda_reboot();
void    sda_shutdown();

// [HW] RTC Backup registers
void    rtc_write_password(uint8_t *pwd);
uint8_t rtc_read_password(uint8_t *pwd);

// [Misc]
uint16_t sda_base_get_dev_opts_scr(gr2context *c);
uint16_t sda_base_handle_dev_opts_scr();

#endif
