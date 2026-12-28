#pragma once
#include <stdint.h>

// Modelo de jogo, unidades fictícias. Um passo representa 100 ms.
enum Mode : uint8_t { MENU, TEST, STARTUP, RUN, SHUTDOWN, MELTDOWN, RESULTS };
enum Fault : uint8_t { SENSOR = 1, PUMP = 2, TURBINE = 4, VALVE = 8 };
enum EndReason : uint8_t { NONE, MANUAL, GRID, DAMAGE };

struct Inputs {
  uint8_t power, cooling;
  int8_t ambient;
  uint8_t light;
};

inline float limit(float x, float lo = 0, float hi = 100) {
  return x < lo ? lo : (x > hi ? hi : x);
}

struct Plant {
  Mode mode = MENU;
  EndReason reason = NONE;
  uint8_t difficulty = 1;
  uint32_t ticks = 0, stateTicks = 0;
  float core = 0, residual = 0, flow = 0, watts = 0;
  float temp = 23, pressure = 0, damage = 0, stress = 0;
  float score = 0, debt = 0, energy = 0;
  uint8_t target = 50, charges = 3, faults = 0;
  uint16_t orderIn = 0, faultIn = 0, sunIn = 0;
  uint8_t sun = 0;
  uint8_t boost = 0, vent = 0, ventLock = 0, repair = 0, job = 0;
  uint8_t selection = 0, streak = 0;
  uint16_t diagnostic = 0;
  bool matched = false;
  uint8_t automatic = 7; // bits 0..2: encomendas, avarias, sol
  uint32_t rng = 1;

  uint16_t draw(uint16_t range) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng % range;
  }

  bool active() const { return mode == RUN || mode == SHUTDOWN; }
  uint8_t grade() const {
    uint32_t level = difficulty + ticks / 900;
    return level > 6 ? 6 : level;
  }
  uint8_t firstFault() const { return faults & -faults; }
  uint8_t code() const {
    for (uint8_t i = 0; i < 4; ++i)
      if (faults & (1 << i)) return i + 1;
    return 0;
  }
  uint8_t risk() const {
    float heat = (temp - 70) * 2;
    float steam = (pressure - 75) * 2;
    return limit(heat > steam ? heat : steam, damage, 100);
  }
  float indicatedTemp() const {
    return (faults & SENSOR) ? limit(temp - 24, 0, 160) : temp;
  }
  void change(Mode next) {
    mode = next;
    stateTicks = 0;
  }
  void start(uint32_t seed, int8_t ambient) {
    uint8_t level = difficulty;
    *this = Plant();
    difficulty = level;
    rng = seed ? seed : 1;
    temp = ambient;
    charges = 4 - difficulty;
    target = 30 + 10 * difficulty;
    orderIn = 350;
    faultIn = 450 - difficulty * 60 + draw(80);
    sunIn = 220 + draw(140);
    change(STARTUP);
  }
  void scram(EndReason why) {
    reason = why;
    diagnostic = 0;
    repair = 0;
    sun = 0;
    change(SHUTDOWN);
  }
  // Botões devolvidos pelo descodificador, já filtrados.
  void action(uint8_t key) {
    if (key == 1 && (mode == STARTUP || mode == RUN)) {
      scram(MANUAL);
      return;
    }
    if (!active()) return;
    if (key == 3 && !ventLock) {
      vent = 20;
      ventLock = 90;
    }
    if (key == 2 && !diagnostic && charges && !boost) {
      --charges;
      boost = 60;
    }
    if (mode != RUN || repair) return;
    if (key == 4) {
      diagnostic = diagnostic ? 0 : 1;
      selection = 0;
    } else if (diagnostic && key == 2) {
      selection = (selection + 1) % 4;
    } else if (diagnostic && key == 5) {
      if (faults && selection + 1 == code()) {
        repair = 40;
        job = firstFault();
        score = limit(score + (diagnostic < 81 ? 30 : 10), 0, 9999);
      } else if (faults) {
        damage = limit(damage + 6);
      }
      diagnostic = 0;
    }
  }

  void events() {
    uint8_t g = grade();
    if ((automatic & 1) && --orderIn == 0) {
      uint8_t next = 30 + 10 * draw(g < 2 ? 4 : 5);
      target = next == target ? (target == 70 ? 40 : target + 10) : next;
      orderIn = 310 - 20 * g;
    }
    if ((automatic & 2) && --faultIn == 0) {
      uint8_t bit = 1 << draw(4);
      for (uint8_t i = 0; i < 4 && (faults & bit); ++i)
        bit = bit == VALVE ? 1 : bit << 1;
      faults |= bit;
      faultIn = 390 - g * 40 + draw(120);
    }
    if ((automatic & 4) && --sunIn == 0) {
      sun = 120;
      sunIn = 460 - 35 * g + draw(130);
    }
    if (sun) --sun;
    if (diagnostic && ++diagnostic > 200) diagnostic = 0;
    if (repair && --repair == 0) faults &= ~job;
  }

  void step(const Inputs &in) {
    ++stateTicks;
    if (mode == STARTUP && stateTicks >= 30) change(RUN);
    if (mode == MELTDOWN && stateTicks >= 50) change(RESULTS);
    if (!active()) return;
    const bool running = mode == RUN;
    if (running) {
      ++ticks;
      events();
    }
    // A ordem, o calor residual e o caudal têm constantes de tempo diferentes.
    core += ((running ? in.power : 0) - core) / (running ? 28 : 6);
    residual += (core - residual) / 160;
    float pump = running ? in.cooling : 100;
    stress = limit(stress + (pump > 92 && running ? 0.4f : -0.22f));
    if (stress >= 100) {
      faults |= PUMP;
      stress = 20;
    }
    if (faults & PUMP) pump *= 0.55f;
    if (boost) pump += 60;
    flow += (pump - flow) / 15;
    float solar = sun ? 0.04f * in.light : 0;
    float q = 0.155f * core + 0.03f * residual + solar + 0.055f * limit(core - 82);
    temp += 0.1f * (q - (temp - in.ambient) * (0.038f + 0.0027f * flow));
    float goal = 0.85f * (temp - 35) + 0.5f * core + 0.06f * flow;
    pressure = limit(pressure + (goal - pressure) / 50 - (vent ? (faults & VALVE ? 0.45f : 2) : 0), 0, 160);
    watts = limit(core * (0.65f + 0.35f * limit((temp - 24) / 50, 0, 1))
                  * (faults & TURBINE ? 0.58f : 1) - 0.125f * flow - (vent ? 12 : 0));
    if (boost) --boost;
    if (vent) --vent;
    if (ventLock) --ventLock;
    damage = limit(damage + 0.012f * limit(temp - 98) + 0.014f * limit(pressure - 103));
    if (temp >= 135 || pressure >= 140 || damage >= 100) {
      reason = DAMAGE;
      score *= 0.5f;
      diagnostic = 0;
      change(MELTDOWN);
      return;
    }
    if (!running) {
      if (stateTicks >= 100 && temp < 65 && pressure < 45 && core < 1) change(RESULTS);
      return;
    }
    energy += watts / 36; // 1 unidade de potência = 1 MW fictício. Total em kWh.
    float error = watts - target;
    if (error < 0) error = -error;
    matched = error <= 10 - grade();
    if (ticks % 10 == 0) {
      streak = matched ? (uint8_t)limit(streak + 1, 0, 10) : 0;
      debt = limit(debt + (matched ? -3 : (error > 18 ? 2 : 1)) + (matched ? 0 : 0.12f * grade()));
      float bonus = matched ? 4 + streak * 0.5f : 0;
      score = limit(score + (watts / 35 + bonus) * (1 + difficulty * 0.25f), 0, 9999);
      if (debt >= 100) scram(GRID);
    }
  }
};
