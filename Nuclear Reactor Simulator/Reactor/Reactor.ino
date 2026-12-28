#include <Arduino.h>
#include "Plant.h"
#include "Panel.h"
#include "Records.h"
#include "Programs.h"
void beep(uint16_t hz, uint16_t ms);
byte gauge(float v);
#include "PanelApp.h"

Plant plant;
PanelApp app;
Records records;
Programs program;
uint16_t missionBest[3];
Sensors sensors;
Inputs controls;
Key scramKey, keypad;
byte ledTest = 0;
bool showBest = false;
uint32_t lastSample, lastStep, lastDisplay, lastPacket, lastAlarm;
uint32_t soundSince;
uint16_t soundLength;

uint16_t bestScore() {
  return program.loaded() ? missionBest[plant.difficulty] : records.best[plant.difficulty];
}

void beep(uint16_t hz, uint16_t ms) {
  tone(piezoPin, hz);
  soundSince = millis();
  soundLength = ms;
}

byte fillBar(int n) {
  return n <= 0 ? 0 : (n >= 5 ? 31 : (1 << n) - 1);
}

byte gauge(float v) {
  return fillBar((int(v) + 19) / 20);
}

byte digits(byte value, bool on) {
  if (value <= 5) return fillBar(value);
  return on ? fillBar(value - 5) : 0;
}

void displayPanel(uint32_t now) {
  byte b[4] = {};
  bool blink = now % 600 < 300;
  bool fast = now % 240 < 120;
  byte risk = plant.risk();
  byte output = 0;
  byte fixedLed = 255;
  if (plant.mode == MENU) {
    b[0] = gauge(controls.power);
    b[1] = gauge(controls.cooling);
    b[2] = fillBar(plant.difficulty + 1);
    b[3] = simulatedEnv ? fillBar(controls.light / 20) : sensors.badTemp ? (fast ? 31 : 0) : gauge(sensors.value(3) * 100L / 700);
  } else if (plant.mode == TEST) {
    fixedLed = ledTest;
    output = 51 * (1 + ledTest / 5);
  } else if (plant.mode == STARTUP) {
    for (byte i = 0; i < 4; ++i) b[i] = fillBar(1 + plant.stateTicks / 6);
  } else if (plant.mode == MELTDOWN) {
    b[0] = fast ? 31 : 0;
    b[3] = fast ? 0 : 31;
    b[1] = b[2] = fillBar(5 - int(plant.stateTicks / 10));
    risk = 100;
  } else if (plant.mode == RESULTS) {
    uint16_t value = showBest ? bestScore() : uint16_t(plant.score);
    for (int i = 3; i >= 0; --i) {
      b[i] = digits(value % 10, blink);
      value /= 10;
    }
  } else {
    output = plant.code() * 51;
    if (plant.diagnostic) {
      b[plant.selection] = 31;
      if ((compactPanel || plant.diagnostic >= 81) && plant.code() && blink) {
        b[plant.selection] = 0;
        b[plant.code() - 1] = 0b10101;
      }
    } else if (keypad.stable == 5 && plant.mode == RUN) {
      b[0] = gauge(risk);
      b[1] = fillBar(plant.charges);
      b[2] = gauge(plant.debt);
      b[3] = gauge(plant.stress);
    } else {
      float t = plant.indicatedTemp();
      b[0] = fillBar((t >= 45) + (t >= 65) + (t >= 80) + (t >= 95) + (t >= 108));
      b[1] = gauge(plant.flow);
      b[2] = gauge(plant.watts);
      b[3] = fillBar((plant.pressure >= 30) + (plant.pressure >= 55)
                     + (plant.pressure >= 75) + (plant.pressure >= 95) + (plant.pressure >= 105));
      if (plant.mode == RUN) {
        if (now % 2400 < 550) b[2] = 1 << (plant.target / 10 - 3);
        else if (plant.matched && now % 1200 < 80) b[2] = 0;
        if (plant.sun && now % 1000 < 200) b[3] = 0b10101;
        if (plant.debt >= 70 && fast) b[2] = 0b10101;
      } else b[2] = 1 << (4 - (plant.stateTicks / 3) % 5);
      if (plant.boost && fast) b[1] = 31;
      if (plant.repair) b[1] = fillBar(5 - plant.repair / 8);
      if (plant.faults && now % 1500 < 140)
        for (byte i = 0; i < 4; ++i) b[i] = 0b10001;
      if (risk >= 70 && fast) b[0] = 31;
    }
  }
  showBars(b, fixedLed);
  diagnosticVoltage(output);
  movePointer(plant.mode == MELTDOWN || plant.active() ? risk : 0);
}

void returnToMenu() {
  byte level = plant.difficulty;
  plant = Plant();
  plant.difficulty = level;
  showBest = false;
}

void command(byte k) {
  if (k == 1) {
    if (plant.mode == TEST || plant.mode == RESULTS) returnToMenu();
    else plant.action(k);
    beep(340, 250);
    return;
  }
  if (plant.mode == MENU) {
    if (k == 2) plant.difficulty = (plant.difficulty + 1) % 3;
    if (k == 3) {
      if (simulatedEnv) sensors.simulatedLight = sensors.simulatedLight >= 100 ? 20 : sensors.simulatedLight + 20;
      else sensors.dark = sensors.value(3);
    }
    if (k == 4) {
      ledTest = 0;
      plant.change(TEST);
    }
    if (k == 5) {
      if (controls.power > 5 || controls.cooling < 20) {
        beep(220, 400);
        return;
      }
      if (!simulatedEnv) sensors.bright = sensors.value(3);
      plant.start(micros() ^ sensors.raw[2], controls.ambient);
      program.restart();
    }
  } else if (plant.mode == TEST) {
    if (k == 2) ledTest = (ledTest + 19) % 20;
    if (k == 3) ledTest = (ledTest + 1) % 20;
    if (k == 5) returnToMenu();
  } else if (plant.mode == RESULTS) {
    if (k == 2) showBest = !showBest;
    if (k == 5) returnToMenu();
  } else {
    plant.action(k);
  }
  beep(750 + 180 * k, 70);
}

// Pacote binário fixo. Dois bytes de sincronismo e 50 bytes de dados + CRC8.
void telemetry() {
  if (Serial.availableForWrite() < 53) return;
  byte flags = (compactPanel && !simulatedEnv ? 128 : 0) | (compactPanel ? 32 : 0) | (scramKey.stable ? 64 : 0) | byte(sensors.badTemp) | (sensors.hasLight() << 1) | (plant.matched << 2)
               | (showBest << 3) | (program.loaded() << 4);
  byte data[53] = {
    0xA5, 0x5A, plant.mode, plant.reason, plant.difficulty, plant.grade(),
    controls.power, controls.cooling, byte(plant.indicatedTemp()), byte(plant.flow),
    byte(plant.watts), byte(plant.pressure), plant.target, plant.risk(), byte(plant.damage),
    byte(plant.debt), plant.faults, plant.charges, plant.ventLock, plant.boost, plant.sun,
    byte(plant.diagnostic != 0), byte(plant.selection + 1), plant.repair, controls.light,
    byte(controls.ambient), flags, byte(plant.stress),
    byte(plant.automatic & 1 ? (plant.orderIn + 9) / 10 : 0), plant.streak
  };
  uint16_t points = plant.score;
  uint32_t seconds = plant.ticks / 10;
  uint32_t energy = plant.energy;
  memcpy(data + 30, &points, 2);
  uint16_t high = bestScore();
  memcpy(data + 32, &high, 2);
  memcpy(data + 34, &seconds, 4);
  memcpy(data + 38, &energy, 4);
  memcpy(data + 42, sensors.raw, 10);
  if (app.running) {
    data[2] = 7;
    memcpy(data + 6, app.reg, 8);
    memcpy(data + 14, app.rows, 4);
  }
  for (byte i = 2; i < 52; ++i) data[52] = _crc8_ccitt_update(data[52], data[i]);
  Serial.write(data, sizeof data);
}

void setup() {
  Serial.begin(115200);
  records.begin();
  beginPanel();
  Serial.println(F("REACTOR1"));
  lastStep = millis();
}

void loop() {
  uint32_t now = millis();
  program.poll(now, plant.mode == MENU && !program.isApp());
  records.poll();
  if (soundLength && now - soundSince >= soundLength) {
    noTone(piezoPin);
    soundLength = 0;
  }
  if (now - lastSample >= 2) {
    lastSample = now;
    sensors.sample();
    if (sensors.ready) {
      controls = sensors.read();
      byte emergency = scramKey.read(digitalRead(scramPin) == LOW, now);
      static byte idle = 0;
      if (idle < 150) idle = sensors.keyboard() > 950 ? idle + 1 : 0;
      byte k = idle == 150 ? keypad.read(ladder(sensors.keyboard()), now) : 0;
      if (program.isApp()) {
        byte held = scramKey.stable;
        if (keypad.stable) held |= 1 << (keypad.stable - 1);
        app.step(program, sensors, controls, emergency ? 1 : k, held, now);
      } else if (emergency) command(1);
      else if (k && !scramKey.stable && !program.receiving()) command(k);
    }
  }
  if (program.isApp()) lastStep = now;
  else if (now - lastStep >= 100) {
    lastStep += 100;
    Mode old = plant.mode;
    byte before = plant.faults;
    if (old == RUN) program.tick(plant);
    plant.step(controls);
    if (plant.mode == RESULTS && old != RESULTS) {
      showBest = false;
      if (program.loaded()) {
        if (plant.score > bestScore()) missionBest[plant.difficulty] = uint16_t(plant.score);
      } else records.finish(plant.difficulty, uint16_t(plant.score));
      beep(plant.reason == DAMAGE ? 180 : 1200, 500);
    } else if (old == STARTUP && plant.mode == RUN) beep(1600, 280);
    else if (plant.faults != before) beep(plant.faults > before ? 420 : 1900, 320);
    else if (plant.mode == MELTDOWN) beep(1600 - plant.stateTicks * 25, 95);
    else if (plant.active() && now - lastAlarm >= 800) {
      if (plant.risk() >= 70) beep(2100, 180);
      else if (plant.debt >= 70) beep(510, 100);
      else if (plant.faults && now - lastAlarm >= 3000) beep(850, 100);
      if (soundLength) lastAlarm = now;
    }
  }
  if (now - lastDisplay >= 25) {
    lastDisplay = now;
    if (program.isApp()) {
      showBars(app.rows, 255);
      movePointer(app.pointer);
    } else displayPanel(now);
  }
  if (!program.receiving() && now - lastPacket >= 200) {
    lastPacket = now;
    telemetry();
  }
}
