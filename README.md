# MacroPhone
- Note, AI was used in the formatting of this readme which falls under the acceptable 30% AI limit set by hackclub, rest assured the rest is made by a real human <3

Ever heard of a microphone?

I present you the **MacroPhone**. A USB / Aux audio device for your desktop needs. Ridiculously overengineered, amazingly good.

Runs off a XIAO RP2040, 24-bit ADC and DAC, dual low-noise LDOs, a tiny 0.96 inch OLED, a knob, a mute button, and 4 power debug LEDs so I'm not guessing with a multimeter later.

![MacroPhone](images/macrophone-cad.png)

## Parts breakdown

99 x 99 mm 2-layer PCB. Capsule, OLED, knob, and USB-C down the middle, mute and 3.5 mm aux on the right edge, power debug LEDs on the left.

| Section | What it does | Main parts |
| --- | --- | --- |
| 1. Power | Splits USB 5V into quiet 4.5V and 3.3V rails + debug LEDs | `LP5907-4.5`, `LP5907-3.3`, `D1`-`D4` |
| 2. Mic Preamp | Biases the capsule, makes a 2.25V midpoint, adds ~20 dB gain | `CMC-9745-37T3`, `OPA2365AID` |
| 3. ADC & Clock | Turns mic audio into 24-bit / 48 kHz I2S | `PCM1808PW`, `12.288 MHz` XO |
| 4. Controller | USB audio, I2S, OLED, knob, mute, DAC mute (11/11 GPIOs used) | `XIAO RP2040` |
| 5. Headphone Out | DAC, filtering, -6 dB pad, and headphone amp | `PCM5102APW`, `TPA6111A2D`, `SJ1-3523N` |
| 6. Controls & Screen | Rotary encoder w/ click, mute button, 0.96 in OLED | `PEC11R`, `PTS645TL50-2`, `SSD1306` |

## XIAO RP2040 pinout

| Pin | GPIO | Signal | What it goes to |
| --- | --- | --- | --- |
| `D0` | `GP26` | `I2S_BCK` | Bit clock (3.072 MHz) |
| `D1` | `GP27` | `I2S_LRCK` | Word clock (48 kHz) |
| `D2` | `GP28` | `I2S_DOUT_ADC` | From ADC |
| `D3` | `GP29` | `I2S_DIN_DAC` | To DAC |
| `D4` | `GP6` | `OLED_SDA` | OLED data |
| `D5` | `GP7` | `OLED_SCL` | OLED clock |
| `D6` | `GP0` | `ENC_SW` | Encoder click |
| `D7` | `GP1` | `MUTE_BTN` | Mute button |
| `D8` | `GP2` | `ENC_A` | Encoder A |
| `D9` | `GP4` | `ENC_B` | Encoder B |
| `D10` | `GP3` | `DAC_XSMT` | DAC mute |

![PCB Top](images/macrophone-pcb-top.png)

## BOM

Full BOM: [BOM.csv](BOM.csv) (`$90.00` total)

- [BOM_digikey.csv](BOM_digikey.csv): `$56.96`
- [BOM_amazon.csv](BOM_amazon.csv): `$8.99`
- PCBWay PCB: `$15.00`
- Shipping & tariff buffer: `$9.05`

## Files

```text
MacroPhone/
├── pcb/
│   ├── MacroPhone.kicad_pro
│   ├── MacroPhone.kicad_sch
│   ├── MacroPhone.kicad_pcb
│   └── MacroPhone-gerbers.zip
├── cad/
│   ├── MacroPhone.f3d
│   ├── MacroPhone_Full_Assembly.step
│   └── stl/
├── fw/
│   ├── button_test/button_test.ino
│   ├── knob_test/knob_test.ino
│   └── mic_test/mic_test.ino
├── images/
├── BOM.csv
├── BOM_digikey.csv
├── BOM_amazon.csv
├── JOURNAL.md
└── README.md
```

## Status

- [x] Parts & BOM
- [x] Schematic
- [x] PCB routed (0 DRC errors)
- [x] Debug LEDs added
- [x] CAD, full STEP, STLs
- [x] Gerbers
- [ ] Order and solder everything
- [ ] Firmware
