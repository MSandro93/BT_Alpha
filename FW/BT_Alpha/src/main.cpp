/*
  Streaming Music from Bluetooth
  
  Copyright (C) 2020 Phil Schatzmann
  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.
  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.
  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

 //==> Example which shows how to use the built in ESP32 I2S < 3.0.0



 // Cedits to: Phil Schatzmann (https://github.com/pschatzmann/ESP32-A2DP/tree/main)



#include <Arduino.h>
#include "BluetoothA2DPSink.h"
#include "AudioTools.h"

//keyboard
#define KR2 32
#define KR3 27
#define KR4 35
#define KW3 34
//
#define LED 33
#define BT_EN_n 26
#define DAC_MUTEn 23
#define DAC_DMP 22
#define DAC_FMT 21
#define DAC_FLT 18
#define MCLK 0

I2SStream i2s;
BluetoothA2DPSink a2dp_sink(i2s);

int state = 0;
int timer_cnt = 0;
int switched_to_BT = 0;

void GPIO_Init()
{
  //keyboard
  pinMode(KW3, INPUT);
  pinMode(KR2, INPUT);
  pinMode(KR3, INPUT);
  pinMode(KR4, INPUT);
  //
  pinMode(LED, OUTPUT);
  pinMode(BT_EN_n, OUTPUT);
  pinMode(DAC_DMP, OUTPUT);
  pinMode(DAC_FMT, OUTPUT);
  pinMode(DAC_MUTEn, OUTPUT);
  pinMode(DAC_FLT, OUTPUT);
}

void pressed_ISR()
{
  //todo: evaluate pin states and kick FSM
}

void setup()
{
  disableCore0WDT();

  digitalWrite(DAC_MUTEn, 0);

  Serial.begin(115200);
  GPIO_Init();

  attachInterrupt(digitalPinToInterrupt(KW3), pressed_ISR, FALLING);

  auto cfg = i2s.defaultConfig();
  cfg.pin_bck = 19;
  cfg.pin_ws = 17;
  cfg.pin_data = 5;
  cfg.pin_mck = 0;
  cfg.bits_per_sample = 16;
  cfg.sample_rate = 44100;
  cfg.i2s_format = I2S_STD_FORMAT;

  if (!i2s.begin(cfg))
  {
      Serial.print("Failed to initialize I2S!");
      Serial.print("\r\n");
      while (1); // do nothing
  }

    a2dp_sink.set_auto_reconnect(true, 3);

    state = 0;
    timer_cnt = 0;
}


void setState(int s_)
{
  state = s_;
  Serial.print(state);
  Serial.print("\r\n");
}


void loop()
{
/*
          a2dp_sink.start("BT Alpha");
          a2dp_sink.stop();
          switched_to_BT = 0;
          digitalWrite(BT_EN_n, 0);
          a2dp_sink.disconnect();
          digitalWrite(LED, 0);
          a2dp_sink.previous();
          a2dp_sink.next();
          setState(0);
*/

  delay(50);
}