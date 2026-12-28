#include <Arduino.h>
#include <util/crc16.h>

// Wire format shared with .vscode/uno.py. Words are little endian.
struct Instruction {
  byte op, pin;
  uint16_t a, b;
};
static_assert(sizeof(Instruction) == 6, "Unexpected instruction size");
const byte capacity = 200;
Instruction program[capacity];
byte count, pc;
const byte ring[] = {4, 5, 8, 9, 7, 6};
const byte button = 2, piezo = 10;
byte face = 5;
bool seeded;
bool song;
unsigned long lastPress;

bool valid(const Instruction &cmd) {
  switch (cmd.op) {
    case 'L': return cmd.pin >= 3 && cmd.pin <= 9 && cmd.a <= 1;
    case 'N': return cmd.pin >= 3 && cmd.pin <= 9 && cmd.a >= 31 && cmd.b > 0;
    case 'T': return cmd.a >= 31 && cmd.b > 0;
    case 'J': return cmd.a < count;
    case 'F': return cmd.a < 6;
    case 'S': return cmd.a > 0;
    case 'R': return cmd.a > 0 && cmd.b >= cmd.a;
    case 'W': case 'P': case 'U': return true;
    default: return false;
  }
}

bool receiveProgram() {
  byte header[4];
  if (Serial.readBytes(header, sizeof header) != sizeof header) return false;
  count = header[1];
  if ((header[0] != 'V' && header[0] != 'G') || !count || count > capacity) return false;
  byte *data = reinterpret_cast<byte *>(program);
  size_t size = count * sizeof(Instruction);
  if (Serial.readBytes(data, size) != size) return false;
  uint16_t crc = 0xffff;
  for (size_t i = 0; i < size; i++) crc = _crc_xmodem_update(crc, data[i]);
  if (crc != word(header[3], header[2])) return false;
  song = true;
  for (byte i = 0; i < count; i++) {
    if (!valid(program[i])) return false;
    if (program[i].op != 'N' && program[i].op != 'W') song = false;
  }
  if (header[0] == 'V') count = 0;
  return true;
}

void setup() {
  Serial.begin(9600);
  pinMode(button, INPUT_PULLUP);
  for (byte pin = 3; pin <= 10; pin++) pinMode(pin, OUTPUT);
  // Opening the USB serial port resets the Uno and starts a fresh session.
  do {
    Serial.println(F("HEX1"));
    while (!Serial.available()) {}
    if (receiveProgram()) {
      Serial.println(F("OK"));
      return;
    }
    Serial.println(F("ERROR"));
  } while (true);
}

void stopProgram() {
  count = 0;
  noTone(piezo);
  for (byte pin = 3; pin <= 10; pin++) digitalWrite(pin, LOW);
}

bool stopRequested() {
  static bool holding = false;
  static unsigned long heldSince;
  if (digitalRead(button) == HIGH) {
    holding = false;
  } else if (!holding) {
    holding = true;
    heldSince = millis();
  } else if (millis() - heldSince >= 3000UL) {
    stopProgram();
    return true;
  }
  return false;
}

// Keep debounce state across note boundaries.
bool songPressed() {
  static bool raw, down;
  static unsigned long changed;
  unsigned long now = millis();
  bool pressed = digitalRead(button) == LOW;
  if (pressed != raw) {
    raw = pressed;
    changed = now;
  }
  if (raw != down && now - changed >= 25) {
    down = raw;
    return down;
  }
  return false;
}

bool pauseSong() {
  unsigned long tapped = millis();
  bool resumePending = false;
  while (!stopRequested()) {
    unsigned long now = millis();
    if (songPressed()) {
      if (now - tapped <= 400) {
        stopProgram();
        return false;
      }
      tapped = now;
      resumePending = true;
    }
    // Wait out the double tap before sounding a paused note again.
    if (resumePending && now - tapped > 400 && digitalRead(button) == HIGH) return true;
  }
  return false;
}

bool waitMs(uint16_t duration, const Instruction *note) {
  unsigned long start = millis();
  while (millis() - start < duration) {
    if (stopRequested()) return false;
    if (!song || !songPressed()) continue;
    unsigned long pauseStart = millis();
    if (note) {
      noTone(piezo);
      digitalWrite(note->pin, LOW);
    }
    if (!pauseSong()) return false;
    start += millis() - pauseStart;
    if (note) {
      digitalWrite(note->pin, HIGH);
      tone(piezo, note->a);
    }
  }
  return true;
}

void advance() {
  digitalWrite(ring[face], LOW);
  face = (face + 1) % 6;
  digitalWrite(ring[face], HIGH);
}

void spin(uint16_t interval) {
  noTone(piezo);
  advance();
  unsigned long step = millis();
  bool armed = false;
  while (!stopRequested()) {
    unsigned long now = millis();
    if (digitalRead(button) == LOW) {
      lastPress = now;
      if (armed) return;
    } else if (now - lastPress >= 30) {
      armed = true;
    }
    if (now - step >= interval) {
      advance();
      step = now;
    }
  }
}

void roll(uint16_t first, uint16_t last) {
  if (!seeded) {
    randomSeed(micros());
    seeded = true;
  }
  byte steps = 18 + (random(6) + 6 - face) % 6;
  for (byte i = 0; i < steps; i++) {
    uint16_t interval = first + uint32_t(last - first) * i * i / ((steps - 1) * (steps - 1));
    if (!waitMs(interval, nullptr)) return;
    advance();
  }
}

void loop() {
  if (!count || stopRequested() || pc >= count) return;
  const Instruction &cmd = program[pc++];
  switch (cmd.op) {
    case 'L':
      digitalWrite(cmd.pin, cmd.a);
      break;
    case 'W': waitMs(cmd.a, nullptr); break;
    case 'U':
    case 'P': {
      byte target = cmd.op == 'U' ? HIGH : LOW;
      unsigned long start = millis();
      while (true) {
        if (stopRequested()) return;
        if (digitalRead(button) != target) start = millis();
        else if (millis() - start >= cmd.a) break;
      }
      lastPress = millis();
      break;
    }
    case 'F': face = cmd.a; break;
    case 'S': spin(cmd.a); break;
    case 'R': roll(cmd.a, cmd.b); break;
    case 'T': tone(piezo, cmd.a, cmd.b); break;
    case 'N':
      digitalWrite(cmd.pin, HIGH);
      tone(piezo, cmd.a);
      if (!waitMs(cmd.b, &cmd)) return;
      noTone(piezo);
      digitalWrite(cmd.pin, LOW);
      break;
    case 'J': pc = cmd.a; break;
  }
}
