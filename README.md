# 5×5×5 LED Cube

A three-dimensional display built from **125 red LEDs**, arranged as five layers of 25. An **Arduino Nano** generates animated patterns through shift registers and layer switching. The cube was assembled on perfboard as an electronics project by **Spandan Choudhury and Ayush Ranjan**.

![Completed LED cube](images/final-look.jpg)

## Demo

[![Short LED cube animation](images/demo.gif)](video/led-cube-demo.mp4)

The GIF is a five-second preview. [Play the 24-second video in this repository](video/led-cube-demo.mp4). The original recordings are available on Google Drive as the [short demo](https://drive.google.com/file/d/1AfKRKMAZ_lO05yBVrbjnC0BHJJYUY1lG/view) and [full 112-second demo](https://drive.google.com/file/d/1z5Y0Fc8K549cQ9sBgE3EZoBGT8T4WeKV/view). The repository video is a smaller re-encoded copy of the short recording.

## How it works

| Part | Role |
| --- | --- |
| Arduino Nano | Sends animation data and controls refresh timing |
| 125 LEDs | Form the five-by-five-by-five display |
| 74HC595 shift registers | Expand the Nano's outputs for the LED columns |
| Layer switches | Select one of the five layers at a time |
| Current-limiting and drive resistors | Set LED and switching currents |
| Perfboard and soldered wire frame | Support the electronics and the LED grid |

Each horizontal layer contains 25 LEDs. The controller sets the column pattern, enables one layer briefly, then advances to the next layer. Repeating that sequence quickly makes a complete 3D animation appear continuous. The [presentation](docs/LED-Cube.pptx) describes the multiplexing approach, assembly challenges and debugging process.

## Circuit and build photos

![LED cube schematic from the project folder](images/schematic.png)

The presentation describes 2N2222 NPN layer switches, while the supplied schematic labels the five layer devices as **IRFZ44N MOSFETs**. Check the actual assembled board before using the schematic as a wiring guide. The presentation also describes 220 Ω and 1 kΩ resistors. Confirm the fitted values on the build.

| Grid assembly | Perfboard wiring |
| --- | --- |
| ![LED grids before final assembly](images/unassembled-grids.jpg) | ![Wiring on the perfboard](images/zero-pcb-wiring.jpg) |

## Build notes

The project combined repeated LED soldering with shift-register wiring and layer control. Continuity checks helped find cold solder joints and misplaced connections. Testing the shift registers and layer switches separately made it easier to isolate unresponsive columns or layers. Refresh timing and the power distribution affected visible flicker and brightness consistency.

The Drive folder contains the presentation, schematic, photos and demo recordings. No Arduino sketch was included among those project files, so this repository documents the working build and its hardware without claiming a verified firmware source.

## Contributors

**Spandan Choudhury** and **Ayush Ranjan** · Electronics and Communication Engineering project
