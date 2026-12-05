---
title: "Hackpad Build"
github: "https://github.com/Octolord12/hackpad"
description: "Following the Hackpad guide and adding my own stuff to it."
created_at: "2026-12-02"
total_time: "16h"
---

# December 2, 2026: Routed the PCB and rebuilt the case
<!-- fabricate:entry 4482 -->

I changed the design from the guide's layout to 4 keys in a 2x2 grid plus an EC11 rotary encoder as a volume dial. 

![](https://fabricate.hackclub-assets.com/197f56e1211bc3beebae836aad571d696637debe463357d653db9515be95561e/image-jpeg/pcb_new_layout_unrouted.jpg)

Routing was the slowest part. Because the route tool kept dropping my first click so to fix it I just hovered over each pad and pressed X clicking each corner one at a time. DRC shows 3 unconnected items, bcause the last segement of a few traces never actually reached the pad. So I rerouted at a higher zoom to make sure I could see things more clearly and it came back cleaner. I then added a GND pour on both layers and an econder pad ende dup with a thermal spoke to an isolated island, so I set its zone connection to solid. 

After doing that I modified the Onshape case for the new layout, with a titlted top plate and holes for four swithces and a dial. I still need to fix the USB port because it sts 13mm inside the front edge making it so the USB doesnt line up properly.

![](https://fabricate.hackclub-assets.com/ac84a2325b9108ce46cac3b0cb79fc315d97a8470c06270e1faafd085757ce59/image-jpeg/pcb_traces_routed.jpg)
![](https://fabricate.hackclub-assets.com/62a04a92db0e130aa6a576b5d8be515dcf668c1d8274148eff8d0406118645b7/image-jpeg/drc_clean.jpg)
![](https://fabricate.hackclub-assets.com/f88420208e9ffaaa1ef870ac32a0e8b11aec49997adb258277ca88141efd5e60/image-png/case_v3_top.png)

My biggest thing I want to achieve for design is getting a much cleaner design like what a Mechanical Keyboard looks like.

**Total time spent: 6h**

# December 3, 2026: Firmware, USB fix and a new open frame case
<!-- fabricate:entry 4617 -->

This session I did the firmware and then redid the case.

I am using QMK for the firmware, so I created a keyboard folder with a keyboard.json and a default keymap. I altered the layout from the guide, so I read the pins off my own schematic and verified them with the names on the PCB pads, and both align. The four keys connect to D10, D9, D8 and D7 on the XIAO, the encoder is on D0 and D1 and its push button is on D2. I translated those to the RP2040 GP numbers for the configuration. Each switch is connected to its own pin with the other terminal connected to GND, therefore I used a direct pin configuration without a diode matrix. The dial is for volume adjustment and the button mutes it. The four keys are assigned as previous track, play/pause, next track, and stop for now. I haven't compiled or flashed yet so I'm not sure if it functions.
```c
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_MPRV, KC_MPLY, KC_MNXT, KC_MSTP, KC_MUTE)
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) }
};
```

While reading the PCB files I noticed that the XIAO's USB-C is recessed by about 13 mm from the front of the PCB, so my original case wouldn't have a usb port. I also can't reduce that distance because the space below keys is needed for the bottom row keys. My first fix was to make a larger usb port in the case, which I'll need to do.

Case redesign: I was aiming for a cleaner mechanical keyboard look so I browsed keyboard cases on MakerWorld and then at pictures of stacked plate keyboards. I redesigned the case to be a stack consisting of a black top plate, the PCB and a black bottom plate, held together by four standoffs, based on the models I found. I made the sides open so that the USB connector could easily be accessed from the front and the problematic slot was eliminated. I created a window over the XIAO on the top plate. The keycap profile is no longer stacked and blocky but a gently tapered, slightly dished shape and the knob is a smooth hemisphere. The colours all derive from a single colour by stepping around the colour wheel by the golden angle of 137.5 degrees: black, white and a blue for the accent key and the knob. Along the way I made mistakes such as one fillet being too large to fit over a thin keycap section which I corrected by making the section taller.

I've got no idea whether or not I've gotten it right, as my PCB hasn't been tested and, there being no mounting holes in my PCB design, the PCB is only supported by the switches and encoder.
Firmware pins and keymap, then the new case from the top, front and side:

![](https://fabricate.hackclub-assets.com/6e33626655444c8cf0a15399141e33e060790f3dc361e2d2fa9a29eee7ee6c28/image-png/firmware_code.png)
![](https://fabricate.hackclub-assets.com/d9d49dbf37cbf2a9bffddf7215aec092f2400af76de1cb52e9a93a1791a36e6e/image-png/sandwich_top.png)
![](https://fabricate.hackclub-assets.com/b3af34bbe32e769b6556c1f026f0d51bc6bd5e1dd7505ae8102baac5e52f8268/image-png/sandwich_front.png)
![](https://fabricate.hackclub-assets.com/27b04f96dd6ee1c6aa0d0147445265ef15c43d7f0caea8d0fe17f9ed68272a9c/image-png/sandwich_side.png)

**Total time spent: 6h**

# December 4, 2026: Finished PCB checks, case and BOM
<!-- fabricate:entry 4720 -->

This session I finished the hardware side of my macropad: a Seeed XIAO RP2040, four MX-style switches and one EC11 rotary encoder.

**PCB.** I routed the 2-layer board (73 x 68 mm) in KiCad and added a ground pour. I also added four M3 mounting holes at the corners, so the board is now held by the case screws instead of only by the switches and encoder. The schematic check (ERC) flagged a power pin that wasn't being driven, so I added a power flag on the ground net and marked the unused pins as no-connects. ERC now has no errors. I refilled the zones and ran the board check (DRC): 0 errors and 0 unconnected nets. The only warnings left are cosmetic (silkscreen over the solder mask, and the mounting-hole footprints).

**Case.** The case is a sandwich of a top plate, the PCB and a bottom plate, held together with four M3x16 mm screws and heatset inserts. The encoder knob is printed separately. This replaces my standoff design from the last entry, which was more complicated than it needed to be. The plates line up with the PCB's new mounting holes.

**Gerbers, quote and BOM.** I exported Gerber and drill files and uploaded them to JLCPCB to get a real quote: 5 boards at 1.6 mm with OSP finish is $4.00, plus $25.51 for UPS Express Saver shipping. The kit parts come free from Hack Club and I'll print the case parts on my own printer, so the BOM total is $29.51. I saved the board to the JLCPCB cart without ordering and attached a screenshot of it on the BOM page. I also cleaned up the repo so it matches the layout Fabricate expects.

![](https://fabricate.hackclub-assets.com/8fb489f7cebd7207c965ad859bd87c354754a9cebd555c5b1f7b28d178896d03/image-png/Screenshot%202026-12-04%20at%209.17.34%E2%80%AFPM.png)

**Total time spent: 4h**
