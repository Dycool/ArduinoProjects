#include <Arduino.h>

// Dado de 1 a 6. Os LEDs abrandam até parar no resultado e o piezo apita.
const byte leds[] = {4, 5, 8, 9, 7, 6};  // LEDs 1 a 6, no sentido dos ponteiros do relógio
const byte total = sizeof(leds) / sizeof(leds[0]);
const byte pronto = 3;
const byte botao = 2;
const byte piezo = 10;

byte atual = 0;
bool primeiroLancamento = true;

void mostrar(byte indice) {
  digitalWrite(leds[atual], LOW);
  atual = indice;
  digitalWrite(leds[atual], HIGH);
}

void lancarDado() {
  digitalWrite(pronto, LOW);

  // O instante do primeiro toque varia de jogo para jogo.
  if (primeiroLancamento) {
    randomSeed(micros());
    primeiroLancamento = false;
  }

  // Os índices 0 a 5 representam os resultados 1 a 6.
  const byte destino = random(total);
  const byte distancia = (destino + total - atual) % total;
  const byte passos = 3 * total + distancia;

  for (byte passo = 0; passo < passos; passo++) {
    // O intervalo aumenta de 40 para 300 ms, sobretudo no fim.
    const int pausa = 40 + 260L * passo * passo / ((passos - 1) * (passos - 1));
    delay(pausa);
    mostrar((atual + 1) % total);
  }

  tone(piezo, 1000, 180);
  delay(180);
}

void setup() {
  for (byte i = 0; i < total; i++) {
    pinMode(leds[i], OUTPUT);
  }
  pinMode(pronto, OUTPUT);
  pinMode(botao, INPUT_PULLUP);  // Premido = LOW, solto = HIGH.
  pinMode(piezo, OUTPUT);
}

// Esperar que o botão permaneça no estado pedido durante 30 ms.
// Isto filtra os pequenos ressaltos dos contactos mecânicos.
void esperarBotao(byte estado) {
  unsigned long inicio = millis();
  while (millis() - inicio < 30) {
    if (digitalRead(botao) != estado) {
      inicio = millis();
    }
  }
}

void loop() {
  esperarBotao(HIGH);  // Soltar antes de voltar a jogar.
  digitalWrite(pronto, HIGH);
  esperarBotao(LOW);   // Novo toque.
  lancarDado();
}
