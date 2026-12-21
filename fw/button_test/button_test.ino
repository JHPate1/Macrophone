// quick button test for macrophone
// mute=GP1, knob click=GP0, dac mute=GP3, oled=GP6/GP7

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define PIN_ENC_SW   0
#define PIN_MUTE_BTN 1
#define PIN_DAC_XSMT 3
#define PIN_OLED_SDA 6
#define PIN_OLED_SCL 7

#define DEBOUNCE_MS 25

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool hasOled = false;

bool muted = true;
uint32_t muteCount = 0;
uint32_t encSwCount = 0;

struct Btn {
  uint8_t pin;
  bool lastRaw;
  bool stable;
  uint32_t changedAt;
};

Btn muteBtn = { PIN_MUTE_BTN, true, true, 0 };
Btn encBtn  = { PIN_ENC_SW,   true, true, 0 };

bool pollPress(Btn &b) {
  bool raw = digitalRead(b.pin);
  uint32_t now = millis();
  if (raw != b.lastRaw) {
    b.lastRaw = raw;
    b.changedAt = now;
  }
  if ((now - b.changedAt) >= DEBOUNCE_MS && raw != b.stable) {
    b.stable = raw;
    if (b.stable == LOW) return true;
  }
  return false;
}

void drawOled() {
  if (!hasOled) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("MacroPhone Button Test");
  oled.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  oled.setCursor(0, 18);
  oled.print("MUTE BTN : ");
  oled.print(muteBtn.stable == LOW ? "DOWN" : "UP");
  oled.print(" (");
  oled.print(muteCount);
  oled.println(")");

  oled.setCursor(0, 32);
  oled.print("ENC CLICK: ");
  oled.print(encBtn.stable == LOW ? "DOWN" : "UP");
  oled.print(" (");
  oled.print(encSwCount);
  oled.println(")");

  oled.setCursor(0, 48);
  oled.print("DAC XSMT : ");
  oled.println(muted ? "MUTED" : "LIVE");
  oled.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_MUTE_BTN, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);
  pinMode(PIN_DAC_XSMT, OUTPUT);
  digitalWrite(PIN_DAC_XSMT, LOW);

  Wire.setSDA(PIN_OLED_SDA);
  Wire.setSCL(PIN_OLED_SCL);
  Wire.begin();
  hasOled = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  delay(400);
  Serial.println("MacroPhone Button Test");
  Serial.println(hasOled ? "OLED: OK (0x3C)" : "OLED: not found (serial only)");
  drawOled();
}

void loop() {
  bool dirty = false;

  if (pollPress(muteBtn)) {
    muteCount++;
    muted = !muted;
    digitalWrite(PIN_DAC_XSMT, muted ? LOW : HIGH);
    Serial.print("[MUTE] press #");
    Serial.print(muteCount);
    Serial.print(" -> DAC_XSMT = ");
    Serial.println(muted ? "LOW (MUTED)" : "HIGH (LIVE)");
    dirty = true;
  }

  if (pollPress(encBtn)) {
    encSwCount++;
    Serial.print("[ENC_SW] press #");
    Serial.println(encSwCount);
    dirty = true;
  }

  static uint32_t lastDraw = 0;
  if (dirty || (millis() - lastDraw) >= 150) {
    lastDraw = millis();
    drawOled();
  }
}
