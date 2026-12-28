# Programar a montagem do NRS sem gravar a flash

O Uno contém o motor do jogo e dois modos de execução de instruções em RAM. O arranque normal abre o jogo base. Uma missão altera o jogo. Uma aplicação toma conta do painel e suspende o motor. A montagem física é sempre a mesma.

## Painel compacto

A2 lê a refrigeração, A3 lê B2 a B5 e D6 lê B1. O dashboard identifica o perfil pelo bit 5 do campo de flags e B1 pelo bit 6. O bit 7 indica sensores reais. Por defeito, `read temp` lê o TMP36 em A4 e `read light` lê o fototransístor em A1. A5 é a saída do piezo. A leitura bruta de A5 devolve zero. [Sensores](Apps/Sensores.panel) mostra as duas leituras. A compilação opcional com `-DNRS_SIMULATED_ENV` mantém o perfil de 16 fios sem sensores. `voltage` é ignorado, incluindo no modo de teste. Para ensaiar os cinco botões usa [Teclas](Apps/Teclas.panel).

O perfil antigo só pode ser compilado com `-DNRS_FULL_PANEL` e requer a cablagem antiga. **Antes de instalar esse perfil, desliga a alimentação e retira o fio de D6 para A16.** Nesse perfil D6 é uma saída para B10, A5 liga a A16, A4 a H16, A3 a G30 e A2 a I22.

## Carregar

Abre o PowerShell na pasta deste guia. É preciso Python 3 e `python -m pip install pyserial`. Fecha o monitor série e escolhe **um** dos métodos.

- **Com dashboard.** Executa `python dashboard.py`. Seleciona o Uno, clica em **Abrir em RAM…**, escolhe o ficheiro e clica em **Ligar**. Para mudar de programa, clica em **Desligar**, escolhe outro e liga de novo. **Jogo base** retira a seleção para a próxima ligação.
- **Sem dashboard.** Usa um dos comandos abaixo. O terminal termina depois de receber a confirmação. Para indicar a porta manualmente, usa `--port` seguido do nome da porta série atribuída pelo sistema. Sem esse argumento o lançador reutiliza a deteção de Uno do repositório. Acrescenta `--check` para validar a sintaxe sem abrir a porta.

```powershell
python panel.py Apps/Instrumentos.panel
python panel.py Apps/Reflexos.panel
python panel.py Missoes/Escola.reactor
python panel.py Missoes/Eclipse.reactor
```

As aplicações começam imediatamente. Mantém B1 premido três segundos para voltar ao menu. As missões arrancam com B5, como o jogo base. Abrir a porta USB reinicia esta placa. Se ligares o dashboard depois de um envio pelo terminal, o reinício perde o programa. Escolhe o ficheiro no próprio dashboard para usar ambos. Um RESET ou uma interrupção da alimentação devolve o jogo base.

## Aplicações independentes

[Instrumentos](Apps/Instrumentos.panel) transforma as barras em mostradores de potência, refrigeração, luz e temperatura. B5 toca um som cuja frequência depende dele. [Reflexos](Apps/Reflexos.panel) é um jogo autónomo. B5 começa. Espera pela cor e toca em B1 para vermelho, B2 para azul, B3 para verde ou B4 para amarelo. Tens cerca de um segundo. Cinco acertos seguidos dão vitória. Uma antecipação ou um erro termina a ronda.

Cria um ficheiro com extensão `.panel`. Cada instrução ocupa uma linha. Os comentários começam com `#`. Uma etiqueta como `inicio:` nomeia a instrução seguinte. Há oito registos `r0` a `r7` com valores inteiros de 0 a 255, inicialmente zero. Máximo de 79 instruções mais o marcador de aplicação. Ao chegar ao fim regressas ao menu.

### Exemplo de controlo individual

```text
inicio:
clear
led 7 1
led 20 1
wait 500
led 7 0
wait 500
goto inicio
```

O segundo azul e o quinto amarelo acendem. Ao fim de meio segundo o azul apaga-se e o amarelo mantém-se. O ciclo repete-se. A numeração segue as barras da esquerda para a direita, vermelho 1–5, azul 6–10, verde 11–15, amarelo 16–20.

| Exemplo | Efeito |
|---|---|
| `read r0 pot1` | Lê `pot1`, `pot2` ou `light` em 0–100, `temp` em °C, `keys` como máscara de teclas ou `a0`…`a5` em 0–255. A luz usa o ADC filtrado com 700 como referência de 100%. |
| `set r0 50`, `copy r1 r0` | Escreve um valor ou copia o segundo registo para o primeiro. |
| `add r0 5`, `sub r0 10`, `div r0 2` | Soma e subtração saturam em 0–255. Divisão inteira por uma constante de 1 a 255. |
| `random r2 4` | Sorteia de 0 a 4 inclusive. |
| `ifge r2 3 alto` | Salta para a etiqueta se r2 for maior ou igual a 3. |
| `on b2 frio`, `held b1 sair` | Consome um toque pendente, ou verifica se a tecla está premida. Um toque pendente por tecla. B1 é independente. De B2 a B5 lê-se uma de cada vez. Na máscara, B1 vale 1, B2 vale 2, B3 vale 4, B4 vale 8 e B5 vale 16. |
| `goto inicio`, `wait 120` | Salta ou aguarda 1–65535 milissegundos. Os botões continuam a ser lidos. |
| `bar blue r1`, `dot red r2` | Barra percentual ou ponto na posição r2 módulo 5, com 0 à esquerda. Cores disponíveis: `red`, `blue`, `green`, `yellow`. |
| `mask green 21` | Máscara de cinco bits de 0 a 31. Os bits 1, 2, 4, 8, 16 correspondem aos cinco LEDs. 21 acende os LEDs 1, 3 e 5 da fila verde. |
| `clear`, `led 1 1`, `led 1 0` | Apaga as quatro barras, liga o LED 1 ou apaga o LED 1. |
| `tone 1000 200`, `play r0 100`, `mute` | Som assíncrono. Frequência fixa de 40–5100 Hz em passos de 20 Hz ou 100 + 10 × r0 Hz. Duração de 10–2550 ms em passos de 10 ms. Usa `wait` se quiseres ouvir o som antes da instrução seguinte. |
| `voltage r0` | Só no perfil antigo, TP recebe 0–100% de Vcc por PWM filtrado. Aguarda 2,5 s para uma medição estável. |
| `servo r1` | Define posição percentual para o perfil de servo. A configuração padrão mantém D10 desligado. |
| `stop` | Apaga as saídas da aplicação e devolve o menu do reator. |

As barras são atualizadas de 25 em 25 ms. Para veres uma alteração, mantém-na pelo menos 40 ms. A máquina virtual limita cada passagem a 12 instruções. Mesmo um ciclo sem espera deixa tempo para B1, a aquisição e a telemetria.

## Missões do reator

[Escola](Missoes/Escola.reactor) conduz um exercício de cerca de 90 segundos com uma avaria e uma tempestade solar. [Eclipse](Missoes/Eclipse.reactor) repete turnos adaptados ao risco e à dívida. Um ficheiro `.reactor` pode ter até 80 instruções. Usa etiquetas e comentários como nas aplicações. O relógio das missões tem passo de 100 ms e começa depois do arranque. Até oito instruções são processadas por passo.

| Instrução | Efeito |
|---|---|
| `auto 7` | Soma os sistemas automáticos desejados. 1 = pedidos, 2 = avarias, 4 = sol. 0 deixa todos por conta do guião. Os danos de utilização continuam ativos. |
| `target 50` | Pedido de 30, 40, 50, 60 ou 70 MW. |
| `fault 2` | Provoca a avaria 1–4 da tabela da oficina. |
| `sun 12`, `charges 3`, `bonus 30` | Evento solar de 0–25 segundos, define 0–5 cargas, ou soma 0–255 pontos. |
| `wait 10` | Espera de 1 a 255 **segundos**. |
| `ifheat 90 quente`, `ifrisk 60 perigo`, `ifdebt 50 rede` | Salta ao atingir ou ultrapassar a temperatura real, risco ou dívida indicados. |
| `ifmatch acerto`, `goto ciclo` | Salta se o último pedido foi satisfeito ou salta sempre. |
| `scram`, `end` | Inicia o desligamento ou termina apenas o guião, mantendo a simulação com a configuração atual. |

## Instalar o firmware

A flash contém código C++ compilado. Alterações ao motor, às ligações, à calibração fixa ou ao conjunto de instruções exigem uma nova compilação e gravação. Os programas são instruções de três bytes interpretadas na SRAM. A placa confirma `REACTOR1` a 115200 baud. O PC envia `RX`, o número de instruções, o programa e um CRC16 XMODEM com valor inicial 0xFFFF e byte baixo primeiro. Um segundo banco permite validar comprimentos, instruções e CRC antes de ativar o novo programa. Uma transferência incompleta expira em 750 ms de inatividade. A placa responde `LOADED` ou `REJECTED`.

Para instalar o firmware, retira os fios do Uno e liga-o por USB. No Arduino IDE, abre [Reactor.ino](Reactor/Reactor.ino), seleciona Arduino Uno e a porta série correspondente e carrega o sketch. Em alternativa, na raiz do repositório, executa `python .vscode/uno.py upload "Nuclear Reactor Simulator/Reactor/Reactor.ino"`. Para apenas compilar usa `build` em vez de `upload`. O programa normal para enviar ficheiros do NRS é [panel.py](panel.py).
