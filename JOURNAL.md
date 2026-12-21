# Power!!!!

*1h*

Its always a ritual to start with the power regulation systems so here it is!

![Power!!!!](images/journal/01-power.png)

Power!!

This was actually a hard pick because i needed proper LDO's that can output V's without overheating. For the Mic, the overheating LDO's are a big NO NO.

Also learned the importance of PWR Flags

---

# Amp systema are weird..

*2h 18m*

Probably the weirdest afternoon spent. I've worked on GPS systems and satellite communicators, but amp systems are where I cross into unknown territory.

Apparently, these HATE DC voltage getting into the signal and just want clean AC instead. Did I know how annoying blocking DC was before starting? No. Did I find out from the datasheets? Yes.

The worse is yet to come....

![Amp systema are weird..](images/journal/02-amp.png)

---

# The worse is here...

*5h 30m*

Every time I look at a circuit board I wonder, "DAMN, half of these parts don't do jack shit."

NOPE, they do SOMETHING, and that is the worst part.

These chips are so greedy they need 2 POWER RAILS (3.3V digital and 4.5V analog), their own CLOCK, their own AC coupling, and guess what... 3 mode-strapping resistors. Yeah, who would have guessed. My brain is fried for this evening and probably for the rest of eternity.

![The worse is here...](images/journal/03-adc.png)

---

# Simplicity at Last!!

*1h*

Yeah, im not gonna explain this, but you will see what i have in store for this mic by the net names...

Probably not even gonna make half of these things. We'll see

![Simplicity at Last!!](images/journal/04-mcu.png)

---

# Holy Filtering...

*4h 36m*

This is literally just "let me plug headphones into the mic for monitoring." Simple right? NO. Somehow that turned into 33 parts, 2 chips, 1 headphone jack, 12 resistors, and 18 capacitors. Nearly a third of the whole board just to hear myself talk. I guess I finally understand why desktop equipment isn't cheap..

![Holy Filtering... 1](images/journal/05-dac-amp-1.png)

![Holy Filtering... 2](images/journal/05-dac-amp-2.png)

---

# Controls...

*3h*

Remember when i said you guys get a sneak peak. Yep, i put everything in anyway. I thought, i need to make this unique, so why not throw some goofy stuff in it.

![Controls...](images/journal/06-controls.png)

---

# Routed PCB

*13h 24m*

PCB routing is done. Somehow fit 106 footprints, 800 track segments, 120 vias, and 2 full ground pours onto an 80 x 124 mm vertical 2-layer board without losing my mind (mostly).

Everything down the center is lined up straight, capsule on top, OLED screen, single knob, mute button , with USB-C and the 3.5 mm headphone jack mirrored at the bottom so it actually looks like a real product. (Flex to my cousins)

The fun parts (and by fun I mean miserable):

The PCM5102APW has legs so close together that KiCad threw clearance errors until I dropped the clearance rule on those nets to 0.20 mm just to get traces out.

Literally had to slide one trace inside that chip over by less than a millimeter just to get the last unconnected pads cleared.

The mute button (SW2) and C49 tried to occupy the exact same piece of fiberglass, so those got shoved apart too.

Dropped a ton of GND stitching vias everywhere and poured copper on both top and bottom so the audio doesn't pick up every ounce of digital noise from the RP2040.

DRC finally says 0 violations, 0 unconnected items, 0 footprint errors. Gerbers are exported. My eyes hurt and I never want to look at a 0.65 mm chip again.

![Routed PCB](images/journal/07-routed-pcb.png)

---

# Holdup

*1h*

I remember the time i had NO debug led's, NOT THIS TIME. I went over and put some. yes i found out after i started my CAD. Never too late though. Am i right?

![Holdup](images/journal/08-debug-leds.png)

---

# CAD!!

*5h*

OH GOD FINALLY IM DONE. LET ME OUT OF THIS TORTURE CHAMBER. (Yes my ender 3 blew up if you saw in slack. I desperately need a new one. I have temporarily revived it. It is not resting in peace on my watch)

Lowk pretty simple cad. The black thing ontop is Foam

![CAD!!](images/journal/09-cad.png)

---

# After Design

## Shrink Le PCB

*5h 18m*

Working on this for the past day or so. I had to shrink the PCB to fit PCBWays  $5 PCB promo. It's done though so yay. Not much changes made, i quite literally just moved shi around with shove traces and vias.

![Shrink Le PCB](images/journal/10-shrink-pcb.png)
