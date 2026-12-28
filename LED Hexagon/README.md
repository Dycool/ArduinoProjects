# Uno R3 · Hexágono de LEDs, botão e piezo

Os cinco programas usam a mesma montagem de 13 fios. O LED de controlo em D3 é branco no circuito e aparece a verde no desenho.

## Executar em RAM

Para parar qualquer programa em RAM, mantém o botão D2 premido durante **3 segundos**. O intérprete apaga todos os LEDs e silencia o piezo. Soltar o botão mantém o programa parado. Para voltar a executar, usa **LED Hexagon: Run in RAM**.

Abre um ficheiro `.hexagon` no VS Code e usa **LED Hexagon: Run in RAM** no menu de execução. Também podes executar na raiz do repositório com `python .vscode/uno.py run "LED Hexagon/DiceAuto/DiceAuto.hexagon"`. Para repetir ou mudar de programa, executa novamente. Cada ligação série reinicia o Uno. RESET e a perda de alimentação apagam o programa em RAM.

O [intérprete](Interpreter.ino) fica na flash. Usa a tarefa **LED Hexagon: Install interpreter (flash)** na primeira instalação, depois de alterar o intérprete ou depois de carregar outro sketch como Blink. O envio por USB usa `python -m pip install pyserial`. Fecha o monitor série antes de executar.

Os ficheiros `.ino` originais são versões autónomas. Ao executar um deles em RAM, o lançador abre o ficheiro `.hexagon` com o mesmo nome. Edita esse ficheiro para alterar o programa em RAM.

## Converter música

Em **Terminal → Run Task**, escolhe **LED Hexagon: Convert MIDI or MP3** e seleciona um ficheiro local `.mid`, `.midi` ou `.mp3`. Para instalar as dependências do [conversor](SongConverter/convert.py), usa `python -m pip install mido numpy soundfile`.

Abre o ficheiro gerado em `SongConverter/<nome da música>/` e escolhe **LED Hexagon: Run in RAM**. Se a música ultrapassar 200 instruções, executa cada parte numerada por ordem. Cada parte requer um novo envio para a RAM.

O piezo toca uma nota de cada vez e o respetivo LED acende em simultâneo.

- **MIDI** guarda as notas e os tempos. O conversor escolhe a nota mais aguda de cada acorde, ignora a percussão do canal 10 e acompanha as mudanças de andamento.
- **MP3** guarda áudio gravado. O conversor estima a frequência dominante a cada 40 ms. Gravações com uma melodia isolada dão melhores resultados. Se houver vários instrumentos, a nota escolhida pode acompanhar o baixo ou outro instrumento.

## Botão durante a música

Em Jingle Bells e nos programas compostos apenas por `note` e `wait`, um toque pausa a música e apaga o LED. Outro toque isolado retoma no mesmo ponto. Para parar, dá dois toques no espaço de 400 ms, mesmo com a música em pausa. A pressão de 3 segundos continua a parar qualquer programa.

## Instruções

Até 200 instruções, uma por linha. Usa `#` para comentários. Os tempos são inteiros em milissegundos até 65535. Os pinos dos LEDs vão de D3 a D9. O botão usa D2 e o piezo usa D10.

| Exemplo | Efeito |
|---|---|
| `led 3 1` | Liga D3. Usa 0 para desligar. |
| `wait 500` | Espera 500 ms. |
| `press 30`, `release 30` | Espera pelo botão premido ou solto durante 30 ms. Usa 0 para resposta imediata. |
| `tone 1000 180` | Inicia um tom de 1000 Hz durante 180 ms e avança logo. |
| `note 4 500 550` | Liga D4 e toca 500 Hz durante 550 ms. Desliga ambos antes de avançar. |
| `face 1` | Define a posição inicial do dado de 1 a 6, sem acender o LED. |
| `spin 40` | Avança a cada 40 ms até ao toque seguinte. |
| `roll 40 300` | Faz três voltas e abranda até à face sorteada. |
| `jump 1` | Salta para a primeira instrução. A contagem ignora comentários e linhas vazias. |

| Programa | Comportamento |
|---|---|
| [Dice](Dice/Dice.hexagon) | Um toque inicia a rotação a 40 ms por LED. Outro toque para e faz soar o piezo. |
| [DiceAuto](DiceAuto/DiceAuto.hexagon) | Um toque sorteia um número. Os LEDs abrandam até ao resultado e o piezo apita. |
| [BuzzerTest](BuzzerTest/BuzzerTest.hexagon) | Os LEDs 1 a 6 acompanham os tons de 250, 500, 1000, 2000, 3000 e 4000 Hz. |
| [JingleBells](JingleBells/JingleBells.hexagon) | Toca uma estrofe e o refrão com luzes sincronizadas. |
| [FFTTest](FFTTest/FFTTest.hexagon) | Emite um tom de 1000 Hz durante dois segundos. [Análise e resultados](FFTTest/README.md). |

## Montagem partilhada

Desliga a alimentação antes de alterar os fios. Se ainda tiveres a antiga montagem com o botão em D9, desliga primeiro os fios D2 a D9 no Uno, carrega um dos programas desta pasta e volta a desligar o USB antes de refazer as ligações. O botão desta versão usa D2.

![Esquema com 13 fios](Montagem.png)

## Como ler o esquema

Coloca a fila J em cima e a coluna 1 à esquerda. **D2 do Uno** é um pino do Arduino. **D2 da breadboard** é o furo da fila D, coluna 2.

Nas linhas azuis, conta só os furos da esquerda para a direita, começando em 1 e ignorando os intervalos entre grupos. O furo 10 é o último do segundo grupo de cinco. As linhas vermelhas ficam livres.

## Os 13 fios

| Fio | De | Para | Função |
|---|---|---|---|
| 1 | GND do Uno | Azul inferior 1 | Terra comum |
| 2 | Azul inferior 2 | Azul superior 1 | Unir as duas linhas de GND |
| 3 | J4 | Azul superior 3 | Botão e LED de controlo |
| 4 | E26 | Azul superior 21 | Piezo |
| 5 | D2 do Uno | D2 da breadboard | Botão (castanho) |
| 6 | D3 do Uno | J7 | LED de controlo (fio verde) |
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

Cada LED tem uma resistência em série. Nos seis LEDs numerados, a própria resistência faz a ligação à linha azul. No LED de controlo, a resistência fica entre o pino de sinal e a perna comprida.

| LED | Perna comprida (+) | Perna curta (−) | Uma ponta da resistência | Outra ponta |
|---|---|---|---|---|
| 1 | F9 | F10 | J10 | Azul superior 8 |
| 2 | J11 | J12 | I12 | Azul superior 11 |
| 3 | J16 | J17 | I17 | Azul superior 15 |
| 4 | F18 | F19 | J19 | Azul superior 17 |
| 5 | D16 | D17 | C17 | Azul inferior 15 |
| 6 | D11 | D12 | C12 | Azul inferior 10 |
| Controlo | H3 | H4 | I7 | I3 |

### Faixas das resistências

- **LEDs 1 a 5** — corpo azul, cinco faixas. Vermelho, vermelho, preto, preto, castanho (220 Ω).
- **LED 6 e LED de controlo** — corpo bege, quatro faixas. Verde, azul, castanho, dourado (560 Ω).

As resistências funcionam nos dois sentidos. Para ler as cores, deixa a faixa de tolerância (castanha ou dourada) à direita.

## Botão e piezo

- **Botão** — encaixa as quatro pernas em F2, F4, E2 e E4, sobre a ranhura central. O sinal entra por D2 da breadboard e o retorno sai por J4. Os dois dados usam `INPUT_PULLUP`.
- **Piezo** — coloca as pernas em A26 (GND) e A30 (sinal). Os fios entram em E26 e E30, fora do corpo do piezo.

Antes de ligar o USB, confirma que as pernas metálicas das resistências não se tocam. Se usares o multímetro para verificar o botão, desliga o Uno do circuito e mede entre D2 da breadboard e J4. Só deve haver continuidade quando carregas no botão.
