# Dice · Arduino Uno R3

**13 fios** — 9 para os pinos digitais e 4 para GND. Os fios de sinal saem do Uno por ordem, de D2 a D10. As cores servem para identificar os fios no desenho.

**Se já montaste a versão anterior**, mantém todas as ligações da breadboard. Só mudam as pontas dos fios em D2 a D9 no Uno. D10 e GND ficam onde estão.

1. Desliga o USB e qualquer alimentação externa. Retira os oito fios de D2 a D9 apenas do lado do Uno.
2. Liga o USB com esses oito fios desligados e carrega o novo `Dice.ino`. Na versão anterior, D2 era uma saída para um LED. Agora é a entrada do botão.
3. Desliga novamente o USB, encaixa os oito fios segundo a tabela e volta a ligar a placa.

![Esquema de montagem com 13 fios](Dice.png)

## Como ler o esquema

Coloca a fila J em cima e a coluna 1 à esquerda. **D2 do Uno** é um pino do Arduino. **D2 da breadboard** é o furo da fila D, coluna 2.

Nas linhas azuis, conta só os furos da esquerda para a direita, começando em 1 e ignorando os intervalos entre grupos. O furo 10 é o último do segundo grupo de cinco. As linhas vermelhas ficam livres.

## Os 13 fios

| Fio | De | Para | Função |
|---|---|---|---|
| 1 | GND do Uno | Azul inferior 1 | Terra comum |
| 2 | Azul inferior 2 | Azul superior 1 | Unir as duas linhas de GND |
| 3 | J4 | Azul superior 3 | Botão e LED verde |
| 4 | E26 | Azul superior 21 | Piezo |
| 5 | D2 do Uno | D2 da breadboard | Botão (castanho) |
| 6 | D3 do Uno | J7 | LED verde (verde) |
| 7 | D4 do Uno | J9 | LED 1 (vermelho) |
| 8 | D5 do Uno | I11 | LED 2 (laranja) |
| 9 | D6 do Uno | E11 | LED 6 (violeta) |
| 10 | D7 do Uno | E16 | LED 5 (azul) |
| 11 | D8 do Uno | I16 | LED 3 (ocre) |
| 12 | D9 do Uno | J18 | LED 4 (turquesa) |
| 13 | D10 do Uno | E30 | Piezo |

## Hexágono dos LEDs

Cada LED ocupa **dois furos consecutivos na mesma fila**, com a perna comprida à esquerda. Não precisas de afastar as pernas para formar o hexágono.

- Em cima, coloca os LEDs 2 e 3 na fila J.
- Ao meio, coloca os LEDs 1 e 4 na fila F.
- Em baixo, coloca os LEDs 6 e 5 na fila D.

A disposição é simétrica. A distância horizontal entre os LEDs de cima é de cinco passos da grelha e a distância na diagonal é de cerca de quatro passos e meio.

## LEDs e resistências

Cada LED tem uma resistência em série. Nos seis LEDs numerados, a própria resistência faz a ligação à linha azul. No LED verde, a resistência fica entre o pino de sinal e a perna comprida.

| LED | Perna comprida (+) | Perna curta (−) | Uma ponta da resistência | Outra ponta |
|---|---|---|---|---|
| 1 | F9 | F10 | J10 | Azul superior 8 |
| 2 | J11 | J12 | I12 | Azul superior 11 |
| 3 | J16 | J17 | I17 | Azul superior 15 |
| 4 | F18 | F19 | J19 | Azul superior 17 |
| 5 | D16 | D17 | C17 | Azul inferior 15 |
| 6 | D11 | D12 | C12 | Azul inferior 10 |
| Verde | H3 | H4 | I7 | I3 |

### Faixas das resistências

- **LEDs 1 a 5** — corpo azul, cinco faixas. Vermelho, vermelho, preto, preto, castanho (220 Ω).
- **LED 6 e LED verde** — corpo bege, quatro faixas. Verde, azul, castanho, dourado (560 Ω).

As resistências funcionam nos dois sentidos. Para ler as cores, deixa a faixa de tolerância (castanha ou dourada) à direita.

## Botão e piezo

- **Botão** — encaixa as quatro pernas em F2, F4, E2 e E4, sobre a ranhura central. O sinal entra por D2 da breadboard e o retorno sai por J4. O código usa `INPUT_PULLUP`.
- **Piezo** — coloca as pernas em A26 (GND) e A30 (sinal). Os fios entram em E26 e E30, fora do corpo do piezo.

Antes de ligar o USB, confirma que as pernas metálicas das resistências não se tocam. Se usares o multímetro para verificar o botão, desliga o Uno do circuito e mede entre D2 da breadboard e J4. Só deve haver continuidade quando carregas no botão.
