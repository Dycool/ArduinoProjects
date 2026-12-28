#pragma once
#include <util/crc16.h>

// Cada instrução ocupa três bytes. Uma transferência incompleta só toca no
// banco inativo. O programa selecionado sobrevive ao regresso ao menu.
class Programs {
public:
  struct Op { byte id, a, dest; };
private:
  static_assert(sizeof(Op) == 3, "Formato de missao");
  static constexpr byte capacity = 80;
  Op banks[2][capacity];
  byte bank = 0, count = 0, pc = 0;
  uint16_t waitTicks = 0;
  uint32_t lastByte = 0;
  uint16_t crc = 0, received = 0;
  byte state = 0, incoming = 0, position = 0;

  bool validPanel(const Op &op) {
    if (op.id >= '0' && op.id <= '7') return op.dest < incoming;
    switch (op.id) {
      case 'P': case 'w': case 'x': case 'c': case 'q': return true;
      case 'J': return op.dest < incoming;
      case 'i': return op.a < 8 && op.dest < 11;
      case 'k': case 'h': return op.a < 5 && op.dest < incoming;
      case 'b': case 'p': return op.a < 4 && op.dest < 8;
      case 'l': return op.a < 20 && op.dest <= 1;
      case 'm': return op.a < 4 && op.dest < 32;
      case '=': case '+': case '-': case 'r': case 'v': case 's': return op.a < 8;
      case '/': return op.a < 8 && op.dest > 0;
      case 'o': return op.a < 8 && op.dest < 8;
      case 't': return op.a >= 2 && op.dest;
      case 'f': return op.a < 8 && op.dest;
      default: return false;
    }
  }
  bool valid(const Op &op) {
    if (banks[bank ^ 1][0].id == 'P') return validPanel(op);
    switch (op.id) {
      case 'A': return op.a <= 7;
      case 'T': return op.a >= 30 && op.a <= 70 && op.a % 10 == 0;
      case 'F': return op.a >= 1 && op.a <= 4;
      case 'S': return op.a <= 25;
      case 'C': return op.a <= 5;
      case 'W': return op.a > 0;
      case 'H': case 'R': case 'D': case 'M': case 'J': return op.dest < incoming;
      case 'B': case 'X': case 'E': return true;
      default: return false;
    }
  }

  void finish(bool ok) {
    state = 0;
    if (ok) {
      bank ^= 1;
      count = incoming;
      Serial.println(F("LOADED"));
    } else Serial.println(F("REJECTED"));
  }

public:
  bool loaded() const { return count != 0; }
  bool isApp() const { return count && banks[bank][0].id == 'P'; }
  const Op *next() { return pc < count ? &banks[bank][pc++] : nullptr; }
  void jump(byte dest) { pc = dest; }
  void unload() { count = 0; }
  bool receiving() const { return state != 0; }

  void poll(uint32_t now, bool menu) {
    if (state && (!menu || now - lastByte > 750)) finish(false);
    if (!Serial.available()) return;
    byte b = Serial.read();
    if (!menu) return;
    lastByte = now;
    switch (state) {
      case 0: if (b == 'R') state = 1; break;
      case 1: state = b == 'X' ? 2 : 0; break;
      case 2:
        if (!b || b > capacity) { finish(false); break; }
        incoming = b;
        crc = _crc_xmodem_update(0xffff, b);
        position = 0;
        state = 3;
        break;
      case 3:
        reinterpret_cast<byte *>(banks[bank ^ 1])[position++] = b;
        crc = _crc_xmodem_update(crc, b);
        if (position == incoming * sizeof(Op)) state = 4;
        break;
      case 4: received = b; state = 5; break;
      case 5:
        received |= uint16_t(b) << 8;
        for (byte i = 0; i < incoming; ++i) {
          if (!valid(banks[bank ^ 1][i])) { finish(false); return; }
        }
        if (received == crc) restart();
        finish(received == crc);
        break;
    }
  }
  void restart() {
    pc = 0;
    waitTicks = 0;
  }
  void tick(Plant &p) {
    if (waitTicks && --waitTicks) return;
    // Limitar até ciclos sem espera para manter o SCRAM disponível.
    for (byte budget = 0; pc < count && budget < 8; ++budget) {
      const Op &op = banks[bank][pc++];
      switch (op.id) {
        case 'A': p.automatic = op.a; break;
        case 'T': p.target = op.a; break;
        case 'F': p.faults |= 1 << (op.a - 1); break;
        case 'S': p.sun = op.a * 10; break;
        case 'C': p.charges = op.a; break;
        case 'B': p.score = limit(p.score + op.a, 0, 9999); break;
        case 'W': waitTicks = op.a * 10; return;
        case 'H': if (p.temp >= op.a) pc = op.dest; break;
        case 'R': if (p.risk() >= op.a) pc = op.dest; break;
        case 'D': if (p.debt >= op.a) pc = op.dest; break;
        case 'M': if (p.matched) pc = op.dest; break;
        case 'J': pc = op.dest; break;
        case 'X': p.scram(MANUAL); return;
        case 'E': pc = count; return;
      }
    }
  }
};
