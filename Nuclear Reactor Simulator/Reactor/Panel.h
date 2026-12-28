#pragma once
#include <Arduino.h>
#include <util/atomic.h>

// Timer1 livre a 2 MHz. As comparações seguintes usam o transbordo de 16 bits.
// OC1B (D10) só é ligado com o perfil de servo explicitamente ativado.
// Painel de 16 fios ao Uno. NRS_FULL_PANEL requer a cablagem antiga
// (D6 -> filtro de diagnóstico, nunca diretamente a um botão).
#ifdef NRS_FULL_PANEL
constexpr bool compactPanel = false;
#else
constexpr bool compactPanel = true;
#endif
// Ordem lógica dos canais compactos no pacote USB: A0, A2, A3, A1, A4.
#ifdef NRS_SIMULATED_ENV
constexpr bool simulatedEnv = compactPanel;
#else
constexpr bool simulatedEnv = false;
#endif
constexpr byte tempChannel = compactPanel ? 4 : 2;
constexpr byte piezoPin = compactPanel ? A5 : 11;
constexpr byte scramPin = compactPanel ? 6 : A5;
constexpr byte keyboardChannel = compactPanel ? 2 : 4;

// Única via de escrita PWM, incluindo programas em RAM. D6 é uma
// entrada ligada à massa por B1 na versão compacta.
inline void diagnosticVoltage(byte duty) {
  if (!compactPanel) analogWrite(6, duty);
}

constexpr bool useServo = false;
static_assert(F_CPU == 16000000UL, "Este painel requer um Uno R3 de 16 MHz");
constexpr byte sources = 0b10111100; // D2..5, D7
constexpr byte sinks = 0b00110011;   // D8, D9, D12, D13
volatile byte frame[12];
volatile byte testSlot = 255;
volatile uint16_t pulseTicks = 2400;

ISR(TIMER1_COMPB_vect) {
  // A comutação física ocorre por hardware na comparação.
  static uint16_t width;
  if (PINB & _BV(PB2)) {
    width = pulseTicks;
    OCR1B += width;
  } else {
    OCR1B += 40000 - width;
  }
}

ISR(TIMER1_COMPA_vect) {
  static byte slot = 0;
  static const byte rowPin[] = {1, 2, 16, 32};
  OCR1A += 1000;

  // Corte antes de comutar. Todas as saídas inativas ficam em alta impedância.
  DDRB &= ~sinks;
  DDRD &= ~sources;
  PORTD &= ~sources;
  byte index = testSlot == 255 ? slot : testSlot;
  byte high = frame[index];
  if (high) {
    PORTD |= high;
    DDRD |= high;
    DDRB |= rowPin[index / 3];
  }
  if (++slot == 12) slot = 0;
}

void showBars(byte *values, byte fixedLed) {
  byte test = 255;
  if (fixedLed < 20) {
    values[fixedLed / 5] = 1 << (fixedLed % 5);
    test = fixedLed / 5 * 3 + (fixedLed % 5) / 2;
  }
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    testSlot = test;
    for (byte i = 0; i < 4; ++i) {
      byte mask = values[i] & 31;
      frame[i * 3] = (mask & 3) << 2;
      frame[i * 3 + 1] = (mask & 12) << 2;
      frame[i * 3 + 2] = (mask & 16) << 3;
    }
  }
}

void beginPanel() {
  pinMode(scramPin, INPUT_PULLUP);
  if (!compactPanel) pinMode(6, OUTPUT);
  pinMode(piezoPin, OUTPUT);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    DDRB &= ~sinks;
    PORTB &= ~sinks;
    DDRD &= ~sources;
    PORTD &= ~sources;
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    OCR1A = 500;
    OCR1B = 2400;
    TIFR1 = _BV(OCF1A) | _BV(OCF1B);
    TIMSK1 = _BV(OCIE1A);
    if (useServo) {
      PORTB &= ~_BV(PB2);
      DDRB |= _BV(DDB2);
      TCCR1A = _BV(COM1B0);
      TIMSK1 |= _BV(OCIE1B);
    }
    TCCR1B = _BV(CS11);
  }
}

void movePointer(byte risk) {
  if (!useServo) return;
  static int angle = 0;
  if (angle < risk) ++angle;
  if (angle > risk) --angle;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    pulseTicks = 2400 + 12 * angle; // 1200..1800 µs
  }
}

struct Key {
  byte last = 0, stable = 0;
  uint32_t changed = 0;
  byte read(byte value, uint32_t now) {
    if (value != last) {
      last = value;
      changed = now;
    }
    if (now - changed < 25 || stable == value) return 0;
    byte previous = stable;
    stable = value;
    return previous ? 0 : stable;
  }
};

byte ladder(int n) {
  if (n < 65) return 2;
  if (n >= 130 && n <= 235) return 3;
  if (n >= 260 && n <= 350) return 4;
  if (n >= 370 && n <= 460) return 5;
  return 0;
}

struct Sensors {
  // Substituir pelas leituras do painel de teste de cada montagem.
  static constexpr long supplyMv = 5000;
  static constexpr int tempTrim = 0;
  static constexpr int powerLow = 0, powerHigh = 1023;
  static constexpr int pumpLow = 0, pumpHigh = 1023;
  uint16_t raw[5] = {};
  uint16_t smooth[5] = {};
  uint16_t dark = 0, bright = 0;
  bool ready = false, badTemp = false;
  byte channel = 0;
  byte simulatedLight = 60; // B3 no menu, cinco níveis
  byte adc(byte pin) const {
    if (!compactPanel) return pin < 5 ? raw[pin] >> 2 : 0;
    // A5 é a saída do piezo e não é amostrado.
    const byte slot[] = {0, 3, 1, 2, 4};
    return pin < 5 ? raw[slot[pin]] >> 2 : 0;
  }
  int keyboard() const { return raw[keyboardChannel]; }

  void sample() {
    // Descartar a primeira amostra depois de mudar de entrada.
    const byte pins[] = {A0, A2, A3, A1, A4};
    byte pin = compactPanel ? pins[channel] : A0 + channel;
    analogRead(pin);
    int n = analogRead(pin);
    raw[channel] = n;
    if (channel != keyboardChannel) {
      if (!ready) smooth[channel] = n * 8;
      else smooth[channel] += n - (smooth[channel] + 4) / 8;
    }
    if (++channel == (simulatedEnv ? 3 : 5)) {
      channel = 0;
      ready = true;
    }
  }
  int value(byte i) const { return (smooth[i] + 4) / 8; }
  bool hasLight() const { return bright > dark + 24; }
  Inputs read() {
    Inputs in;
    in.power = limit(map(value(0), powerLow, powerHigh, 0, 100));
    in.cooling = limit(map(value(1), pumpLow, pumpHigh, 0, 100));
    if (simulatedEnv) {
      // Ciclo de 80 s entre 22 e 26 °C. A3 e A4 permanecem a zero.
      byte phase = (millis() / 10000UL) % 8;
      in.ambient = 22 + (phase <= 4 ? phase : 8 - phase);
      in.light = simulatedLight;
      return in;
    }
    int c = ((value(tempChannel) * supplyMv + 512) / 1024 - 500) / 10 + tempTrim;
    badTemp = c < 5 || c > 45;
    in.ambient = badTemp ? 23 : c;
    in.light = hasLight() ? limit(map(value(3), dark, bright, 0, 100)) : limit(value(3) * 100L / 700);
    return in;
  }
};
