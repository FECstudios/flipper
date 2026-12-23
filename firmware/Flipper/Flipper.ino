#include <Adafruit_GC9A01A.h>
#include <RotaryEncoder.h>
#include <SPI.h>

Adafruit_GC9A01A screen(-1, 9, 8);
RotaryEncoder dial(4,5, RotaryEncoder::LatchMode::FOUR3);
const int encoderButton = 6, buttonH2 = 7, buttonH5 = 3;

const int motor = 10;
const bool enableMotor = false;
unsigned long pulseStart;
bool buzzing = false;

void buzz(unsigned long now) {
    if (!enableMotor) return;
    digitalWrite(motor, HIGH);
    pulseStart = now;
    buzzing = true;
}

void serviceMotor(unsigned long now) {
    if (buzzing && now - pulseStart >= 80) {
        digitalWrite(motor, LOW);
        buzzing = false;
    }
}

enum Mode { EXAM, POMODORO, REST, COUNTDOWN, STOPWATCH };
const char* names[] = {"EXAM", "POMODORO", "BREAK", "COUNTDOWN", "STOPWATCH"};
int minutes[] = {60,25,5,25,0};
int mode = COUNTDOWN, lastMode = COUNTDOWN;
enum Page { HOME, MENU, ACTIVE, PAUSED };
Page page = HOME;
bool breakPhase = false, overtime = false, dirty = true;
unsigned long elapsed = 0, lastTick = 0, reminder = 0;
bool held = false, turned = false;
unsigned long heldAt = 0;
int holdStep = 0;


unsigned long duration() {
    return (breakPhase ? 5 : minutes[mode]) * 60000UL;
}

void startMode(unsigned long now) {
    lastMode = mode;
    page = ACTIVE;
    breakPhase = overtime = false;
    elapsed = 0;
    lastTick = now;
    dirty = true;
}
void updateTimer(unsigned long now) {
    if (page == PAUSED && now - reminder >= 300000UL) {
        buzz(now);
        reminder = now;
    }
    if (page != ACTIVE) return;
    unsigned long old = elapsed;
    elapsed += now - lastTick;
    lastTick = now;
    if (elapsed / 1000 != old / 1000) dirty = true;
    if (mode == STOPWATCH || overtime) return;
    if (elapsed < duration()) return;

    elapsed -= duration();
    if (mode == POMODORO) breakPhase = !breakPhase;
    else overtime = true;
    buzz(now);
    dirty = true;
}

void readDial() {
    dial.tick();
    int turn = dial.getPosition();
    if (!turn) return;
    dial.setPosition(0);
    if (page == ACTIVE || page == PAUSED) return;
    if (held) {
        if (page == HOME) mode = COUNTDOWN;
        if (mode != STOPWATCH) {
            int value = minutes[mode] + turn * 5;
            minutes[mode] = constrain(value, 5, 95);
        }
        turned = true;
        holdStep = 0;
    } else {
        mode = ((mode + turn) % 5 + 5) % 5;
    }
    page = MENU;
    dirty = true;
}

void click(unsigned long now) {
    if (page == HOME) {
        mode = lastMode;
        startMode(now);
    } else if (page == MENU) {
        page = HOME;
        mode = lastMode;
    } else if (page == ACTIVE) {
        page = PAUSED;
        reminder = now;
    } else {
        page = ACTIVE;
        lastTick = now;
    }
    dirty = true;
}

void readButton(unsigned long now) {
    static bool raw = false;
    static unsigned long changed = 0;
    bool down = !digitalRead(encoderButton) || !digitalRead(buttonH2) || !digitalRead(buttonH5);
    if (down != raw) {
        raw = down;
        changed = now;
    }
    if (raw != held && now - changed >= 30) {
        held = raw;
        if (held) {
            heldAt = now;
            turned = false;
        } else {
            if (!turned && holdStep == 0) click(now);
            holdStep = 0;
            dirty = true;
        }
    }
    if (!held ||turned || !raw || holdStep == 3) return;
    if (now - heldAt < (holdStep + 1) * 1000UL) return;
    holdStep++;
    buzz(now);
    dirty = true;
    if (holdStep == 3) {
        if (page == MENU) startMode(now);
        else if (page == HOME) page = MENU;
        else { page = HOME; breakPhase = overtime = false; }
    }
}

void label(int y, const char* text, int size, uint16_t color) {
    int w = 6 * size * strlen(text);
    screen.setTextSize(size);
    screen.setTextColor(color, 0);
    screen.setCursor((240 - w) / 2, y);
    screen.print(text);
}


void drawTimer() {
    const uint16_t lime = 0xCFEA, purple = 0xACFF;
    bool idle = page == HOME || page == MENU;
    bool up = mode == STOPWATCH || overtime;
    unsigned long ms = idle ? 0 : elapsed;
    unsigned long sec = up && !idle ? ms / 1000 : (duration() - ms + 999) / 1000;
    char timeText[16];
    snprintf(timeText, sizeof(timeText), "%02lu:%02lu", sec / 60, sec % 60);
    const char* state = "RUNNING";
    if (page == HOME) state = "CLICK TO START";
    else if (page == MENU) state = "HOLD TO START";
    else if (page == PAUSED) state = "PAUSED";
    else if (overtime) state = "OVERTIME";
    else if (mode == POMODORO && !breakPhase) state = "FOCUS";
    if (holdStep == 1) state = "HOLD 1 / 3";
    if (holdStep == 2) state = "HOLD 2 / 3";
    if (holdStep == 3) state = "RELEASE";

    screen.fillRect(24, 62, 192, 116, 0);
    label(64, breakPhase && !idle ? "BREAK" : names[mode], 2, purple);
    label(99, timeText, strlen(timeText) > 5 ? 3 : 6, 0xFFFF);
    label(159, state, 2, lime);
    int dots = up && !idle ? sec % 60 : (duration() ? 60UL * sec / (duration() / 1000) : 0);
    for (int i = 0; i < 60; i++) {
        float angle = i * PI / 30;
        int x = 120 + round(110 * sin(angle));
        int y = 120 - round(110 * cos(angle));
        screen.fillCircle(x, y, 3, i < dots ? lime : 0x2946);
    }
}
void setup() {
  pinMode(encoderButton, INPUT_PULLUP);
  pinMode(buttonH2, INPUT_PULLUP);
  pinMode(buttonH5, INPUT_PULLUP);
  if (enableMotor) {
    pinMode(motor, OUTPUT);
    digitalWrite(motor, LOW);
  }
  SPI.begin(12, -1, 11, -1);
  screen.begin();
  screen.fillScreen(0);
}

void loop() {
  unsigned long now = millis();
  serviceMotor(now);
  updateTimer(now);
  readButton(now);
  readDial();
  if (dirty) {
    drawTimer();
    dirty = false;
  }

}
