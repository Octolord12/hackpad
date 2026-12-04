# Hackpad

4 keys (2x2) + EC11 rotary encoder with push button on a Seeed XIAO RP2040.

Pins: SW1 D10 (GP3), SW2 D9 (GP4), SW3 D8 (GP2), SW4 D7 (GP1),
encoder A D0 (GP26), B D1 (GP27), push D2 (GP28).

Build: `qmk compile -kb hackpad -km default`
Flash: hold BOOT on the XIAO while plugging in USB, then copy the .uf2 onto the RPI-RP2 drive.
