#pragma once

// Máquina virtual do painel. Não executa a simulação nem expõe pinos arbitrários.
struct PanelApp {
  byte reg[8] = {};
  byte rows[4] = {};
  byte presses = 0, pointer = 0;
  bool running = false, holding = false;
  uint16_t waiting = 0;
  uint32_t since = 0, holdStart = 0;

  void stop(Programs &program) {
    noTone(piezoPin);
    diagnosticVoltage(0);
    program.unload();
    *this = PanelApp();
    showBars(rows, 255);
  }

  void step(Programs &program, const Sensors &s, const Inputs &in, byte key,
            byte held, uint32_t now) {
    if (!running) {
      running = true;
      randomSeed(micros());
      diagnosticVoltage(0);
    }
    if (key) presses |= 1 << (key - 1);
    if (!(held & 1)) holding = false;
    else if (!holding) {
      holding = true;
      holdStart = now;
    } else if (now - holdStart >= 3000) {
      stop(program);
      return;
    }
    if (now - since < waiting) return;
    waiting = 0;
    for (byte budget = 0; budget < 12; ++budget) {
      const Programs::Op *op = program.next();
      if (!op || op->id == 'x') {
        stop(program);
        return;
      }
      byte a = op->a, b = op->dest;
      if (op->id >= '0' && op->id <= '7') {
        if (reg[op->id - '0'] >= a) program.jump(b);
        continue;
      }
      switch (op->id) {
        case 'P': break;
        case 'i':
          if (b == 0) reg[a] = in.power;
          else if (b == 1) reg[a] = in.cooling;
          else if (b == 2) reg[a] = in.ambient;
          else if (b == 3) reg[a] = simulatedEnv ? in.light : limit(s.value(3) * 100L / 700);
          else if (b == 4) reg[a] = held;
          else reg[a] = s.adc(b - 5);
          break;
        case '=': reg[a] = b; break;
        case 'o': reg[a] = reg[b]; break;
        case '+': reg[a] = min(255, reg[a] + b); break;
        case '-': reg[a] = max(0, reg[a] - b); break;
        case '/': reg[a] /= b; break;
        case 'r': reg[a] = random(int(b) + 1); break;
        case 'J': program.jump(b); break;
        case 'k':
          if (presses & (1 << a)) {
            presses &= ~(1 << a);
            program.jump(b);
          }
          break;
        case 'h': if (held & (1 << a)) program.jump(b); break;
        case 'c': memset(rows, 0, sizeof rows); break;
        case 'm': rows[a] = b; break;
        case 'b': rows[a] = gauge(reg[b]); break;
        case 'p': rows[a] = 1 << (reg[b] % 5); break;
        case 'l': bitWrite(rows[a / 5], a % 5, b); break;
        case 't': beep(a * 20, b * 10); break;
        case 'f': beep(100 + reg[a] * 10, b * 10); break;
        case 'q': noTone(piezoPin); break;
        case 'v': diagnosticVoltage(min(100, int(reg[a])) * 255 / 100); break;
        case 's': pointer = min(100, int(reg[a])); break;
        case 'w':
          since = now;
          waiting = word(b, a);
          return;
      }
    }
  }
};
