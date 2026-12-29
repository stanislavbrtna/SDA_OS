/*
Copyright (c) 2024 Stanislav Brtna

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

#ifndef SDA_OS_ICONS_H
#define SDA_OS_ICONS_H

#include "../SDA_OS.h"

#define SDA_ICON_NONE     0
#define SDA_ICON_BACK     1
#define SDA_ICON_FORWARD  2
#define SDA_ICON_UP       3
#define SDA_ICON_DOWN     4
#define SDA_ICON_BL       5
#define SDA_ICON_BL_AUTO  6
#define SDA_ICON_VOLUME   7
#define SDA_ICON_MUTE     8
#define SDA_ICON_HAPTICS  9

#define SDA_ICON_PERF     10
#define SDA_ICON_BATT_100 11
#define SDA_ICON_BATT_60  12
#define SDA_ICON_BATT_30  13
#define SDA_ICON_BATT_0   14
#define SDA_ICON_PHONES   15
#define SDA_ICON_PWR      16
#define SDA_ICON_ALARM    17


uint8_t * sda_get_icon(uint8_t ic);

// Icon defines
extern const uint8_t icon_backlight[];
extern const uint8_t icon_backlight_auto[];
extern const uint8_t vol_sld_icon[];
extern const uint8_t vol_mute_icon[];
extern const uint8_t icon_haptics_on[];
extern const uint8_t icon_haptics_off[];
extern const uint8_t icon_perf[];
extern const uint8_t batt_full_icon[];
extern const uint8_t batt_60_icon[];
extern const uint8_t batt_30_icon[];
extern const uint8_t batt_0_icon[];
extern const uint8_t icon_phones[];
extern const uint8_t icon_power[];

extern const uint8_t icon_alarm[];
extern const uint8_t mute_icon_16x17[];

#endif