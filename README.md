# Hackpad

A 4-key macropad with a volume knob, built for Hack Club Hackpad. Four Cherry MX style switches in a 2x2 grid, one EC11 rotary encoder with a push button, and a Seeed XIAO RP2040. The case is a stacked "sandwich": black top plate, the PCB, a black bottom plate, held together with four M3 screws that thread into heatset inserts.

![Case from the top](images/sandwich_top.png)

## What it does

| Input | Action |
|---|---|
| Key 1 | Previous track |
| Key 2 | Play / pause |
| Key 3 | Next track |
| Key 4 | Stop |
| Knob turn | Volume down / up |
| Knob press | Mute |

Firmware is QMK (see `firmware/`). The pad shows up as a normal USB keyboard.

## Files

- `pcb/` - KiCad 10 project (schematic, PCB, project file)
- `case/Hackpad_Case.step` - the full case assembly (plates with printed posts, screws, PCB, switches, caps, knob)
- `BOM.csv` - bill of materials
- `firmware/keyboards/hackpad/` - QMK keyboard definition and default keymap
- `images/` - renders and screenshots

## Pins

Every switch connects one pin to its own GPIO and the other to GND, so there is no diode matrix (direct pins).

| Part | XIAO pin | RP2040 GPIO |
|---|---|---|
| Key 1 | D10 | GP3 |
| Key 2 | D9 | GP4 |
| Key 3 | D8 | GP2 |
| Key 4 | D7 | GP1 |
| Encoder A | D0 | GP26 |
| Encoder B | D1 | GP27 |
| Encoder push | D2 | GP28 |

## Bill of materials

Everything comes from the Hack Club Hackpad kit except the printed parts.

| Qty | Part | Source |
|---|---|---|
| 1 | Seeed XIAO RP2040 | kit |
| 4 | MX-style switches | kit |
| 4 | White blank DSA keycaps | kit |
| 1 | EC11E rotary encoder with switch | kit |
| 4 | M3x16 mm screws | kit |
| 4 | M3 heatset inserts (5 mm long, 4 mm OD) | kit |
| 1 | PCB (73 x 68 mm, 2 layers) | ordered from JLCPCB |
| 1 | Top plate (3D printed) | printed |
| 1 | Bottom plate (3D printed) | printed |
| 1 | Encoder knob (3D printed) | printed |

## Case

The case is entirely 3D printed: a top plate and a bottom plate, each with four posts that clamp the PCB. The top plate is 3 mm thick with 5 mm posts underneath; the bottom plate is 3 mm thick with 3.4 mm posts on top. The PCB has four 3.2 mm mounting holes, 3.5 mm in from each corner.

An M3 heatset insert is pressed into each bottom post. The M3x16 screws go down from the top through the top plate, the upper post, the PCB and the lower post and thread into the insert. Together the stack is exactly 16 mm, so the screw tip ends flush with the underside.

The sides are open so the XIAO's USB-C port is reachable; the port sits about 13 mm inside the front edge of the PCB. The keycaps drawn in the CAD are only placeholders for the kit's DSA caps.

![Front view](images/sandwich_front.png)

## Build and flash

```
qmk compile -kb hackpad -km default
```

Hold BOOT on the XIAO while plugging in USB, then copy the `.uf2` onto the RPI-RP2 drive.

## Status

Not built yet. The firmware has not been compiled or flashed, and the case has not been test-fitted to a real PCB.

## PCB

![Routed PCB](images/pcb_traces_routed.jpg)



Onshape Link: https://cad.onshape.com/documents/9deaeafd49d0d92dea7dc3bf/w/c5a7f1da97fe3f86309f39b7/e/1deb97cffc045483355540c8?renderMode=0&uiState=6b13ab6903bedef15a66119b
