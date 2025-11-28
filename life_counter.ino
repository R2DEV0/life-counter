#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Player 1 ---
const int P1_PLUS  = 27;
const int P1_MINUS = 28;

// --- Player 2 ---
const int P2_PLUS  = 0;
const int P2_MINUS = 29;

// --- Other ---
const int RESET_BTN         = 26;
const int STARTING_LIFE_BTN = 2;

// --- Timer Button ---
const int TIMER_BTN = 1; 

// OLED config
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Life
int p1 = 0;
int p2 = 0;
int startingLife = 0;

// Button state tracking
bool lastP1Plus  = HIGH;
bool lastP1Minus = HIGH;
bool lastP2Plus  = HIGH;
bool lastP2Minus = HIGH;
bool lastReset   = HIGH;
bool lastStart   = HIGH;
bool lastTimer   = HIGH;

// Timer
bool timerRunning = false;
unsigned long timerStart = 0;
unsigned long elapsed = 0;

void setup() {
  pinMode(P1_PLUS, INPUT_PULLUP);
  pinMode(P1_MINUS, INPUT_PULLUP);
  pinMode(P2_PLUS, INPUT_PULLUP);
  pinMode(P2_MINUS, INPUT_PULLUP);
  pinMode(RESET_BTN, INPUT_PULLUP);
  pinMode(STARTING_LIFE_BTN, INPUT_PULLUP);
  pinMode(TIMER_BTN, INPUT_PULLUP);

  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;);
  }

  display.clearDisplay();
  display.display();

  showLife();
}

void loop() {
  bool p1p = digitalRead(P1_PLUS);
  bool p1m = digitalRead(P1_MINUS);
  bool p2p = digitalRead(P2_PLUS);
  bool p2m = digitalRead(P2_MINUS);
  bool r   = digitalRead(RESET_BTN);
  bool s   = digitalRead(STARTING_LIFE_BTN);
  bool t   = digitalRead(TIMER_BTN);

  // --- Player 1 ---
  if (lastP1Plus == HIGH && p1p == LOW) { p1++; showLife(); }
  if (lastP1Minus == HIGH && p1m == LOW) { p1--; showLife(); }

  // --- Player 2 ---
  if (lastP2Plus == HIGH && p2p == LOW) { p2++; showLife(); }
  if (lastP2Minus == HIGH && p2m == LOW) { p2--; showLife(); }

  // --- RESET ---
  if (lastReset == HIGH && r == LOW) {
    p1 = startingLife;
    p2 = startingLife;
    showLife();
  }

  // --- STARTING LIFE CYCLE ---
  if (lastStart == HIGH && s == LOW) {
    if (startingLife == 0) startingLife = 20;
    else if (startingLife == 20) startingLife = 40;
    else startingLife = 0;

    p1 = startingLife;
    p2 = startingLife;
    showLife();
  }

  // --- TIMER LOGIC ---
  if (lastTimer == HIGH && t == LOW) {
    if (!timerRunning) {
      timerRunning = true;
      timerStart = millis();
    } else {
      timerRunning = false;
      elapsed = 0;
    }
    showLife();
  }

  // Update elapsed time while running
  if (timerRunning) {
    elapsed = millis() - timerStart;
    showLife();  // update screen live
  }

  // Save states
  lastP1Plus  = p1p;
  lastP1Minus = p1m;
  lastP2Plus  = p2p;
  lastP2Minus = p2m;
  lastReset   = r;
  lastStart   = s;
  lastTimer   = t;

  delay(20);
}

void showLife() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // P1 big on top
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("P1: ");
  display.print(p1);

  // P2 big below
  display.setCursor(0, 24);
  display.print("P2: ");
  display.print(p2);

  // --- TIMER on bottom ---
  display.setTextSize(1);
  display.setCursor(0, 52);

  unsigned long secs = elapsed / 1000;
  unsigned long mins = secs / 60;
  secs = secs % 60;

  // Format: MM:SS
  if (timerRunning) display.print("Timer: ");
  else display.print("Timer: ");

  if (mins < 10) display.print("0");
  display.print(mins);
  display.print(":");
  if (secs < 10) display.print("0");
  display.print(secs);

  display.display();
}