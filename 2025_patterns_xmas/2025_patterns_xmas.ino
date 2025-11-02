#include <FastLED.h>

#define DATA_PIN 7
#define BUTTON_PIN 2
#define WIDTH 8
#define HEIGHT 8
#define NUM_LEDS (WIDTH * HEIGHT)

CRGB leds[NUM_LEDS];

int currentPattern = 0;
bool buttonPressed = false;
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long lastUpdate = 0;

// ======== SETUP ========
void setup() {
  FastLED.addLeds<WS2812, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(20);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  FastLED.clear();
  FastLED.show();
}

// ======== MAIN LOOP ========
void loop() {
  checkButton();

  switch (currentPattern) {
    case 0: patternFill(); break; // simple, TODO switch color after each run
    case 1: patternRainbow(); break; //cool :)
    case 2: patternChase(); break;  // cool :)
    case 3: patternTwinkle(); break; //cool ¨)
    case 4: patternWave(); break; //cool ¨)
    case 5: patternRandomFill(); break; //cool 
    case 6: patternFire(); break; //nice
    case 7: patternDiagonalRainbow(); break; //cool 
    case 8: patternMeteor(); break; //nice
    case 9: patternRain(); break; //ok, but too much color ... 
    case 10: patternSwirl(); break; // ok
    case 11: patternSparkle(); break; //beautiful@
    case 12: patternMatrixCode(); break; // very cool!
    case 13: patternTreeGrow(); break; // nice :) 
    case 14: patternEdgeRace();break; //Good!
    case 15 : patternBreathingPulse() ; break; // cool, but would be cooler with read, white, blue shift
    case 16 : patternMazeEscape() ;break; // amazing!
    case 17: patternStardewHarvest();break; // Cool jetzt!
    // TODO add sokoban!
  }
}

// ======== BUTTON HANDLER ========
void checkButton() {
  bool reading = digitalRead(BUTTON_PIN);
  if (reading != lastButtonState) lastDebounceTime = millis();

  if ((millis() - lastDebounceTime) > 50) {
    if (reading == LOW && !buttonPressed) {
      buttonPressed = true;
      currentPattern = (currentPattern + 1) % 18;
      FastLED.clear();
    } else if (reading == HIGH) {
      buttonPressed = false;
    }
  }
  lastButtonState = reading;
}

// ======== PATTERN 1: Snake Fill ========
void patternFill() {
  static unsigned long lastUpdate = 0;
  static int i = 0;
  static CRGB currentColor = CRGB::Red;   // start color

  if (millis() - lastUpdate > 40) {
    lastUpdate = millis();

    leds[i] = currentColor;
    FastLED.show();

    i++;
    if (i >= NUM_LEDS) {
      // run finished: choose a new vivid color and reset
      i = 0;
      FastLED.clear();
      // random bright hue; full saturation & brightness
      currentColor = CHSV(random8(), 255, 255);
    }
  }
}
// ======== PATTERN 2: Rainbow ========
void patternRainbow() {
  static uint8_t offset = 0;
  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    offset++;

    // fade existing colors before drawing new ones
    fadeToBlackBy(leds, NUM_LEDS, 40); // higher = more fade per frame

    for (int i = 0; i < NUM_LEDS; i++) {
      leds[i] += CHSV((i * 4 + offset), 255, 255); // additive blend
    }
    FastLED.show();
  }
}
// ======== PATTERN 3: Chase (multi-runner, glow tails, color shift) ========
void patternChase() {
  // own timer so it doesn't fight other patterns using lastUpdate
  static unsigned long chaseLast = 0;

  // tunables
  const uint8_t  fadeAmt   = 35;   // trail fade per frame (higher = shorter tail)
  const uint8_t  tailLen   = 5;    // how many tail LEDs to draw behind each head
  const uint16_t baseDt    = 28;   // base frame rate (ms)
  const uint8_t  turboProb = 8;    // % chance to do a turbo step this frame (per runner)
  const uint8_t  flipProb  = 2;    // % chance to flip direction (per runner)

  // runners
  const uint8_t N = 3;
  static int16_t pos[N]  = {0, NUM_LEDS/3, (2*NUM_LEDS)/3};
  static int8_t  dir[N]  = {+1, -1, +1};
  static uint8_t hue0    = 0;  // base hue that drifts over time

  if (millis() - chaseLast < baseDt) return;
  chaseLast = millis();

  // fade all pixels to make a trail instead of clearing
  fadeToBlackBy(leds, NUM_LEDS, fadeAmt);

  // animate each runner
  for (uint8_t k = 0; k < N; k++) {
    // color shifts per runner for variety
    uint8_t headHue = hue0 + k * 64;

    // draw head
    if (pos[k] >= 0 && pos[k] < NUM_LEDS) {
      leds[pos[k]] = blend(leds[pos[k]], CHSV(headHue, 255, 255), 200);
    }

    // draw tail (dimming further from the head)
    for (uint8_t t = 1; t <= tailLen; t++) {
      int16_t p = pos[k] - dir[k] * t;  // tail goes opposite direction of movement
      if (p < 0 || p >= NUM_LEDS) break;
      uint8_t v = 255 - (t * (255 / (tailLen + 1)));
      leds[p] += CHSV(headHue, 200, v);
    }

    // tiny spark ahead of the head sometimes
    if (random8() < 30) {
      int16_t ahead = pos[k] + dir[k];
      if (ahead >= 0 && ahead < NUM_LEDS) leds[ahead] += CRGB(20,20,20);
    }

    // random chance to flip direction (bounce chaos)
    if (random8() < flipProb) dir[k] = -dir[k];

    // move (with occasional turbo = 2 steps)
    uint8_t step = (random8() < turboProb) ? 2 : 1;
    pos[k] += dir[k] * step;

    // bounce at ends
    if (pos[k] >= NUM_LEDS) {
      pos[k] = NUM_LEDS - 1 - (pos[k] - (NUM_LEDS - 1)); // reflect overflow
      dir[k] = -dir[k];
    } else if (pos[k] < 0) {
      pos[k] = -pos[k];  // reflect
      dir[k] = -dir[k];
    }
  }

  // drift the palette slowly
  hue0 += 1;

  FastLED.show();
}


// ======== PATTERN 4: Twinkle ========
void patternTwinkle() {
  if (millis() - lastUpdate > 40) {
    lastUpdate = millis();
    for (int i = 0; i < 4; i++) {
      leds[random(NUM_LEDS)] = CHSV(random(255), 200, 255);
    }
    fadeToBlackBy(leds, NUM_LEDS, 40);
    FastLED.show();
  }
}

// ======== PATTERN 5: Color Wave ========
void patternWave() {
  static uint8_t hue = 0;
  if (millis() - lastUpdate > 50) {
    lastUpdate = millis();
    hue++;
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        int i = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        leds[i] = CHSV(hue + (y * 16), 255, 255);
      }
    }
    FastLED.show();
  }
}

// ======== PATTERN 6: Random Fill ========
void patternRandomFill() {
  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    leds[random(NUM_LEDS)] = CHSV(random(255), 255, 255);
    fadeToBlackBy(leds, NUM_LEDS, 10);
    FastLED.show();
  }
}

// ======== PATTERN 7: Fire ========
void patternFire() {
  static byte heat[HEIGHT][WIDTH];
  if (millis() - lastUpdate > 40) {
    lastUpdate = millis();

    // Cool down
    for (int y = 0; y < HEIGHT; y++)
      for (int x = 0; x < WIDTH; x++)
        heat[y][x] = qsub8(heat[y][x], random(0, 15));

    // Heat rises
    for (int y = HEIGHT - 1; y >= 2; y--)
      for (int x = 0; x < WIDTH; x++)
        heat[y][x] = (heat[y - 1][x] + heat[y - 2][x] + heat[y - 2][x]) / 3;

    // Sparks at bottom
    for (int x = 0; x < WIDTH; x++)
      if (random(255) < 90)
        heat[0][x] = qadd8(heat[0][x], random(160, 255));

    // Convert to colors
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        CRGB color = HeatColor(heat[y][x]);
        int i = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        leds[i] = color;
      }
    }
    FastLED.show();
  }
}

// ======== PATTERN 8: Diagonal Rainbow ========
void patternDiagonalRainbow() {
  static uint8_t offset = 0;
  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    offset++;
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        uint8_t hue = (x * 10 + y * 10 + offset);
        int i = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        leds[i] = CHSV(hue, 255, 255);
      }
    }
    FastLED.show();
  }
}

// ======== PATTERN 9: Meteor ========
void patternMeteor() {
  static int pos = 0;
  static int dir = 1;
  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    fadeToBlackBy(leds, NUM_LEDS, 40);
    leds[pos] = CRGB::White;
    FastLED.show();
    pos += dir;
    if (pos >= NUM_LEDS - 1 || pos <= 0) dir = -dir;
  }
}

// ======== PATTERN 10: Rain ========
void patternRain() {
  if (millis() - lastUpdate > 50) {
    lastUpdate = millis();
    fadeToBlackBy(leds, NUM_LEDS, 40);
    for (int x = 0; x < WIDTH; x++) {
      if (random(255) < 50) {
        int i = x;  // top row
        leds[i] = CHSV(160, 255, 255);
      }
    }
    for (int y = HEIGHT - 1; y > 0; y--) {
      for (int x = 0; x < WIDTH; x++) {
        int from = ((y - 1) % 2 == 0) ? (y - 1) * WIDTH + x : (y - 1) * WIDTH + (WIDTH - 1 - x);
        int to   = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        leds[to] = leds[from];
      }
    }
    FastLED.show();
  }
}

// ======== PATTERN 11: Swirl ========
void patternSwirl() {
  static uint8_t t = 0;
  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    t++;
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        uint8_t hue = sin8(x * 16 + t) + cos8(y * 16 + t);
        int i = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        leds[i] = CHSV(hue, 255, 255);
      }
    }
    FastLED.show();
  }
}

// ======== PATTERN 12: Sparkle ========
void patternSparkle() {
  if (millis() - lastUpdate > 20) {
    lastUpdate = millis();
    fadeToBlackBy(leds, NUM_LEDS, 30);
    if (random(255) < 100) leds[random(NUM_LEDS)] = CRGB::White;
    FastLED.show();
  }
}

// ======== PATTERN 13: Matrix Code ========
void patternMatrixCode() {
  if (millis() - lastUpdate > 50) {
    lastUpdate = millis();
    fadeToBlackBy(leds, NUM_LEDS, 50);
    for (int x = 0; x < WIDTH; x++) {
      if (random(255) < 30) {
        int i = x; // top pixel
        leds[i] = CHSV(100, 255, 255);
      }
    }
    for (int y = HEIGHT - 1; y > 0; y--) {
      for (int x = 0; x < WIDTH; x++) {
        int from = ((y - 1) % 2 == 0) ? (y - 1) * WIDTH + x : (y - 1) * WIDTH + (WIDTH - 1 - x);
        int to   = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        leds[to] = leds[from];
      }
    }
    FastLED.show();
  }
}

void patternLeafGrow() {
  static uint8_t step = 0;
  static const uint8_t leafPixels[] = {
    27, 28, 35, 36, 26, 29, 34, 37,
    18, 19, 20, 30, 33, 38, 39, 40,
    10, 11, 12, 13, 17, 42, 43, 44
  };
  static const uint8_t leafCount = sizeof(leafPixels);

  if (millis() - lastUpdate > 80) {
    lastUpdate = millis();
    if (step < leafCount) {
      leds[leafPixels[step]] = CHSV(96, 255, 255); // green
      FastLED.show();
      step++;
    } else {
      // once done, shimmer gently
      for (int i = 0; i < leafCount; i++) {
        if (random(100) < 5)
          leds[leafPixels[i]] = CHSV(96, 180 + random(75), 200 + random(55));
      }
      FastLED.show();
    }
  }
}


void patternStreetCar() {
  static int x = 0;         // car x position
  static int dir = 1;       // 1 = right, -1 = left
  const int roadStart = 3;  // start row of road
  const int roadEnd = 4;    // end row of road

  // Update position every 100ms
  if (millis() - lastUpdate > 100) {
    lastUpdate = millis();
    x += dir;
    if (x >= WIDTH - 1 || x <= 0) dir = -dir;
  }

  // Clear all LEDs
  FastLED.clear();

  // Draw the road (middle rows)
  for (int y = roadStart; y <= roadEnd; y++) {
    for (int i = 0; i < WIDTH; i++) {
      int idx = (y % 2 == 0) ? y * WIDTH + i : y * WIDTH + (WIDTH - 1 - i);
      leds[idx] = CRGB(80, 80, 80);  // grey road
    }
  }

  // Draw dust behind car
  for (int d = 1; d <= 2; d++) {  // 2 pixels long trail
    int dustX = x - d * dir;
    if (dustX >= 0 && dustX < WIDTH) {
      for (int y = roadStart; y <= roadEnd; y++) {
        int idx = (y % 2 == 0) ? y * WIDTH + dustX : y * WIDTH + (WIDTH - 1 - dustX);
        leds[idx] = CRGB(40, 40, 40); // darker grey dust
      }
    }
  }

  // Draw car (blue)
  for (int y = roadStart; y <= roadEnd; y++) {
    int idx = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
    leds[idx] = CRGB::Blue;
  }

  FastLED.show();
}

void patternEdgeRace() {
  static unsigned long lastMove = 0;
  static int positions[3] = {0, 8, 16};  // starting positions
  static CRGB colors[3] = {CRGB::Red, CRGB::Green, CRGB::Blue};
  static CRGB centerColor = CRGB::Black;

  // Define outer edge of 8×8 matrix (zigzag layout)
  const uint8_t edge[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    15, 23, 31, 39, 47, 55, 63,
    62, 61, 60, 59, 58, 57, 56,
    48, 40, 32, 24, 16, 8
  };
  const uint8_t edgeCount = sizeof(edge);

  const int whitePos = 0;  // stationary finish line

  // --- clear and draw the yellow track
  FastLED.clear();
  for (uint8_t i = 0; i < edgeCount; i++) {
    leds[edge[i]] = CRGB(150, 150, 0);  // yellow track
  }

  // --- draw the fixed white pixel
  leds[edge[whitePos]] = CRGB::White;

  // --- draw cars
  for (int i = 0; i < 3; i++) {
    leds[edge[positions[i]]] = colors[i];
  }

  // --- draw a 4×4 center block with the current color
  // This covers rows 2–5 and columns 2–5 on an 8×8 grid
  for (int y = 2; y < 6; y++) {
    for (int x = 2; x < 6; x++) {
      int idx;
      if (y % 2 == 0)
        idx = y * 8 + x;
      else
        idx = y * 8 + (7 - x);  // handle zigzag wiring
      leds[idx] = centerColor;
    }
  }

  FastLED.show();

  // --- movement timing and logic
  if (millis() - lastMove > 80) {
    lastMove = millis();

    // move cars
    for (int i = 0; i < 3; i++) {
      if (random(100) < 80)
        positions[i] = (positions[i] + 1) % edgeCount;
    }

    // chance for overtaking (extra move)
    if (random(100) < 15) {
      int fast = random(3);
      positions[fast] = (positions[fast] + 1) % edgeCount;
    }

    // trigger center color when a car hits the white pixel
    for (int i = 0; i < 3; i++) {
      if (positions[i] == whitePos) {
        centerColor = colors[i];
      }
    }
  }
}

void patternTreeGrow() {
  // --- timing & state
  static unsigned long lastUpdate = 0;      // shared small timer
  static int  growthStage = 0;              // trunk height grown so far
  static bool treeFullyGrown = false;
  static uint8_t leafHue = 96;              // 96=green -> ~25=brown/orange
  static unsigned long phaseTimer = 0;      // phase timing anchor
  static bool leavesFalling = false;

  // --- parameters
  const int treeX = 3;        // trunk column (2 px wide at x=3,4)
  const int maxHeight = 4;    // trunk grows 4 pixels tall
  const int growDelay = 500;  // ms per trunk growth step
  const int fadeDelay = 300;  // ms per hue step during canopy fade
  const uint8_t fallStartHue = 45; // start spawning falling leaves when <= this hue

  // --- LONGER FALL tuning
  const uint16_t fallTick     = 170;  // slower updates = longer fall
  const uint8_t  fallSpeedPct = 55;   // % chance a leaf moves down on a tick
  const uint8_t  fadePerStep  = 3;    // gentle fade
  const uint16_t fallPhaseMs  = 6500; // total fall phase duration

  // --- FALL BAND (restrict leaves to the middle)
  const int MID_LEFT  = treeX - 2;    // inclusive
  const int MID_RIGHT = treeX + 3;    // inclusive
  // safety clamp to panel bounds
  const int CLAMP_LEFT  = (MID_LEFT  < 0) ? 0 : MID_LEFT;
  const int CLAMP_RIGHT = (MID_RIGHT > WIDTH-1) ? WIDTH-1 : MID_RIGHT;

  // --- falling leaves system (simple particles)
  const uint8_t MAX_LEAVES = 12;
  static unsigned long lastFallStep = 0;
  static bool flInit = false;
  static int8_t  leafX[MAX_LEAVES];
  static int8_t  leafY[MAX_LEAVES];
  static int8_t  leafDX[MAX_LEAVES];
  static uint8_t leafBright[MAX_LEAVES];
  static uint8_t leafActive[MAX_LEAVES];    // 0/1

  if (!flInit) {
    for (uint8_t i=0;i<MAX_LEAVES;i++) leafActive[i]=0;
    flInit = true;
  }

  // --- mapping helper (STRAIGHT layout)
  auto idx = [&](int x, int y) -> int {
    return y * WIDTH + x;
  };

  // --- helpers for particles
  auto spawnLeaf = [&](){
    // spawn ONLY inside middle band and inside canopy rows (0..3)
    int x = random(CLAMP_LEFT, CLAMP_RIGHT + 1);
    int y = random(0, 4);

    for (uint8_t i=0;i<MAX_LEAVES;i++){
      if (!leafActive[i]) {
        leafActive[i]  = 1;
        leafX[i]       = x;
        leafY[i]       = y;
        // no sideways drift (falls straight down)
        leafDX[i]      = 0;
        leafBright[i]  = 200;             // visible at start
        break;
      }
    }
  };

  auto updateLeaves = [&](){
    if (millis() - lastFallStep < fallTick) return;
    lastFallStep = millis();

    for (uint8_t i=0;i<MAX_LEAVES;i++){
      if (!leafActive[i]) continue;

      // (No sideways wiggle; drift is disabled)

      // probabilistic downward step -> slower fall
      if (leafY[i] < HEIGHT-1) {
        if (random(100) < fallSpeedPct) {
          leafY[i] += 1;
        }
      } else {
        leafActive[i] = 0; // ground
      }

      // slower fade so leaves stay visible longer
      if (leafBright[i] > fadePerStep) leafBright[i] -= fadePerStep;
      else leafBright[i] = 0;
    }

    // spawn a few while in falling phase (limited density)
    if (leavesFalling) {
      if (random(100) < 50) spawnLeaf();
      if (random(100) < 15) spawnLeaf();
    }
  };

  // ---- draw
  FastLED.clear();

  // trunk (dark wood)
  for (int y = HEIGHT - 1; y >= HEIGHT - growthStage; y--) {
    leds[idx(treeX,     y)] = CRGB(70, 25, 0);
    leds[idx(treeX + 1, y)] = CRGB(70, 25, 0);
  }

  // canopy (top)
  if (treeFullyGrown) {
    for (int x = treeX - 2; x <= treeX + 3; x++) {
      for (int y = 0; y <= 3; y++) {
        if (x >= 0 && x < WIDTH) {
          CRGB color = CHSV(leafHue, 200, 255);
          if (leavesFalling) color.nscale8_video(180); // slightly dim once falling
          leds[idx(x, y)] = color;
        }
      }
    }
  }

  // falling leaves (only in middle band) — MATCH canopy hue
  for (uint8_t i=0;i<MAX_LEAVES;i++){
    if (!leafActive[i]) continue;
    CRGB c = CHSV(leafHue, 200, leafBright[i]); // match current canopy hue
    leds[idx(leafX[i], leafY[i])] = c;
  }

  FastLED.show();

  // ---- state updates

  // growth
  if (!treeFullyGrown && millis() - lastUpdate > growDelay) {
    lastUpdate = millis();
    if (growthStage < maxHeight) {
      growthStage++;
    } else {
      treeFullyGrown = true;
      phaseTimer = millis(); // start fade phase
    }
  }

  // fade canopy from green to brown, then start falling
  if (treeFullyGrown && !leavesFalling && millis() - phaseTimer > fadeDelay) {
    phaseTimer = millis();
    if (leafHue > 25) leafHue--; // fade toward brown
    if (leafHue <= fallStartHue) {
      leavesFalling = true;
      // seed a few inside the middle band
      for (uint8_t k=0;k<3;k++) spawnLeaf();
      phaseTimer = millis(); // start fall timer
    }
  }

  // falling leaves phase
  if (leavesFalling) {
    updateLeaves();

    if (millis() - phaseTimer > fallPhaseMs) {
      // ===== CLEAN RESET (avoid hue blip) =====
      leavesFalling  = false;
      treeFullyGrown = false;
      growthStage    = 0;
      leafHue        = 96;
      for (uint8_t i=0;i<MAX_LEAVES;i++) leafActive[i] = 0;

      // Reset timers so next frame doesn't use stale deltas
      unsigned long now = millis();
      lastUpdate   = now;
      phaseTimer   = now;
      lastFallStep = now;

      // Clear immediately and skip any further drawing this loop
      FastLED.clear(true);
      FastLED.show();
      return;
    }
  }
}






void patternBreathingPulse() {
  static unsigned long lastUpdate = 0;
  static int frame = 0;

  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    frame++;

    // center of the 8×8 matrix
    const float cx = (WIDTH - 1) / 2.0;
    const float cy = (HEIGHT - 1) / 2.0;

    // breathing phase (-1 to 1)
    float phase = sin(frame * 0.07);  // adjust speed
    float radius = 1.0 + 3.5 * (phase + 1.0) / 2.0;  // expand/shrink radius: 1→4.5

    // hue shift between blue (160) and red (0)
    uint8_t hue = map(phase * 100, -100, 100, 160, 0);

    FastLED.clear();

    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        int i = (y % 2 == 0) ? y * WIDTH + x : y * WIDTH + (WIDTH - 1 - x);
        float dist = sqrt((x - cx) * (x - cx) + (y - cy) * (y - cy));

        // brightness fades by distance from current radius
        float fade = 1.0 - fabs(dist - radius) / 3.0;
        if (fade < 0) fade = 0;

        leds[i] = CHSV(hue, 255, fade * 255);
      }
    }

    FastLED.show();
  }
}

void patternMazeEscape() {
  static unsigned long lastUpdate = 0;
  static int step = 0;

  // Straight (non-zigzag) mapping
  auto idx = [&](int x, int y) -> int {
    return y * WIDTH + x;
  };


  // --- Maze layout (1 = wall, 0 = path)
  const uint8_t maze[8][8] = {
    {1,1,1,1,1,1,1,1},
    {1,0,0,0,1,0,0,1},
    {1,1,1,0 ,1,0,1,1},
    {1,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,0,1},
    {1,0,0,0,0,1,0,1},
    {1,1,1,1,0,1,0,1},
    {1,1,1,1,1,1,0,1} // Exit at (6,7)
  };


  const uint8_t path[][2] = {
    {1,1},{2,1},{3,1},{3,2},{3,3},{4,3},{5,3},
    {5,2},{5,1},{6,1},{5,1},{5,2},{5,3}, // dead end top right
    {4,3},{3,3},{2,3},{1,3},{1,4},{1,5},{2,5},{3,5},{4,5},{4,6},{4,5},{3,5},{2,5},{1,5},{1,4},{1,3},{2,3},{3,3},{4,3},{5,3}, //Dead end bottom left
    {6,3},
    {6,4},{6,5},{6,6},{6,7}
  };
  const int pathLen = sizeof(path) / sizeof(path[0]);

  if (millis() - lastUpdate > 150) {
    lastUpdate = millis();
    FastLED.clear();

    // Draw walls
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (maze[y][x] == 1)
          leds[idx(x, y)] = CRGB(40, 40, 40);  // grey walls
      }
    }

    // Draw trail
    for (int p = 0; p < step && p < pathLen; p++) {
      int x = path[p][0];
      int y = path[p][1];
      leds[idx(x, y)] = CRGB(0, 80, 255);  // blue trail
    }

    // Draw player
    if (step < pathLen) {
      int x = path[step][0];
      int y = path[step][1];
      leds[idx(x, y)] = CRGB(255, 255, 255);  // white player
      step++;
    } else {
      // reached exit
      for (int i = 0; i < NUM_LEDS; i++) leds[i] = CRGB::Green;
      FastLED.show();
      delay(400);
      step = 0;
    }

    FastLED.show();
  }
}


void patternSokobanLevel1() {

  // unfinished ... reference https://ksokoban.online/Microban%20(easy)/3
  static unsigned long lastUpdate = 0;
  static int step = 0;

  // your panel is straight (NOT zigzag)
  auto idx = [&](int x, int y) -> int {
    return y * WIDTH + x;
  };

  // --- Map (1=wall, 0=floor). Outer border + interior pillars to resemble the screenshot
  const uint8_t map[8][8] = {
    {1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1}, // left 2×2-ish pillar feel
    {1,1,0,0,1,1,1,1},
    {1,0,0,0,0,0,3,0}, // right-column barrier feel
    {1,0,1,0,0,1,3,0},
    {1,0,2,0,2,1,4,0},
    {1,1,1,1,1,1,1,1}
  };

  // two goals (green) on the “floor” near the left/center (like the screenshot)
  const uint8_t goals[2][2] = { {2,6}, {4,6} };
  const int numGoals = 2;

  // boxes start near the right, separated vertically (evokes the stacked look but solvable on 8×8)
  static int boxes[2][2] = { {5,4}, {5,5} };

  // player starts at lower right bay
  static int px = 6, py = 6;

  // ----- Scripted solution as relative moves (dx, dy) -----
  // Plan:
  // 1) Push lower box (5,5) left towards (4,5), then down to (4,6) goal.
  // 2) Go up behind the upper box (5,4), push it left, then down to (2,6) goal.
  const int moves[][2] = {
    // get to the right of lower box and push it left
    {-1,0}, {-1,0},      // px: 6,6 -> 5,6 -> 4,6  (walk to corridor)
    {1,0},               // back to 5,6
    {0,-1},              // 5,5 (behind lower box)
    {-1,0}, {-1,0},      // push box from (5,5)->(4,5)->(3,5)

    // go around to push it down to the goal row
    {0,1}, {1,0}, {1,0}, // step around back to the right side
    {0,-1},              // up to (5,4)
    {-1,0},              // push upper box (5,4)->(4,4) one step for space
    {0,1}, {0,1},        // down to (4,6) lane
    {1,0},               // to the right of the lower box trail
    {-1,0}, {-1,0},      // finish pushing lower box to (4,6) goal

    // now route to upper box and bring it to the left goal
    {1,0}, {1,0}, {0,-1}, {0,-1}, // climb back up right side
    {-1,0},                       // push upper box again to (3,4)
    {0,1}, {0,1},                 // come down to row 6 lane
    {-1,0}, {-1,0}                // push it across to (2,6) goal
  };
  const int numMoves = sizeof(moves)/sizeof(moves[0]);

  // --- tiny push helper (tries to push a box if you walk into it)
  auto tryPush = [&](int nx, int ny, int dx, int dy) -> bool {
    for (int b = 0; b < 2; b++) {
      if (boxes[b][0] == nx && boxes[b][1] == ny) {
        int bx2 = boxes[b][0] + dx;
        int by2 = boxes[b][1] + dy;
        if (map[by2][bx2] == 0) {         // floor?
          // no other box there?
          bool occupied = false;
          for (int k=0;k<2;k++) if (k!=b && boxes[k][0]==bx2 && boxes[k][1]==by2) occupied = true;
          if (!occupied) { boxes[b][0]=bx2; boxes[b][1]=by2; return true; }
        }
        return false; // blocked push
      }
    }
    return true; // no box — just a walk
  };

  if (millis() - lastUpdate > 220) {
    lastUpdate = millis();
    FastLED.clear();

    // draw walls
    for (int y=0;y<8;y++)
      for (int x=0;x<8;x++)
        if (map[y][x]==1) leds[idx(x,y)] = CRGB(40,40,40);

    // draw goals
    for (int g=0; g<numGoals; g++)
      leds[idx(goals[g][0], goals[g][1])] = CRGB(0,120,0);

    // draw boxes
    for (int b=0;b<2;b++)
      leds[idx(boxes[b][0], boxes[b][1])] = CRGB(255,150,0);

    // execute one step
    if (step < numMoves) {
      int dx = moves[step][0];
      int dy = moves[step][1];
      int nx = px + dx;
      int ny = py + dy;

      // wall check
      if (map[ny][nx] == 0) {
        // push check (if a box is in the target tile)
        bool ok = tryPush(nx, ny, dx, dy);
        if (ok) { px = nx; py = ny; }
      }
      step++;
    } else {
      // level complete flash if both boxes on goals
      bool onGoals = true;
      for (int b=0;b<2;b++) {
        bool here=false;
        for (int g=0; g<numGoals; g++)
          if (boxes[b][0]==goals[g][0] && boxes[b][1]==goals[g][1]) here=true;
        onGoals &= here;
      }
      if (onGoals) {
        for (int i=0;i<NUM_LEDS;i++) leds[i]=CRGB::Green;
        FastLED.show();
        delay(700);
      }
      // reset to start
      boxes[0][0]=5; boxes[0][1]=4;
      boxes[1][0]=5; boxes[1][1]=5;
      px=6; py=6; step=0;
    }

    // draw player last (white)
    leds[idx(px,py)] = CRGB::White;
    FastLED.show();
  }
}
void patternStardewHarvest() {
  // ===== timing =====
  static unsigned long lastUpdate = 0;
  const uint16_t dt = 110;

  // ===== layout =====
  const int rowY1 = 5;                 // upper crop row
  const int rowY2 = 6;                 // lower crop row
  const int pathY = rowY2 + 1;         // walking lane (y = 7)
  const int plantXs[5] = {1,2,3,4,5};  // 5 columns per row
  const int numPlants = 10;

  const int boxX = 6, boxY = 2;        // 2x2 shipping box
  const int depositX = boxX - 1;       // stand LEFT of box
  const int depositY = boxY + 1;       // on its bottom edge

  // straight mapping (top-left origin, left->right each row)
  auto idx = [&](int x, int y) -> int { return y * WIDTH + x; };

  // ===== state =====
  enum Phase { WALK_TO_PLANT, HARVEST, FIND_NEXT_OR_BOX, WALK_TO_BOX, DEPOSIT, REGROW };
  static Phase phase = WALK_TO_PLANT;

  // plant list (serpentine): bottom row L→R = 1..5, top row R→L = 10..6
  static int pxs[numPlants], pys[numPlants];
  static bool init = false;
  if (!init) {
    int k = 0;
    for (int i = 0; i < 5; i++) { pxs[k] = plantXs[i]; pys[k] = rowY2; k++; }   // 1..5
    for (int i = 4; i >= 0; i--) { pxs[k] = plantXs[i]; pys[k] = rowY1; k++; }  // 10..6
    init = true;
  }

  static bool ripe[numPlants] = {true,true,true,true,true,true,true,true,true,true};
  static int  target = 0;
  static int  playerX = plantXs[0], playerY = pathY; // start at bottom lane, left
  static uint8_t flash = 0;

  // INVENTORY: number of harvested crops carried
  static uint8_t carryCount = 0;        // 0..10
  const uint8_t carryMax = WIDTH;       // bar capped to panel width

  auto belowY = [&](int i){ int y = pys[i] + 1; return (y < HEIGHT) ? y : (HEIGHT-1); };

  if (millis() - lastUpdate < dt) return;
  lastUpdate = millis();

  // ===== DRAW =====
  FastLED.clear();

  // soil strips
  for (int x=0;x<WIDTH;x++) {
    leds[idx(x,rowY1)] = CRGB(30,15,0);
    leds[idx(x,rowY2)] = CRGB(30,15,0);
  }

  // plants: green if ripe, brown if harvested
  for (int i=0;i<numPlants;i++)
    leds[idx(pxs[i], pys[i])] = ripe[i] ? CRGB(0,120,0) : CRGB(80,40,0);

  // shipping box (2x2). Flash during deposit
  CRGB crate = (phase==DEPOSIT && (flash & 1)) ? CRGB(255,220,60) : CRGB(90,60,10);
  leds[idx(boxX,   boxY  )] = crate;
  leds[idx(boxX+1, boxY  )] = crate;
  leds[idx(boxX,   boxY+1)] = crate;
  leds[idx(boxX+1, boxY+1)] = crate;

  // inventory bar (top row y=0)
  int barLen = carryCount;
  if (barLen > carryMax) barLen = carryMax;
  for (int x=0; x<barLen; x++) leds[idx(x,0)] = CRGB(255,210,0);

  // player
  leds[idx(playerX, playerY)] = CRGB::White;

  FastLED.show();

  // ===== helpers =====
  auto goX = [&](int tx) { if (playerX < tx) playerX++; else if (playerX > tx) playerX--; else return true; return false; };
  auto goY = [&](int ty) { if (playerY < ty) playerY++; else if (playerY > ty) playerY--; else return true; return false; };
  auto goTo = [&](int tx, int ty) { if (!goX(tx)) return false; if (!goY(ty)) return false; return true; };
  auto allHarvested = [&](){ for (int i=0;i<numPlants;i++) if (ripe[i]) return false; return true; };

  // ===== LOGIC =====
  switch (phase) {
    case WALK_TO_PLANT: {
      int tx = pxs[target];
      int ty = belowY(target);          // stand ONE tile below the plant
      if (goTo(tx,ty)) { phase = HARVEST; flash = 2; }
    } break;

    case HARVEST: {
      if (flash>0) { flash--; }
      else {
        if (ripe[target]) {
          ripe[target] = false;         // harvest
          if (carryCount < carryMax) carryCount++; // add to inventory bar
        }
        phase = FIND_NEXT_OR_BOX;
      }
    } break;

    case FIND_NEXT_OR_BOX: {
      int next = -1;
      for (int i=0;i<numPlants;i++) if (ripe[i]) { next=i; break; }
      if (next >= 0) { target = next; phase = WALK_TO_PLANT; }
      else { phase = WALK_TO_BOX; }  // finished → direct to box
    } break;

    case WALK_TO_BOX: {
      // DIRECT path: only move RIGHT (x++) and UP (y--)
      if (playerX < depositX) {
        playerX++;
      } else if (playerY > depositY) {
        playerY--;
      } else {
        // flash length = max(8, carryCount*2) without std::max
        uint8_t desired = (uint8_t)(carryCount * 2);
        flash = (desired > 8) ? desired : 8;
        phase = DEPOSIT;
      }
    } break;

    case DEPOSIT: {
      // Flash and drop one item from inventory every 2 ticks
      if (flash > 0) {
        if (((flash & 1) == 0) && carryCount > 0) carryCount--;
        flash--;
      } else {
        phase = REGROW;
      }
    } break;

    case REGROW: {
      // go back to start (bottom lane), regrow all, reset inventory, restart
      if (!goY(pathY)) break;
      if (!goX(plantXs[0])) break;
      for (int i=0;i<numPlants;i++) ripe[i] = true;
      target = 0;
      carryCount = 0;
      phase = WALK_TO_PLANT;
    } break;
  }
}
