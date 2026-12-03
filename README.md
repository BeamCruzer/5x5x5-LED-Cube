# 5×5×5 LED Cube

A 125 LED display arranged as five layers of 25 LEDs. An Arduino Nano scans the layers and sends column patterns through three 74HC595 shift registers. The frame and control circuit are assembled on a zero PCB.

![Completed 5×5×5 LED cube](images/final-look.jpg)

## Demo

![LED cube animation from the beginning of the short recording](images/demo.gif)

The GIF shows the full opening 24-second recording. Watch the original [short demo](https://drive.google.com/file/d/1AfKRKMAZ_lO05yBVrbjnC0BHJJYUY1lG/view) or the [full demo](https://drive.google.com/file/d/1z5Y0Fc8K549cQ9sBgE3EZoBGT8T4WeKV/view) on Google Drive.

## How it works

Each horizontal layer has 25 LEDs. The Nano loads a column pattern, turns on one layer, and rapidly repeats this for all five layers. The repeated scans create the appearance of a steady three-dimensional pattern.

| Part | Role |
| --- | --- |
| Arduino Nano | Runs animations and refreshes the five layers with Timer1 |
| Three 74HC595 shift registers | Drive 24 of the 25 column lines through SPI |
| Nano digital pin D4 | Drives the remaining column line |
| Five layer switches | Select which horizontal layer is active |
| 125 red LEDs | Form the 5×5×5 display |
| Zero PCB and soldered LED frame | Hold the controller wiring and LED grid |

One shift register was damaged during soldering. The working build therefore uses the three remaining registers for 24 columns and Nano **D4 for the 25th column**. This is one column shared across the five layers, not just one LED in the entire cube. In the sketch, bit 0 of each layer's 25-bit pattern maps to D4; bits 1–24 are shifted out through the 74HC595 chain. Layer selection uses Nano pins **D9, D8, D7, D6, and D5**.

## Circuit and assembly

![LED cube schematic](images/schematic.png)

The schematic shows MOSFET layer switches. **2N2222 NPN transistors can also be used instead of the MOSFETs** for the layer switches, with suitable base resistors and current ratings. The devices have different pinouts and drive requirements, so wire the chosen switch accordingly. Use the sketch's D4 column connection when following the schematic for this particular build.

| LED grid assembly | Zero PCB wiring |
| --- | --- |
| ![LED grids before final assembly](images/unassembled-grids.jpg) | ![Soldered wiring on the zero PCB](images/zero-pcb-wiring.jpg) |

## Arduino sketch

The [5x5x5_LED_Cube.ino](code/5x5x5_LED_Cube.ino) sketch contains the layer refresh routine, LED and pattern helpers, letter and number glyphs, and a sequence of cube animations. Open it in the Arduino IDE, select **Arduino Nano**, and upload it to the board. It uses the bundled `SPI` library and AVR Timer1 registers, so it targets the Nano's AVR architecture.

To display custom names, change the uppercase strings `name1`, `name2`, and `name3` near the beginning of the sketch. `animateAll()` displays them in sequence. The included letter glyphs cover **A–Z**; keep names uppercase unless you also add glyph handling for other characters.

## Build notes

Check the polarity and alignment of each LED grid before stacking the layers. Test each register output, the D4 column, and the five layer switches separately while wiring. Continuity checks are especially useful around the solder joints: the damaged register was found during assembly, and the dedicated D4 output lets the cube retain all 25 columns.

Built by **Spandan Choudhury**.

## License

This project is available under the [MIT License](LICENSE).

## Star this project

If you like this project, please consider giving the repository a ⭐ on GitHub.
