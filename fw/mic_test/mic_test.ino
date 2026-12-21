// mic test using pio since the pcm1808 runs as i2s master
// bck=GP26, lrck=GP27, data=GP28, dac mute=GP3, oled=GP6/GP7

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>
#include "hardware/pio.h"

#define PIN_I2S_BCK  26
#define PIN_I2S_LRCK 27
#define PIN_I2S_DIN  28
#define PIN_DAC_XSMT 3
#define PIN_OLED_SDA 6
#define PIN_OLED_SCL 7

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool hasOled = false;

PIO pio = pio0;
uint sm = 0;

// 10-instruction PIO I2S slave receiver (Philips 24-bit in 32-bit Left slot)
// Loaded at origin 0 so jmp x-- 5 always targets instruction 5.
//   0: wait 1 gpio 27    ; sync to LRCK high (right channel)
//   1: wait 0 gpio 27    ; wait for LRCK falling edge (start of left channel)
//   2: wait 0 gpio 26    ; wait past I2S 1-bit delay
//   3: wait 1 gpio 26
//   4: set x, 31         ; 32 bits per slot
//   5: wait 0 gpio 26    ; loop: shift 1 bit on rising edge of BCK
//   6: wait 1 gpio 26
//   7: in pins, 1
//   8: jmp x-- 5
//   9: push noblock
static const uint16_t i2s_slave_rx_insns[] = {
  0x2080 | 0x001B, // wait 1 gpio 27 (LRCK)
  0x2000 | 0x001B, // wait 0 gpio 27 (LRCK)
  0x2000 | 0x001A, // wait 0 gpio 26 (BCK)
  0x2080 | 0x001A, // wait 1 gpio 26 (BCK)
  0xE03F,          // set x, 31
  0x2000 | 0x001A, // wait 0 gpio 26 (BCK)
  0x2080 | 0x001A, // wait 1 gpio 26 (BCK)
  0x4001,          // in pins, 1
  0x0045,          // jmp x-- 5
  0x8000,          // push noblock
};

static const struct pio_program i2s_slave_rx_prog = {
  .instructions = i2s_slave_rx_insns,
  .length = 10,
  .origin = 0,
};

void initI2SSlaveRx() {
  pio_gpio_init(pio, PIN_I2S_BCK);
  pio_gpio_init(pio, PIN_I2S_LRCK);
  pio_gpio_init(pio, PIN_I2S_DIN);
  gpio_set_dir(PIN_I2S_BCK, GPIO_IN);
  gpio_set_dir(PIN_I2S_LRCK, GPIO_IN);
  gpio_set_dir(PIN_I2S_DIN, GPIO_IN);

  const uint offset = 0;
  pio_add_program_at_offset(pio, &i2s_slave_rx_prog, offset);
  pio_sm_config c = pio_get_default_sm_config();
  sm_config_set_wrap(&c, offset, offset + 9);
  sm_config_set_in_pins(&c, PIN_I2S_DIN);
  sm_config_set_in_shift(&c, false, false, 32); // MSB first, manual push
  sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_RX);
  sm_config_set_clkdiv(&c, 1.0f);

  pio_sm_init(pio, sm, offset, &c);
  pio_sm_set_enabled(pio, sm, true);
}

void drawOled(float rmsDb, float peakDb, uint32_t samples) {
  if (!hasOled) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("MacroPhone Mic Test");
  oled.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  if (samples == 0) {
    oled.setCursor(0, 24);
    oled.println("NO I2S CLOCK!");
    oled.setCursor(0, 38);
    oled.println("Check Y1 / PCM1808");
    oled.display();
    return;
  }

  oled.setCursor(0, 18);
  oled.print("RMS : ");
  oled.print(rmsDb, 1);
  oled.println(" dBFS");

  oled.setCursor(0, 30);
  oled.print("PEAK: ");
  oled.print(peakDb, 1);
  oled.println(" dBFS");

  // Map -60..0 dBFS to 0..124 px bar
  int w = (int)((rmsDb + 60.0f) * (124.0f / 60.0f));
  if (w < 0) w = 0;
  if (w > 124) w = 124;
  oled.drawRect(0, 46, 128, 12, SSD1306_WHITE);
  if (w > 0) oled.fillRect(2, 48, w, 8, SSD1306_WHITE);
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DAC_XSMT, OUTPUT);
  digitalWrite(PIN_DAC_XSMT, LOW); // keep DAC muted during mic test

  Wire.setSDA(PIN_OLED_SDA);
  Wire.setSCL(PIN_OLED_SCL);
  Wire.begin();
  hasOled = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  initI2SSlaveRx();

  delay(400);
  Serial.println("MacroPhone Mic Test (PCM1808PW master 48 kHz I2S -> PIO RX)");
  Serial.println(hasOled ? "OLED: OK (0x3C)" : "OLED: not found (serial only)");
}

void loop() {
  const uint32_t windowMs = 100;
  uint32_t start = millis();
  double sumSq = 0.0;
  int32_t peak = 0;
  uint32_t count = 0;

  while ((millis() - start) < windowMs) {
    if (!pio_sm_is_rx_fifo_empty(pio, sm)) {
      uint32_t raw = pio_sm_get(pio, sm);
      int32_t s24 = ((int32_t)raw) >> 8; // sign-extend 24-bit signed sample
      int32_t mag = s24 < 0 ? -s24 : s24;
      if (mag > peak) peak = mag;
      double norm = (double)s24 / 8388608.0; // 2^23
      sumSq += norm * norm;
      count++;
    }
  }

  if (count == 0) {
    Serial.println("[WAIT] No I2S samples (check 12.288MHz XO Y1 and PCM1808PW power)");
    drawOled(-96.0f, -96.0f, 0);
    return;
  }

  float rms = sqrt(sumSq / (double)count);
  float peakNorm = (float)peak / 8388608.0f;
  float rmsDb = (rms > 1e-6f) ? (20.0f * log10f(rms)) : -96.0f;
  float peakDb = (peakNorm > 1e-6f) ? (20.0f * log10f(peakNorm)) : -96.0f;

  // ASCII VU meter (-60..0 dBFS -> 0..24 bars)
  int bars = (int)((rmsDb + 60.0f) * (24.0f / 60.0f));
  if (bars < 0) bars = 0;
  if (bars > 24) bars = 24;

  Serial.print("RMS ");
  Serial.print(rmsDb, 1);
  Serial.print(" dB | PK ");
  Serial.print(peakDb, 1);
  Serial.print(" dB | ");
  for (int i = 0; i < 24; i++) Serial.print(i < bars ? '#' : '.');
  Serial.print(" | n=");
  Serial.println(count);

  drawOled(rmsDb, peakDb, count);
}
