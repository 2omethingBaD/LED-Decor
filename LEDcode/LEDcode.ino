#include <EEPROM.h>

#define ir_pin 3
#define photo_pin A1
#define red_pin 4
#define green_pin 0
#define blue_pin 1

// ---------- Pattern / LED state ----------
uint8_t pattern_counter = 0;  // 0 = solid, 1=jump3, 2=jump7, 3=fade3, 4=fade7, 5=flash, 6=candle, 7=breath, 8=twinkle
bool is_on = false;
bool is_auto = false;
unsigned int all_brightness = 255;
uint8_t r = 255;
uint8_t g = 255;
uint8_t b = 255;

unsigned long last_auto_update = 0;
const unsigned long auto_update_interval = 100; // ms between brightness updates

unsigned long last_pattern_update = 0;
uint8_t pattern_index = 0;

uint8_t fadeStep = 0;
const uint8_t fadeMaxStep = 80; // more steps = smoother/slower fade

// Simple state for flash pattern
bool flashState = false; // false = off, true = on(color)

// Pattern timing control
unsigned long pattern_speed = 300;      // current interval (ms) for patterns
const unsigned long SPEED_JUMP_DEFAULT  = 300;
const unsigned long SPEED_FADE_DEFAULT  = 30;
const unsigned long SPEED_FLASH_DEFAULT = 100;
const unsigned long SPEED_MIN           = 20;
const unsigned long SPEED_MAX           = 1000;

bool pattern_paused = false; // true = freeze animation on current frame

// Breathing pattern state
uint8_t breathPhase = 0;

// ---------- DIY preset saving ----------
const uint8_t PRESET_MAGIC = 0xA5;  // marker for valid preset

struct Preset 
{
  uint8_t magic;
  uint8_t pattern_counter;
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t brightness;   // all_brightness mapped to 0–255
  uint16_t speed;       // pattern_speed (ms)
};

const int PRESET_SIZE = sizeof(Preset);
const int NUM_PRESETS = 6;

// Use this IR code as "DIY SAVE" key (pink button)
const int DIY_SAVE_KEY_CODE = 18608;

// DIY save mode + indicator
bool diySaveMode = false; // true = next DIY button press will SAVE instead of LOAD
bool diyBlinkState = false;
unsigned long last_diyBlink = 0;
const unsigned long diyBlinkInterval = 250; // ms for programming blink

// ---------- Rainbow / pattern colors ----------
const uint8_t fadeColors[][3] = 
{
  {255,   0,   0}, // Red
  {255,  80,   0}, // Orange
  {255, 255,   0}, // Yellow
  {  0, 255,   0}, // Green
  {  0, 255, 255}, // Cyan
  {  0,   0, 255}, // Blue
  {128,   0, 255}, // Purple
  {255,   0, 128}  // Magenta-pink
};
const uint8_t fadeColorsCount = sizeof(fadeColors) / sizeof(fadeColors[0]);

// ---------- Forward declarations ----------
void savePreset(uint8_t slot);
bool loadPreset(uint8_t slot);
void applyPreset(const Preset &p);
void setColorFromWheel(uint8_t pos);
void brighter();
void dimmer();
void redBrighter();
void greenBrighter();
void blueBrighter();
void redDimmer();
void greenDimmer();
void blueDimmer();
void updateLeds();
int getIrKey();


void setup()
{
  pinMode(ir_pin, INPUT);
  pinMode(red_pin, OUTPUT);
  pinMode(green_pin, OUTPUT);
  pinMode(blue_pin, OUTPUT);

  // Seed RNG for candle / twinkle
  randomSeed(analogRead(photo_pin));
}


void loop()
{
  int key = getIrKey();

  switch (key) 
  {
    // power toggle
    case 16568: 
      pattern_counter = 0; 
      pattern_paused = false;
      is_on = !is_on;
      updateLeds();
      break;
    
    // red
    case 22688: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 255;
      g = 0;
      b = 0;
      updateLeds();
      break;

    // green
    case 22943: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 0;
      g = 255;
      b = 0;
      updateLeds();
      break;

    // blue
    case 17843: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 0;
      g = 0;
      b = 255;
      updateLeds();
      break;

    // white
    case 17588: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 255;
      g = 255;
      b = 255;
      updateLeds();
      break;

    // dark orange (255, 10, 0)
    case 21668: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 255;
      g = 10;
      b = 0;
      updateLeds();
      break;

    // light green (0, 150, 10)
    case 21923: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 0;
      g = 150;
      b = 10;
      updateLeds();
      break;

    // light blue (0, 20, 150)
    case 18863: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 0;
      g = 20;
      b = 150;
      updateLeds();
      break;
    
    // dark pink (255, 10, 20)
    case 20648: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 255;
      g = 10;
      b = 20;
      updateLeds();
      break;

    // green blue (0, 110, 150)
    case 20903: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 0;
      g = 110;
      b = 150;
      updateLeds();
      break;

    // dark blue (5, 5, 140)
    case 19883: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 5;
      g = 5;
      b = 140;
      updateLeds();
      break;

    // orange (204, 20, 0)
    case 7388: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 204;
      g = 20;
      b = 0;
      updateLeds();
      break;

    // seafoam green (147, 240, 190)
    case 7643: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 147;
      g = 240;
      b = 190;
      updateLeds();
      break;  

    // dark purple (50, 10, 255)
    case 7898: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 50;
      g = 10;
      b = 255;
      updateLeds();
      break;  

    // yellow (200, 150, 0)
    case 6368: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 200;
      g = 150;
      b = 0;
      updateLeds();
      break;   

    // dark seafoam green (31, 181, 122)
    case 6623: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 31;
      g = 181;
      b = 122;
      updateLeds();
      break;  

    // purple (128, 0, 128)
    case 6878: 
      pattern_counter = 0; 
      pattern_paused = false;
      r = 128;
      g = 0;
      b = 128;
      updateLeds();
      break; 

    // master dimmer up (manual) - disabled while auto is on
    case 23708:
      if (!is_auto)
        brighter();
      break;

    // master dimmer down (manual) - disabled while auto is on
    case 23963:
      if (!is_auto)
        dimmer();
      break;  

    // RED-ONLY brightness up
    case 5348:
      redBrighter();
      break;    

    // GREEN-ONLY brightness up
    case 5603:
      greenBrighter();
      break;     

    // BLUE-ONLY brightness up
    case 5858:
      blueBrighter();
      break;  

    // RED-ONLY brightness down
    case 4328:
      redDimmer();
      break;   

    // GREEN-ONLY brightness down
    case 4583:
      greenDimmer();
      break; 

    // BLUE-ONLY brightness down
    case 4838:
      blueDimmer();
      break;   

    // auto photo resistor dimmer (toggle)
    case 4073:
      is_auto = !is_auto;
      break; 

    // jump3
    case 1268:
      pattern_counter = 1;
      pattern_index = 0;
      pattern_paused = false;
      pattern_speed = SPEED_JUMP_DEFAULT;
      last_pattern_update = millis();
      break;     

    // jump7
    case 1523:
      pattern_counter = 2;
      pattern_index = 0;
      pattern_paused = false;
      pattern_speed = SPEED_JUMP_DEFAULT;
      last_pattern_update = millis();
      break;    

    // fade3
    case 1778:
      pattern_counter = 3;
      pattern_index = 0;
      pattern_paused = false;
      pattern_speed = SPEED_FADE_DEFAULT;
      last_pattern_update = millis();
      break;       

    // fade7
    case 2033:
      pattern_counter = 4;
      pattern_index = 0;
      fadeStep = 0;
      pattern_paused = false;
      pattern_speed = SPEED_FADE_DEFAULT;
      last_pattern_update = millis();
      break;     

    // flash
    case 3053:
      pattern_counter = 5;
      pattern_index = 0;
      flashState = false;
      pattern_paused = false;
      pattern_speed = SPEED_FLASH_DEFAULT;
      last_pattern_update = millis();
      break;  

    // pause/ play patterns
    case 16823:
      if (pattern_counter != 0 && is_on)
      {
        pattern_paused = !pattern_paused;
      }
      break;   

    // speed up patterns
    case 6113:
      if (pattern_speed > SPEED_MIN + 10)
        pattern_speed -= 20;
      else
        pattern_speed = SPEED_MIN;
      break;    

    // slow down patterns
    case 5093:
      if (pattern_speed < SPEED_MAX - 20)
        pattern_speed += 20;
      else
        pattern_speed = SPEED_MAX;
      break;

    // Toggle DIY save mode (ARM/DISARM) – pink button
    case DIY_SAVE_KEY_CODE:
      diySaveMode = !diySaveMode;
      // reset blink phase when entering mode
      last_diyBlink = millis();
      diyBlinkState = false;
      break;

    // DIY1
    case 3308:
      if (diySaveMode)
      {
        savePreset(0);
        diySaveMode = false;
      }
      else
      {
        loadPreset(0);
      }
      break;  

    // DIY2
    case 3563:
      if (diySaveMode)
      {
        savePreset(1);
        diySaveMode = false;
      }
      else
      {
        loadPreset(1);
      }
      break;  
      
    // DIY3
    case 3818:
      if (diySaveMode)
      {
        savePreset(2);
        diySaveMode = false;
      }
      else
      {
        loadPreset(2);
      }
      break;     

    // DIY4
    case 2288:
      if (diySaveMode)
      {
        savePreset(3);
        diySaveMode = false;
      }
      else
      {
        loadPreset(3);
      }
      break;   

    // DIY5
    case 2543:
      if (diySaveMode)
      {
        savePreset(4);
        diySaveMode = false;
      }
      else
      {
        loadPreset(4);
      }
      break;   

    // DIY6
    case 2798:
      if (diySaveMode)
      {
        savePreset(5);
        diySaveMode = false;
      }
      else
      {
        loadPreset(5);
      }
      break;      

    // -------- Extra buttons --------

    // random pink button → Candle Flicker mode
    case 19628:
      pattern_counter = 6;           // candle
      pattern_paused = false;
      pattern_speed = 40;            // base update speed, will still feel random
      last_pattern_update = millis();
      break;  

    // random blue button1 → Cozy Breathing Glow
    case 8153:
      pattern_counter = 7;           // breathing
      pattern_paused = false;
      pattern_speed = 40;            // controls smoothness of breathing
      breathPhase = 0;
      // warm white base
      r = 255;
      g = 200;
      b = 120;
      last_pattern_update = millis();
      break; 

    // random blue button2 → Snowy Twinkle
    case 7133:
      pattern_counter = 8;           // twinkle
      pattern_paused = false;
      pattern_speed = 200;           // will be randomized each step
      last_pattern_update = millis();
      break;                               
  }

  // ------------ Auto mode: override ONLY the master brightness using photo resistor ------------
  if (is_auto && is_on)
  {
    unsigned long now_auto = millis();
    if (now_auto - last_auto_update >= auto_update_interval)
    {
      last_auto_update = now_auto;

      int photo_res = analogRead(photo_pin);

      // Tweak these values to match your sensor/light range
      int brightness = map(photo_res, 75/*room dimmer value*/, 12/*room brighter value*/, 0, 255);
      brightness = constrain(brightness, 0, 255);

      all_brightness = brightness;
      updateLeds();
    }
  }

  // ---------------- patterns ---------------------
  unsigned long now = millis();

  if (pattern_counter == 1 && is_on) // jump3
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      // Simple rainbow jump sequence
      switch (pattern_index)
      {
        case 0:  r = 255; g = 0;   b = 0;   break; // Red
        case 1:  r = 255; g = 80;  b = 0;   break; // Orange
        case 2:  r = 255; g = 255; b = 0;   break; // Yellow
        case 3:  r = 0;   g = 255; b = 0;   break; // Green
        case 4:  r = 0;   g = 255; b = 255; break; // Cyan
        case 5:  r = 0;   g = 0;   b = 255; break; // Blue
        case 6:  r = 128; g = 0;   b = 255; break; // Purple
        case 7:  r = 255; g = 0;   b = 128; break; // Magenta-pink
      }

      pattern_index++;
      if (pattern_index > 7)
        pattern_index = 0;

      updateLeds();
    }
  }
  else if (pattern_counter == 2 && is_on) // jump7
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      switch (pattern_index)
      {
        case 0:  r = 255; g = 0;   b = 0;   break; // Red
        case 1:  r = 255; g = 255; b = 255; break; // White flash
        case 2:  r = 255; g = 80;  b = 0;   break; // Orange
        case 3:  r = 255; g = 255; b = 255; break; // White
        case 4:  r = 255; g = 255; b = 0;   break; // Yellow
        case 5:  r = 255; g = 255; b = 255; break; // White
        case 6:  r = 0;   g = 255; b = 0;   break; // Green
        case 7:  r = 255; g = 255; b = 255; break; // White
        case 8:  r = 0;   g = 255; b = 255; break; // Cyan
        case 9:  r = 255; g = 255; b = 255; break; // White
        case 10: r = 0;   g = 0;   b = 255; break; // Blue
        case 11: r = 255; g = 255; b = 255; break; // White
        case 12: r = 128; g = 0;   b = 255; break; // Purple
        case 13: r = 255; g = 255; b = 255; break; // White
        case 14: r = 255; g = 0;   b = 128; break; // Magenta-pink
        case 15: r = 255; g = 255; b = 255; break; // White
      }

      pattern_index++;
      if (pattern_index > 15)
        pattern_index = 0;

      updateLeds();
    }
  }
  else if (pattern_counter == 3 && is_on) // fade3 – full wheel
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      // pattern_index is treated as a 0-255 position on the color wheel
      setColorFromWheel(pattern_index);

      // small step size controls fade speed (3 works nicely)
      pattern_index += 3; // uint8_t will wrap automatically 0-255

      updateLeds();
    }
  }
  else if (pattern_counter == 4 && is_on) // fade7 – smooth preset fades
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      uint8_t fromIndex = pattern_index;
      uint8_t toIndex   = (pattern_index + 1) % fadeColorsCount;

      uint8_t fs = fadeStep; // 0..fadeMaxStep

      uint16_t rFrom = fadeColors[fromIndex][0];
      uint16_t gFrom = fadeColors[fromIndex][1];
      uint16_t bFrom = fadeColors[fromIndex][2];

      uint16_t rTo = fadeColors[toIndex][0];
      uint16_t gTo = fadeColors[toIndex][1];
      uint16_t bTo = fadeColors[toIndex][2];

      // Linear interpolation between from and to
      r = (uint8_t)((rFrom * (fadeMaxStep - fs) + rTo * fs) / fadeMaxStep);
      g = (uint8_t)((gFrom * (fadeMaxStep - fs) + gTo * fs) / fadeMaxStep);
      b = (uint8_t)((bFrom * (fadeMaxStep - fs) + bTo * fs) / fadeMaxStep);

      fadeStep++;
      if (fadeStep > fadeMaxStep)
      {
        fadeStep = 0;
        pattern_index = (pattern_index + 1) % fadeColorsCount;
      }

      updateLeds();
    }
  }
  else if (pattern_counter == 5 && is_on) // flash – multi-color strobe
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      flashState = !flashState; // toggle on/off

      if (flashState)
      {
        // ON: show a color from the preset list
        uint8_t idx = pattern_index % fadeColorsCount;
        r = fadeColors[idx][0];
        g = fadeColors[idx][1];
        b = fadeColors[idx][2];
      }
      else
      {
        // OFF: go black, then advance to next color for the next ON
        r = 0;
        g = 0;
        b = 0;
        pattern_index = (pattern_index + 1) % fadeColorsCount;
      }

      updateLeds();
    }
  }
  else if (pattern_counter == 6 && is_on) // Candle flicker
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      // Base warm candle color
      const int baseR = 255;
      const int baseG = 170;
      const int baseB = 20;

      // Random brightness + green jitter for flame movement
      int flicker = random(-30, 30);
      int bright = constrain(220 + flicker, 120, 255);

      int gJitter = random(-15, 15);
      int gVal = constrain(baseG + gJitter, 100, 255);

      r = (uint8_t)baseR;
      g = (uint8_t)gVal;
      b = (uint8_t)baseB;

      all_brightness = (uint8_t)bright;
      updateLeds();

      // Slightly vary interval for more "organic" flicker
      pattern_speed = (unsigned long)random(30, 80);
    }
  }
  else if (pattern_counter == 7 && is_on) // Cozy breathing glow
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      // Triangle wave 0–255–0
      breathPhase++;
      uint8_t phase = breathPhase;
      uint8_t wave = (phase < 128) ? (phase * 2) : ((255 - phase) * 2);

      // Map to min/max brightness for breathing
      const uint8_t minB = 40;   // don't go completely dark
      const uint8_t maxB = 255;
      all_brightness = map(wave, 0, 255, minB, maxB);

      // Warm white base color
      r = 255;
      g = 200;
      b = 120;

      updateLeds();
    }
  }
  else if (pattern_counter == 8 && is_on) // Snowy twinkle
  {
    if (!pattern_paused && (now - last_pattern_update >= pattern_speed))
    {
      last_pattern_update = now;

      // Pick a random cool / icy color
      uint8_t mode = random(0, 4);
      switch (mode)
      {
        case 0: r = 220; g = 230; b = 255; break; // icy white
        case 1: r = 180; g = 210; b = 255; break; // pale blue
        case 2: r = 120; g = 170; b = 255; break; // deeper blue
        default:r = 80;  g = 140; b = 255; break; // deep icy blue
      }

      // Random brightness to simulate twinkles
      all_brightness = (uint8_t)random(80, 255);
      updateLeds();

      // Randomize interval to make twinkling feel less regular
      pattern_speed = (unsigned long)random(80, 400);
    }
  }

  // ---------- DIY programming-mode indicator ----------
  // When diySaveMode is active, override output with a blinking blue LED
  if (diySaveMode && is_on)
  {
    unsigned long nowBlink = millis();
    if (nowBlink - last_diyBlink >= diyBlinkInterval)
    {
      last_diyBlink = nowBlink;
      diyBlinkState = !diyBlinkState;
    }

    if (diyBlinkState)
    {
      // Solid blue while "on" phase
      analogWrite(red_pin,   0);
      analogWrite(green_pin, 0);
      analogWrite(blue_pin,  255);
    }
    else
    {
      // Off while "off" phase
      analogWrite(red_pin,   0);
      analogWrite(green_pin, 0);
      analogWrite(blue_pin,  0);
    }
  }
}


// ---------- EEPROM preset helpers ----------
void savePreset(uint8_t slot)
{
  if (slot >= NUM_PRESETS) return;

  Preset p;
  p.magic           = PRESET_MAGIC;
  p.pattern_counter = pattern_counter;
  p.r               = r;
  p.g               = g;
  p.b               = b;
  p.brightness      = (uint8_t)all_brightness;   // clamp to 0–255
  p.speed           = (uint16_t)pattern_speed;   // clamp to 0–65535

  int addr = slot * PRESET_SIZE;
  EEPROM.put(addr, p);
}


bool loadPreset(uint8_t slot)
{
  if (slot >= NUM_PRESETS) return false;

  Preset p;
  int addr = slot * PRESET_SIZE;
  EEPROM.get(addr, p);

  if (p.magic != PRESET_MAGIC)
  {
    // No valid preset in this slot
    return false;
  }

  applyPreset(p);
  return true;
}


void applyPreset(const Preset &p)
{
  pattern_counter = p.pattern_counter;
  r               = p.r;
  g               = p.g;
  b               = p.b;
  all_brightness  = p.brightness;
  pattern_speed   = p.speed;

  // Reset pattern internal state
  pattern_index   = 0;
  fadeStep        = 0;
  flashState      = false;
  pattern_paused  = false;
  is_on           = true;
  is_auto         = false;

  last_pattern_update = millis();

  updateLeds();
}


// Map a 0-255 position on a color wheel to r,g,b for a smooth rainbow
void setColorFromWheel(uint8_t pos)
{
  if (pos < 85)
  {
    r = 255 - pos * 3;
    g = pos * 3;
    b = 0;
  }
  else if (pos < 170)
  {
    pos -= 85;
    r = 0;
    g = 255 - pos * 3;
    b = pos * 3;
  }
  else
  {
    pos -= 170;
    r = pos * 3;
    g = 0;
    b = 255 - pos * 3;
  }
}


void brighter()
{
  if (all_brightness <= 205)
    all_brightness += 50;
  else
    all_brightness = 255;

  updateLeds();
}


void dimmer()
{
  if (all_brightness >= 55)
    all_brightness -= 50;
  else
    all_brightness = 5; 

  updateLeds();
}


void redBrighter()
{
  if (r <= 250)
    r += 5;
  else
    r = 255;

  updateLeds();
}


void greenBrighter()
{
  if (g <= 250)
    g += 5;
  else
    g = 255;

  updateLeds();
}


void blueBrighter()
{
  if (b <= 250)
    b += 5;
  else
    b = 255;

  updateLeds();
}


void redDimmer()
{
  if (r >= 5)
    r -= 5;
  else
    r = 0;

  updateLeds();
}


void greenDimmer()
{
  if (g >= 5)
    g -= 5;
  else
    g = 0;

  updateLeds();
}


void blueDimmer()
{
  if (b >= 5)
    b -= 5;
  else
    b = 0;

  updateLeds();
}


void updateLeds()
{
  if (is_on)
  {
    // Scale base color by master brightness
    uint16_t sr = (uint16_t)r * all_brightness / 255;
    uint16_t sg = (uint16_t)g * all_brightness / 255;
    uint16_t sb = (uint16_t)b * all_brightness / 255;

    analogWrite(red_pin,   (uint8_t)sr);
    analogWrite(green_pin, (uint8_t)sg);
    analogWrite(blue_pin,  (uint8_t)sb);
  }
  else
  {
    analogWrite(red_pin,  0);
    analogWrite(green_pin, 0);
    analogWrite(blue_pin, 0);
  }
}


int getIrKey()
{
  int len = pulseIn(ir_pin,LOW);
  int key, temp;
  key = 0;

  if(len > 5000) 
  {
    for(int i = 1; i <= 32; i++)
    {
      temp = pulseIn(ir_pin,HIGH);
      if(temp > 1000)
        key = key + (1 << (i - 17));
    }
  }

  if(key < 0 )
    key = -key;
  
  delay(250);
  return key;
}