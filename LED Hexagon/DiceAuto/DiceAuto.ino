#include <Arduino.h>

// Lançamento automático com a mesma cablagem do Dice manual.
const byte leds[] = {4, 5, 8, 9, 7, 6};
const byte total = sizeof(leds) / sizeof(leds[0]);
const byte pronto = 3;
const byte botao = 2;
const byte piezo = 10;
byte atual = 0;
bool primeiroLancamento = true;

void esperarBotao(byte estado) {
  unsigned long inicio = millis();
  while (millis() - inicio < 30) {
    if (digitalRead(botao) != estado) inicio = millis();
  }
}

void setup() {
  for (byte pin : leds) pinMode(pin, OUTPUT);
  pinMode(pronto, OUTPUT);
  pinMode(botao, INPUT_PULLUP);
  pinMode(piezo, OUTPUT);
}

void loop() {
  esperarBotao(HIGH);
  digitalWrite(pronto, HIGH);
  esperarBotao(LOW);
  digitalWrite(pronto, LOW);
  if (primeiroLancamento) {
    randomSeed(micros());
    primeiroLancamento = false;
  }

  const byte destino = random(total);
  const byte passos = 3 * total + (destino + total - atual) % total;
  for (byte passo = 0; passo < passos; passo++) {
    // De 40 a 300 ms por passo, com desaceleração progressiva.
    delay(40 + 260L * passo * passo / ((passos - 1) * (passos - 1)));
    digitalWrite(leds[atual], LOW);
    atual = (atual + 1) % total;
    digitalWrite(leds[atual], HIGH);
  }
  tone(piezo, 1000, 180);
  delay(180);
}
