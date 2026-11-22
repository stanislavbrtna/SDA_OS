/*
Copyright (c) 2019 Stanislav Brtna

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

#include "sda_battery.h"

#ifndef SDA_BATT_MIN_VOLTAGE
#define SDA_BATT_MIN_VOLTAGE 3.0
#endif

#ifndef SDA_BATT_MAX_VOLTAGE
#define SDA_BATT_MAX_VOLTAGE 4.2
#endif

static float sigmoid(float v) { return 1.0f / (1.0f + expf(-10.5f * (v - 3.78f))); }

static uint8_t get_batt_percent(float voltage) {
  if (voltage >= SDA_BATT_MAX_VOLTAGE)
    return 100;
  if (voltage <= SDA_BATT_MIN_VOLTAGE)
    return 0;

  float lo = sigmoid(SDA_BATT_MIN_VOLTAGE);
  float hi = sigmoid(SDA_BATT_MAX_VOLTAGE);
  float p = 100.0f * (sigmoid(voltage + 0.15) - lo) / (hi - lo);

  if (p < 0.0f)
    return 0;
  if (p > 100.0f)
    return 100;
  return (uint8_t)p;
}

static void reload_batt_string(float voltage) {
  uint32_t temp;
  temp = (uint32_t)(voltage * 10);
  svpSGlobal.battString[0] = ' ';
  svpSGlobal.battString[1] = temp / 10 + 48;
  svpSGlobal.battString[2] = '.';
  svpSGlobal.battString[3] = temp % 10 + 48;
  svpSGlobal.battString[4] = 'V';
  svpSGlobal.battString[5] = 0;
}

static void reload_batt_percent(uint8_t percentage) {
  if (svpSGlobal.battPercentage > percentage) {
    if (svpSGlobal.battPercentage > 5) {
      svpSGlobal.battPercentage -= 5;
    } else {
      svpSGlobal.battPercentage = 0;
    }
  }
}

void sda_handle_battery_status() {
  float batteryVoltage;
  static uint8_t unplugged_flag;
  static uint8_t battUnpluggedVal;
  static uint8_t battPercentRealValue;
  static systemPwrType oldBattState;
  static uint8_t unpluggedCount;

  // if battery measured flag is up or if we have non-valid value
  if (sda_is_battery_measured() || (svpSGlobal.battPercentage == 101)) {

    batteryVoltage = sda_get_battery_voltage();

    reload_batt_string(batteryVoltage);

    battPercentRealValue = get_batt_percent(batteryVoltage);

    // wait for unplugged count
    if (unplugged_flag) {
      unpluggedCount--;

      // get the lowest measured value from  n(unplugged_count) measurements
      if (battUnpluggedVal < battPercentRealValue) {
        battUnpluggedVal = battPercentRealValue;
      }

      // then set the value and continue with normal measurement
      if (unpluggedCount == 0) {
        unplugged_flag = 0;
        svpSGlobal.battPercentage = (battUnpluggedVal / 5) * 5;
      }

    } else {
      // if there is no value, get the real value
      if (svpSGlobal.battPercentage == 101) {
        svpSGlobal.battPercentage = (battPercentRealValue / 5) * 5;
      }

      if (svpSGlobal.powerSource == POWER_BATT) {
        // on battery power use the "battery wont go up" function
        reload_batt_percent(battPercentRealValue);
      } else {
        // just get what we got
        svpSGlobal.battPercentage = (battPercentRealValue / 5) * 5;
      }
    }
  }

  // reset batt state after unplugging device from charger
  if (oldBattState != svpSGlobal.powerSource && svpSGlobal.powerSource == POWER_BATT) {
    unplugged_flag = 1;
    unpluggedCount = 5;
    battUnpluggedVal = 0;
  }

  oldBattState = svpSGlobal.powerSource;
}
