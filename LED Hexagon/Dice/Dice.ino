#include <Arduino.h>

// Dado de 1 a 6. Um toque inicia a rotação e o seguinte fixa o resultado.
const byte leds[] = {4, 5, 8, 9, 7, 6};  // LEDs 1 a 6, no sentido dos ponteiros do relógio
const byte total = sizeof(leds) / sizeof(leds[0]);
const byte pronto = 3;
const byte botao = 2;
const byte piezo = 10;

const unsigned long intervaloMs = 40;
const unsigned long soltarMs = 30;
byte atual = total - 1;
bool aRodar = false;
bool aceitarToque = false;
unsigned long ultimoPasso = 0;
unsigned long ultimoLow = 0;

void avancar(unsigned long agora) {
  digitalWrite(leds[atual], LOW);
  atual = (atual + 1) % total;
  digitalWrite(leds[atual], HIGH);
  ultimoPasso = agora;
}

void setup() {
  for (byte i = 0; i < total; i++) {
    pinMode(leds[i], OUTPUT);
  }
  pinMode(pronto, OUTPUT);
  pinMode(botao, INPUT_PULLUP);
  pinMode(piezo, OUTPUT);
  digitalWrite(pronto, HIGH);
}

void loop() {
  const unsigned long agora = millis();

  // Reagir logo ao toque. Só aceitar outro após 30 ms com o botão solto.
  if (digitalRead(botao) == LOW) {
    ultimoLow = agora;
    if (aceitarToque) {
      aceitarToque = false;
      aRodar = !aRodar;
      digitalWrite(pronto, aRodar ? LOW : HIGH);
      if (aRodar) {
        noTone(piezo);
        avancar(agora);
      } else {
        tone(piezo, 1000, 180);
      }
    }
  } else if (agora - ultimoLow >= soltarMs) {
    aceitarToque = true;
  }

  if (aRodar && agora - ultimoPasso >= intervaloMs) {
    avancar(agora);
  }
}
