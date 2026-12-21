// knob test for macrophone
// enc A=GP2, enc B=GP4, click=GP0, oled=GP6/GP7

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define PIN_ENC_A    2
#define PIN_ENC_B    4
#define PIN_ENC_SW   0
#define PIN_OLED_SDA 6
#define PIN_OLED_SCL 7

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool hasOled = false;

// Valid Gray-code transitions table for quadrature decoding
static const int8_t ENC_TABLE[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

volatile uint8_t prevState = 0;
volatile int8_t stepAccum = 0;
volatile long rawTicks = 0;
volatile int volume = 50; // 0..100

void encISR() {
  uint8_t cur = ((uint8_t)digitalRead(PIN_ENC_A) << 1) | (uint8_t)digitalRead(PIN_ENC_B);
  uint8_t idx = (prevState << 2) | cur;
  prevState = cur;
  int8_t d = ENC_TABLE[idx];
  if (d != 0) {
    rawTicks += d;
    stepAccum += d;
    if (stepAccum >= 4) {
      stepAccum = 0;
      if (volume < 100) volume += 2;
    } else if (stepAccum <= -4) {
      stepAccum = 0;
      if (volume > 0) volume -= 2;
    }
  }
}

void drawOled(int vol, long ticks) {
  if (!hasOled) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("MacroPhone Knob Test");
  oled.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  oled.setTextSize(2);
  oled.setCursor(0, 18);
  oled.print(vol);
  oled.print("%");

  oled.setTextSize(1);
  oled.setCursor(74, 24);
  oled.print("t=");
  oled.print(ticks);

  oled.drawRect(0, 44, 128, 12, SSD1306_WHITE);
  int barW = map(vol, 0, 100, 0, 124);
  if (barW > 0) oled.fillRect(2, 46, barW, 8, SSD1306_WHITE);
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);

  prevState = ((uint8_t)digitalRead(PIN_ENC_A) << 1) | (uint8_t)digitalRead(PIN_ENC_B);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), encISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), encISR, CHANGE);

  Wire.setSDA(PIN_OLED_SDA);
  Wire.setSCL(PIN_OLED_SCL);
  Wire.begin();
  hasOled = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  delay(400);
  Serial.println("MacroPhone Knob Test (twist to adjust, click to reset to 50%)");
  Serial.println(hasOled ? "OLED: OK (0x3C)" : "OLED: not found (serial only)");
  drawOled(volume, rawTicks);
}

void loop() {
  static int lastVol = -1;
  static long lastTicks = 0;
  static uint32_t lastClickAt = 0;

  if (digitalRead(PIN_ENC_SW) == LOW && (millis() - lastClickAt) > 250) {
    lastClickAt = millis();
    noInterrupts();
    volume = 50;
    stepAccum = 0;
    interrupts();
    Serial.println("[CLICK] reset volume to 50%");
  }

  noInterrupts();
  int v = volume;
  long t = rawTicks;
  interrupts();

  if (v != lastVol || t != lastTicks) {
    lastVol = v;
    lastTicks = t;
    Serial.print("VOL: ");
    Serial.print(v);
    Serial.print("%  (ticks=");
    Serial.print(t);
    Serial.println(")");
    drawOled(v, t);
  }
}
