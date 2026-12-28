#pragma once
#include <EEPROM.h>
#include <util/crc16.h>

// Duas cópias por nível, com marca de validade gravada em último lugar.
class Records {
  struct Entry {
    byte valid, generation;
    uint16_t points;
    byte crc;
  };
  static_assert(sizeof(Entry) == 5, "Tamanho EEPROM");
  Entry pending;
  int address = 0;
  byte stage = 0, current[3] = {}, sequence[3] = {};

  byte checksum(const Entry &e, byte level) {
    byte crc = _crc8_ccitt_update(level, e.generation);
    crc = _crc8_ccitt_update(crc, lowByte(e.points));
    return _crc8_ccitt_update(crc, highByte(e.points));
  }
  int slot(byte level, byte copy) {
    return 960 + (level * 2 + copy) * sizeof(Entry);
  }
public:
  uint16_t best[3] = {};
  void begin() {
    for (byte level = 0; level < 3; ++level) {
      for (byte copy = 0; copy < 2; ++copy) {
        Entry e;
        EEPROM.get(slot(level, copy), e);
        if (e.valid != 0xA7 || e.points > 9999 || checksum(e, level) != e.crc) continue;
        if (e.points >= best[level]) {
          best[level] = e.points;
          sequence[level] = e.generation;
          current[level] = copy;
        }
      }
    }
  }
  void finish(byte level, uint16_t points) {
    if (points <= best[level] || stage) return;
    best[level] = points;
    current[level] ^= 1;
    address = slot(level, current[level]);
    pending = {0xA7, ++sequence[level], points, 0};
    pending.crc = checksum(pending, level);
    stage = 1;
  }
  void poll() {
    if (!stage || !eeprom_is_ready()) return;
    const byte *data = reinterpret_cast<const byte *>(&pending);
    if (stage == 1) EEPROM.update(address, 0);
    else if (stage <= sizeof(Entry)) EEPROM.update(address + stage - 1, data[stage - 1]);
    else EEPROM.update(address, pending.valid);
    if (++stage > sizeof(Entry) + 1) stage = 0;
  }
};
