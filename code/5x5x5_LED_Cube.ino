#include <SPI.h>
#include <math.h>

// Global Variables
uint32_t col_var = 0;
volatile uint8_t curr_row = 0;
uint8_t rows[5] = {9, 8, 7, 6, 5};         // Active high layer pins.
uint8_t rand_cols[25];
uint32_t heli[8] = {0x1084, 0x1110, 0x7000, 0x1041000, 0x421000, 0x111000, 0x1c00, 0x1041};
uint32_t heliFull[4] = {0x421084, 0x111110, 0x7c00, 0x1041041};

// Each layer (row) is represented by 25 bits.
// Bit 0 is now assigned to the dedicated column (controlled by digital pin 4),
// while bits 1-24 are output via SPI from the 24-bit shift register.
volatile uint32_t shiftReg[5];       // Holds bits for columns 1-24.
volatile uint8_t col0State[5] = {0,0,0,0,0};   // Holds the state for column 0 (first LED).

// Data for numbers and letters, etc.
uint32_t numbers[10][5] = 
{
  {0xe, 0xa, 0xa, 0xa, 0xe}, // 0
  {0xe, 0x4, 0x4, 0x4, 0x6}, // 1
  {0xe, 0x2, 0xe, 0x8, 0xe}, // 2
  {0xe, 0x8, 0xe, 0x8, 0xe}, // 3
  {0x8, 0x8, 0xe, 0xa, 0xa}, // 4
  {0xe, 0x8, 0xe, 0x2, 0xe}, // 5
  {0xe, 0xa, 0xe, 0x2, 0xe}, // 6
  {0x8, 0x8, 0x8, 0x8, 0xe}, // 7
  {0xe, 0xa, 0xe, 0xa, 0xe}, // 8
  {0xe, 0x8, 0xe, 0xa, 0xe}  // 9
};

uint32_t alpha[26][5] = 
{
  {0x11, 0x11, 0x1f, 0x11, 0xe},  // A
  {0xf,  0x11, 0x1f, 0x11, 0xf},   // B
  {0x1f, 0x1,  0x1,  0x1,  0x1f},  // C
  {0xf,  0x11, 0x11, 0x11, 0xf},   // D
  {0x1f, 0x1,  0x1f, 0x1,  0x1f},  // E
  {0x1,  0x1,  0x1f, 0x1,  0x1f},  // F
  {0xf,  0x10, 0x1f, 0x11, 0x1f},  // G
  {0x11, 0x11, 0x1f, 0x11, 0x11},  // H
  {0x1f, 0x4,  0x4,  0x4,  0x1f},  // I
  {0x7,  0x4,  0x4,  0x4,  0x1f},  // J
  {0x11, 0x9,  0x7,  0x9,  0x11},  // K
  {0x1f, 0x1,  0x1,  0x1,  0x1},   // L
  {0x11, 0x11, 0x15, 0x1b, 0x11},  // M
  {0x11, 0x19, 0x15, 0x13, 0x11},  // N
  {0xe,  0x11, 0x11, 0x11, 0xe},   // O
  {0x1,  0x1,  0x1f, 0x11, 0x1f},  // P
  {0x1f, 0x19, 0x15, 0x11, 0x1f},  // Q
  {0x11, 0x9,  0x1f, 0x11, 0x1f},  // R
  {0x1f, 0x10, 0x1f, 0x1,  0x1f},  // S
  {0x4,  0x4,  0x4,  0x4,  0x1f},  // T
  {0x1f, 0x11, 0x11, 0x11, 0x11},  // U
  {0x4,  0xa,  0x11, 0x11, 0x11},  // V
  {0x11, 0x1b, 0x15, 0x11, 0x11},  // W
  {0x11, 0xa,  0x4,  0xa,  0x11},  // X
  {0x4,  0x4,  0x4,  0xa,  0x11},  // Y
  {0x1f, 0x2,  0x4,  0x8,  0x1f}   // Z
};

uint32_t sine2d[5][5] = 
{
  {0x8,  0x14, 0x15, 0x5,  0x2},
  {0x10, 0x9,  0xb,  0xa,  0x4},
  {0x1,  0x12, 0x16, 0x14, 0x8},
  {0x2,  0x5,  0xd,  0x9,  0x10},
  {0x4,  0xa,  0x1a, 0x12, 0x1}
};

char allstr[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Set your custom uppercase text to display here
char name1[] = "SPANDAN";
char name2[] = "LEDCUBE";
char name3[] = "HELLO";
uint8_t numArray[4] = {2, 0, 2, 2};

// --- Helper Function ---
// setRow()
// Splits a 25-bit row pattern into the dedicated LED (bit 0) and the 24-bit SPI portion (bits 1-24).
// The update is performed atomically.
void setRow(uint8_t r, uint32_t pattern) 
{
  noInterrupts();
  col0State[r] = pattern & 1;             // Bit 0 for digital pin 4.
  shiftReg[r] = (pattern >> 1) & 0xFFFFFF;  // Bits 1-24 for SPI.
  interrupts();
}

// --- SPI Shifting ---
// shift24()
// Sends 24 bits via SPI (these are for columns 1-24).
void shift24(uint32_t data) 
{
  SPI.transfer(data & 0xFF);
  SPI.transfer((data >> 8) & 0xFF);
  SPI.transfer((data >> 16) & 0xFF);
}

// --- Function Prototypes ---
void pixelSet(uint8_t, uint8_t, uint8_t);
void pixelDel(uint8_t, uint8_t, uint8_t);
void pixelSet(uint8_t, uint8_t);
void pixelDel(uint8_t, uint8_t);
int pixelVal(uint8_t, uint8_t, uint8_t);
void randLeds(int del = 100);

// --- Setup ---
void setup() 
{
  // Initialize layer pins and set them LOW.
  for (int i = 0; i < 5; i++) 
  {
    pinMode(rows[i], OUTPUT);
    digitalWrite(rows[i], LOW);
  }
  // Set digital pin 4 as OUTPUT for the dedicated column (column 0).
  pinMode(4, OUTPUT);
  digitalWrite(4, LOW);

  // SPI Setup: 8 MHz, LSBFIRST, SPI_MODE0.
  SPI.begin();
  SPI.beginTransaction(SPISettings(8000000, LSBFIRST, SPI_MODE0));

  // Initialize the random columns array.
  for (int i = 0; i < 25; i++)
    rand_cols[i] = i;

  // Timer1 Setup.
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  // Change: Increase OCR1A to 256 for a lower refresh rate (~970 Hz).
  OCR1A = 256;
  TCCR1B |= (1 << WGM12);
  TCCR1B |= (1 << CS11) | (1 << CS10);
  TIMSK1 |= (1 << OCIE1A);
  sei();

  reset();
}

// --- Timer1 Interrupt Service Routine ---
// Refreshes one layer at a time.
ISR(TIMER1_COMPA_vect) 
{
  // Turn off all layers.
  for (int i = 0; i < 5; i++)
    digitalWrite(rows[i], LOW);

  digitalWrite(SS, LOW);
  shift24(shiftReg[curr_row]);  // Send 24 bits (columns 1-24) via SPI.
  digitalWrite(SS, HIGH);

  // Update digital pin 4 based on the dedicated column state.
  digitalWrite(4, col0State[curr_row] ? HIGH : LOW);

  // Enable only the current layer.
  digitalWrite(rows[curr_row], HIGH);

  curr_row++;
  if (curr_row == 5)
    curr_row = 0;
}

// --- Main Loop ---
void loop() 
{
  animateAll();
}

// --- Pixel Functions ---
// Map a 25-bit location where pos = x * 5 + y.
// pos==0 is the dedicated column (digital pin 4); for pos > 0,
// we update bit (pos - 1) in shiftReg. Each update is performed atomically.
void pixelSet(uint8_t x, uint8_t y, uint8_t z) 
{
  uint8_t pos = x * 5 + y;
  noInterrupts();
  if (pos == 0) {
    col0State[z] = 1;
  } else {
    shiftReg[z] |= 1UL << (pos - 1);
  }
  interrupts();
}

void pixelDel(uint8_t x, uint8_t y, uint8_t z) 
{
  uint8_t pos = x * 5 + y;
  noInterrupts();
  if (pos == 0) {
    col0State[z] = 0;
  } else {
    shiftReg[z] &= ~(1UL << (pos - 1));
  }
  interrupts();
}

int pixelVal(uint8_t x, uint8_t y, uint8_t z) 
{
  uint8_t pos = x * 5 + y;
  if (pos == 0)
    return col0State[z];
  else
    return ((shiftReg[z] & (1UL << (pos - 1))) ? 1 : 0);
}

void pixelSet(uint8_t ledPos, uint8_t z) 
{
  noInterrupts();
  if (ledPos == 0) {
    col0State[z] = 1;
  } else {
    shiftReg[z] |= 1UL << (ledPos - 1);
  }
  interrupts();
}

void pixelDel(uint8_t ledPos, uint8_t z) 
{
  noInterrupts();
  if (ledPos == 0) {
    col0State[z] = 0;
  } else {
    shiftReg[z] &= ~(1UL << (ledPos - 1));
  }
  interrupts();
}

// --- Utility Functions ---
// setAllRows() - Sets all layers to the same 25-bit pattern.
void setAllRows(uint32_t value) 
{
  for (int j = 0; j < 5; j++)
    setRow(j, value);
}

// setAllFaces() - Sets a given layer using a repeated 5-bit value pattern.
void setAllFaces(uint32_t value, uint8_t reg) 
{
  setRow(reg, (value << 0) | (value << 5) | (value << 10) | (value << 15) | (value << 20));
}

// Display Functions
void disp_string(char *st) 
{
  uint8_t c = 0;
  while (st[c] != '\0') 
  {
    disp_alpha(st[c]);
    c++;
  }
}

void disp_alpha(char c) 
{
  uint8_t temp = c - 'A';
  for (int i = 0; i < 5; i++) 
  {
    for (int j = 0; j < 5; j++)
      setRow(j, alpha[temp][j] << (i * 5));
    delay(200);
  }
}

void disp_numArr(uint8_t *arr, uint8_t len) 
{
  for (uint8_t i = 0; i < len; i++)
    disp_num(arr[i]);
}

void disp_num(uint8_t num) 
{
  for (int i = 0; i < 5; i++) 
  {
    for (int j = 0; j < 5; j++)
      setRow(j, numbers[num][j] << (i * 5));
    delay(200);
  }
}

void allNum() 
{
  for (int p = 0; p < 10; p++) 
  {
    disp_num(p);
    delay(10);
  }
}

// --- Animation Functions ---
// animateAll() – Plays a series of animations sequentially.
void animateAll() 
{
  reset();
  delay(500);
  uint8_t c = 3;
  testLeds();
  faces();
  while (c > 0) {
    cubeBorder();
    c--;
  }
  randLeds(100);

  disp_string(name1);
  reset();
  delay(500);
  disp_string(name2);
  reset();
  delay(500);
  disp_string(name3);
  reset();
  delay(500);

  sineWave3d();
  reset();
  helicopter();
  c = 7;
  while (c > 0) {
    sinewave();
    c--;
  }
  c = 2;
  while (c > 0) {
    rainFall();
    c--;
  }
  for (int i = 0; i < 5; i++) {
    setRow(i, 0x1FFFFFF);
    delay(500);
  }
  delay(500);
  allNum();
}

void sinewave()
{
  for (int i = 0; i < 5; i++) 
  {
    for (int j = 0; j < 5; j++)
      setAllFaces(sine2d[i][j], j);
    delay(180);
  }
}

// Helper mapping function (similar to Arduino's map)
long mapVal(long x, long in_min, long in_max, long out_min, long out_max) 
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// 3D Sine Wave Animation: Z = phase + sin(sqrt(x^2+y^2))
void sineWave3d() 
{
  int size = 5;
  float phase = -1.5;
  float z_val = 0;
  for (int t = 0; t < 15; t++) 
  {
    for (int i = 0; i < 8; i++) 
    {
      phase = millis() / 1000.0 * PI * 2;
      for (int x = 0; x < size; x++) 
      {
        for (int y = 0; y < size; y++) 
        {
          z_val = sin(phase + sqrt(pow(mapVal(x, 0, size - 1, -PI, PI), 2) +
                                   pow(mapVal(y, 0, size - 1, -PI, PI), 2)));
          z_val = mapVal((long)(z_val * 100), -100, 100, 0, size - 1);
          pixelSet(x, y, (int)z_val);
        }
      }
      delay(85);
      reset();
    }
  }
}


// cubeBorder()
// Displays cube borders (5x5x5, 3x3x3, and a single LED).
void cubeBorder() 
{
  // 5x5x5 cube border.
  reset();
  for (int i = 0; i < 5; i++) 
  {
    if (i == 0 || i == 4)
      setRow(i, 0x1FFFFFF);
    else
      setRow(i, (0x1100011) & 0x1FFFFFF);
  }
  delay(500);
  // 3x3x3 cube border.
  reset();
  setRow(1, 0x729c0);
  setRow(3, 0x729c0);
  setRow(2, 0x50140);
  delay(500);
  // 1x1x1 cube: Light a single LED.
  reset();
  pixelSet(2, 2, 2);
  delay(500);
}

// faces()
// A series of sweeping face animations.
void faces() 
{
  int count = 3, del = 100;
  // Bottom to Top.
  while (count > 0) 
  {
    for (int i = 0; i < 5; i++) 
    {
      reset();
      setRow(i, 0x1FFFFFF);
      delay(del);
    }
    count--;
  }
  // Top to Bottom.
  count = 3;
  while (count > 0) 
  {
    for (int i = 4; i >= 0; i--) 
    {
      reset();
      setRow(i, 0x1FFFFFF);
      delay(del);
    }
    count--;
  }

  // Back to Front and Front to Back.
  count = 3;
  while (count > 0) 
  {
    for (int i = 0; i < 5; i++) 
    {
      col_var = (i == 0) ? 0x1f : (col_var << 5);
      setAllRows(col_var);
      delay(del);
    }
    count--;
  }

  count = 3;
  while (count > 0) {
    for (int i = 0; i < 5; i++) {
      col_var = (i == 0) ? 0x1F00000 : (col_var >> 5);
      setAllRows(col_var);
      delay(del);
    }
    count--;
  }
  reset();
}

// randLeds()
// Lights random LEDs on the cube.
void randLeds(int del) 
{
  reset();
  for (int numLed = 0; numLed < 80; numLed++) 
  {
    pixelSet(random(0, 4), random(0, 4), random(0, 4));
    delay(del);
  }
}

// rainFall()
// Displays a falling LED effect.
void rainFall() 
{
  reset();
  uint8_t swap, pos, z = 4;
  for (int i = 0; i < 25; i++) 
  {
    pos = random(0, 24);
    swap = rand_cols[i];
    rand_cols[i] = rand_cols[pos];
    rand_cols[pos] = swap;
  }
  setRow(4, 0x1FFFFFF);
  for (int numLeds = 0; numLeds < 25; numLeds++) 
  {
    z = 4;
    delay(300);
    pixelDel(rand_cols[numLeds], z);
    for (z = 3; z >= 1; z--) 
    {
      pixelSet(rand_cols[numLeds], z);
      delay(20);
      pixelDel(rand_cols[numLeds], z);
    }
    pixelSet(rand_cols[numLeds], z);
    delay(80);
  }
  for (int numLeds = 0; numLeds < 25; numLeds++) 
  {
    z = 0;
    pixelDel(rand_cols[numLeds], z);
    for (z = 1; z < 4; z++) {
      pixelSet(rand_cols[numLeds], z);
      delay(20);
      pixelDel(rand_cols[numLeds], z);
    }
    pixelSet(rand_cols[numLeds], z);
    delay(80);
  }
  delay(700);
}

// testLeds()
// Sequentially lights each LED for testing.
void testLeds() 
{
  reset();
  for (int i = 0; i < 5; i++) 
  {
    for (int j = 0; j < 5; j++) 
    {
      for (int m = 0; m < 5; m++) 
      {
        pixelSet(j, m, i);
        delay(50);
      }
    }
  }
  delay(500);
}

// helicopter()
// Displays a helicopter/fan animation.
void helicopter() 
{
  for (uint8_t i = 0; i < 5; i++) 
  {
    setRow(i, heli[0] & 0x1FFFFFF);
    noInterrupts();
    col0State[i] = heli[0] & 1;
    interrupts();
    delay(150);
  }
  for (uint8_t i = 0; i < 24; i++) 
  {
    setAllRows(heli[i % 8] & 0x1FFFFFF);
    delay(250);
  }
  setAllRows(heli[0] & 0x1FFFFFF);
  delay(500);
  for (uint8_t i = 0; i < 5; i++) 
  {
    setRow(i, heliFull[0] & 0x1FFFFFF);
    noInterrupts();
    col0State[i] = heliFull[0] & 1;
    interrupts();
    delay(150);
  }
  for (uint8_t i = 0; i < 25; i++) 
  {
    setAllRows(heliFull[i % 4] & 0x1FFFFFF);
    delay(250);
  }
}

// disp()
// Dumps the current row register values to Serial.
void disp() 
{
  for (int i = 0; i < 5; i++)
    Serial.println(shiftReg[i]);
}

// reset() and On()
// Control functions to clear and set the cube.
void reset() 
{
  for (int i = 0; i < 5; i++) 
  {
    setRow(i, 0); // Clear all bits for row i.
  }
}

void On() 
{
  for (int i = 0; i < 5; i++) 
  {
    setRow(i, 0x1FFFFFF); // Set all 25 bits on.
  }
}
