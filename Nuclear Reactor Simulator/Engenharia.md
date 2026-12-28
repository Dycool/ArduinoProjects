# Engenharia do painel

[Montagem e regras](README.md) · [Esquema de ligações](esquema.svg) · [Intérprete](Programar.md)

## Viabilidade

Os dois barramentos interiores distribuem a alimentação. Os dois exteriores servem de retorno a duas barras de LEDs. Este arranjo permite manter os quatro indicadores, os cinco botões e ambos os sensores ativos numa placa de 400 pontos. O piezo fica fora da placa, com o terminal positivo em A5 e o negativo ligado a A7 pelo fio preto. A pilha e o USB são alternativas. A base de montagem é opcional.

A verificação lógica tratou cada meia coluna como uma rede, uniu os barramentos contínuos, fios e pares permanentes dos botões e verificou os 20 pares ânodo/cátodo, entradas, ligações de alimentação, filtros e ausência de furos repetidos. São 17 fios do Uno à breadboard, 28 pontes locais e um retorno do piezo. O positivo entra diretamente em A5. Com o filtro antigo montado, ficam ocupados 177 furos. Cada tecla de B2 a B5 tem uma posição distinta da escada. Para uma breadboard de passo 2,54 mm, as distâncias locais em linha reta das 28 pontes são aproximadamente 6 a 35 mm. Os fios para o Uno dependem da posição da base.

Uma validação geométrica por coordenadas não determina o comprimento útil dos fios, o diâmetro dos condensadores, o relevo da base, o formato dos botões, das pernas dos potenciómetros ou do fototransístor. As verificações a seco do README fazem parte da montagem. Se um corpo impedir a inserção de outro, mantém a placa desligada. Podes deslocar um terminal para outro furo livre do **mesmo grupo de cinco**. Mantém as pernas expostas afastadas. Confirma sempre continuidade após a troca.

## Pinos e circuitos

| Uno | Direção | Função |
|---|---|---|
| D0, D1 | RX, TX | Porta série USB a 115200 baud. Reservados. |
| D2, D3, D4, D5, D7 | Saída ou alta impedância | Ânodos das posições 1–5, cada coluna com 560 Ω |
| D8, D9, D12, D13 | Saída ou alta impedância | Retornos vermelho, azul, verde e amarelo. O LED L integrado acompanha D13 através do circuito da placa. |
| D6 | Entrada digital com pull-up | B1 em A16. D6 nunca deve ser saída com este fio ligado |
| D10 | Entrada livre por defeito | Reserva OC1B para ponteiro opcional |
| D11 | Livre | Sem fio |
| A5 | Saída | Piezo com R13 e R12 no retorno à massa |
| A0, A2 | Entradas ADC | Cursores de potência e caudal |
| A3 | Entrada ADC | Escada B2–B5 em J16 |
| A1, A4 | Entradas ADC | Luz e TMP36, respetivamente |
| 5V, GND | Alimentação | P20 e N23. Os restantes pinos de alimentação e referência ficam livres. |

### Porque bastam nove pinos

Uma saída fornece corrente, outra recebe-a. Exemplo do LED 7, segundo azul: D3 → R2 → C5 → D5 → G5 → F5 → LED → F6 → pontes até H3 → D9 → massa interna. Neste percurso, D5 é um **furo**. R2 limita a corrente. A corrente só percorre o LED com o ânodo mais positivo. Os pinos inativos ficam como entradas sem resistência interna de polarização. A cada comutação o programa desliga primeiro o retorno, desliga as colunas anteriores e só depois aplica a nova seleção.

A matriz comum simplifica a mistura de cores. Só uma linha de cor é selecionada por instante. Cada LED ativo tem a sua resistência de coluna. Dois LEDs simultâneos pertencem sempre à mesma cor e a colunas diferentes. No Charlieplexing, uma combinação de LEDs de tensão direta baixa pode criar um caminho alternativo quando se tenta acender um LED de tensão mais alta.

Um ciclo tem 12 intervalos de 500 µs. Em cada cor há três intervalos, posições 1+2, 3+4 e 5. Um ponto aceso recebe 1/12 do tempo, com repetição de 166,7 Hz. No ensaio o programa repete só a posição escolhida, quase em contínuo. O brilho em jogo será inferior ao do ensaio. A luminosidade percebida varia também com a eficiência de cada cor. A medição de Vf e o teste visual das 20 posições permitem confirmar o lote.

### Corrente

Para uma estimativa, usa I = (Vcc − Vf) / R. A queda nos transístores internos do microcontrolador reduz ligeiramente a corrente real. A tabela usa 5 V e valores de exemplo, a substituir pelas medições do ensaio.

| Cor | Vf de exemplo | Corrente no impulso | Média no jogo |
|---|---:|---:|---:|
| Vermelho | 1,9 V | 5,54 mA | 0,46 mA |
| Azul | 3,2 V | 3,21 mA | 0,27 mA |
| Verde | 2,2 V | 5,00 mA | 0,42 mA |
| Amarelo | 2,1 V | 5,18 mA | 0,43 mA |

Com todos os LEDs ativos, a média da matriz é 5 × (5,54 + 3,21 + 5,00 + 5,18) / 12 ≈ 7,9 mA. Em condições conservadoras de 5,25 V, 560 Ω −5% = 532 Ω e Vf de 1,6 V, cada coluna fornece no máximo 6,86 mA e a linha recebe 13,72 mA. Mesmo com queda nula nos LEDs, o limite teórico das duas resistências é 19,74 mA e cada resistência dissipa até 52 mW. Este cálculo pressupõe que as resistências estão efetivamente em série. Um fio direto a uma saída escapa a esse limite.

A [pinagem oficial do Uno](https://content.arduino.cc/assets/A000066-full-pinout.pdf) indica 20 mA por I/O. Os 40 mA por pino e 200 mA nos terminais de alimentação do [ATmega328P](https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf) são máximos absolutos. Para o circuito base, o grupo de saídas D2–D7 fornece até 19,74 mA no limite resistivo. D8–D13 recebe até 19,74 mA da matriz. A5 comuta o piezo, limitado a cerca de 12,6 mA por degrau de 5,25 V através de 418 Ω mínimos. Mesmo agregados estes valores ficam abaixo do limite de grupo mais restritivo de 100 mA. A comutação ocorre por impulsos. As entradas ADC têm alta impedância.

| Outro consumo a 5 V | Cálculo ou limite |
|---|---|
| Potenciómetros | 2 × 5 / 10000 = 1 mA |
| Teclado | Até 5 mA com B2 e 0,25 mA com B1 |
| Luz | Até 1,07 mA ao carregar C1 por R10. Em regime, cerca de 0,34 mA através de R10 + R11. |
| Temperatura | Cerca de 0,05 mA em funcionamento normal |
| Filtro R14/C2 | Sem ligação ao Uno |
| Piezo passivo | Pico resistivo estimado 11,4 mA para uma transição de 5 V. A média depende do som e da capacitância. |

Com uma hipótese de 50 mA para a própria placa, reservando 20 mA para a matriz e arredondando os restantes limites para cima, planeia cerca de 95 mA sem servo. É uma previsão para dimensionar, não uma leitura do multímetro. A 5 V são aproximadamente 0,48 W. Com 9 V e 95 mA, a perda total aproximada na regulação linear e proteção é (9 − 5) × 0,095 ≈ 0,38 W. A autonomia depende da capacidade útil da pilha a esta carga e da queda de tensão. O [Uno R3](https://store.arduino.cc/products/arduino-uno-rev3) recomenda 7–12 V na entrada externa e tem proteção USB de 500 mA.

### Limite do servo

A alimentação do servo depende da tensão nominal e da corrente de bloqueio do modelo escolhido. Um servo de referência da [documentação Arduino](https://docs.arduino.cc/learn/electronics/servo-motors/) pode atingir 800 mA. Com o orçamento acima isso representaria 895 mA. Mesmo 200 µF a fornecer 0,5 A extra com queda máxima de 0,5 V durariam apenas C × ΔV / I = 0,2 ms. Os dois condensadores deste projeto já estão dedicados aos filtros.

Um multímetro comum pode não captar o pico. Não bloqueies o eixo para o medir. Sem especificação do servo e sem fonte regulada com margem comprovada, **deixa os três fios do servo desligados**. Não apliques 9 V ao motor. A configuração padrão utiliza B5 e a barra vermelha como indicador virtual do ponteiro. O dashboard apresenta a percentagem exata. D10 está reservado e o código de impulsos fica condicionado a `useServo`. Uma versão com servo requer validação elétrica própria antes de ativar esse perfil.

## Entradas, filtros e calibração

- O ADC tem 1024 níveis. Com referência de 5 V cada nível representa aproximadamente 4,88 mV. Em A0 e A2 o cursor é lido como percentagem entre os extremos. Os 10 kΩ de cada potenciómetro limitam a corrente entre as duas linhas de alimentação.
- O [TMP36](https://www.analog.com/media/en/technical-documentation/data-sheets/TMP35_36_37.pdf) fornece 0,5 V a 0 °C e acrescenta 10 mV por grau. T = (Vout − 0,5) × 100. O firmware aceita 5–45 °C como gama ambiente do jogo. Fora dela usa 23 °C e dá aviso. Um sensor a fornecer uma leitura plausível mas incorreta exige comparação com uma referência conhecida.
- R10 limita a corrente do coletor. R11 transforma a corrente do emissor em tensão. C1 alisa variações rápidas. No escuro a descarga tem constante de tempo de 10 kΩ × 100 µF = 1 s. Em iluminação forte o divisor limita o valor teórico a cerca de 3,4 V. A calibração de dois pontos é feita por B3 e B5 no menu. Se o contraste for inferior a 25 contagens usa-se a leitura direta. Desloca a janela do sensor para longe da luz dos LEDs se houver realimentação.
- Uma entrada é lida a cada 2 ms. Descarta-se a primeira conversão depois de mudar de canal. A0 e A2 usam média exponencial com peso 1/8 a cada 10 ms. Os limites de calibração estão em Panel.h.
- A3 tem R6 = 1 kΩ para +5 V. Uma tecla acrescenta 0, 220, 440 ou 660 Ω para a massa. ADC ≈ 1023 × R / (1000 + R). Centros 0, 184, 313 e 407. O programa aceita 0–64, 130–235, 260–350 e 370–460. Durante o arranque mantém as teclas soltas por pelo menos 300 ms para validar o repouso acima de 950. Uma transição deve durar 25 ms. D6 usa a resistência interna de pull-up e a mesma filtragem. B1 prevalece sobre a escada.
- D6 permanece em INPUT_PULLUP mesmo em aplicações RAM. O filtro R14/C2 fica desligado do Uno. Na oficina, a barra com os LEDs 1, 3 e 5 identifica a avaria desde a abertura.

## Motor de simulação

[Plant.h](Reactor/Plant.h) contém o modelo de jogo. Cada passo dura 0,1 s. Os coeficientes e unidades são fictícios. A simulação usa os estados menu, ensaio, arranque, serviço, desligamento, fusão e resultados.

1. A potência interna Q aproxima-se da ordem de potência em 1/28 do erro por passo, ou 1/6 durante SCRAM com ordem zero. O calor residual H converge para Q em 1/160 do erro. Ao cortar a potência o núcleo continua quente.
2. O caudal F converge para a ordem em 1/15 do erro. Bomba avariada multiplica a ordem por 0,55 e o reforço acrescenta 60. O esforço sobe 0,4 por passo acima de 92% e desce 0,22 caso contrário. Ao atingir 100 há avaria e regressa a 20.
3. Entrada térmica = 0,155 Q + 0,03 H + 0,055 máx(Q − 82, 0) + sol. Um evento solar acrescenta 0,04 × luz em percentagem. A cada passo T aumenta 0,1 × [entrada − (T − ambiente) × (0,038 + 0,0027 F)].
4. A pressão converge em 1/50 do erro para 0,85 (T − 35) + 0,5 Q + 0,06 F. A purga remove 2 por passo ou 0,45 com avaria da válvula. Limites 0–160.
5. O rendimento cresce de 0,65 a 1 entre 24 e 74 °C. Produção líquida = Q × rendimento × fator de turbina − 0,125 F − 12 durante purga, limitada a 0–100 MW. Acumula-se produção / 36 em kWh por passo em serviço.
6. Os danos sobem 0,012 por grau acima de 98 e 0,014 por unidade acima de 103 de pressão por passo. O risco é o maior de danos, 2 × (T − 70) e 2 × (pressão − 75), entre 0 e 100. A indicação avariada não mascara os limites de proteção.
7. O grau começa em 0, 1 ou 2, sobe a cada 90 s e fica limitado a 6. Os pedidos seguintes duram 31 − 2 × grau segundos. O intervalo entre avarias após a primeira é de 39 − 4 × grau mais 0–11,9 s. A máscara de quatro bits permite acumular avarias. A luz, o esforço e as encomendas evoluem em paralelo. Cada partida usa o instante da interação e uma amostra ADC para variar os eventos.
8. O erro máximo aceite é 10 − grau MW. A cada segundo dentro da margem a dívida desce 3. Fora dela sobe 1, ou 2 se o erro exceder 18 MW, mais 0,12 × grau. A pontuação por segundo é (produção / 35 + bónus) × (1 + 0,25 × dificuldade inicial). O bónus é zero fora da margem ou 4 + 0,5 por segundo consecutivo de acerto até dez. Há ainda reparações e bónus de missões. O máximo é 9999.

## Arquitetura e verificação

[Reactor.ino](Reactor/Reactor.ino) coordena as tarefas com contadores sem sinal e diferenças de tempo. [Panel.h](Reactor/Panel.h) controla as entradas e a matriz. [Programs.h](Reactor/Programs.h) recebe e verifica o programa. [PanelApp.h](Reactor/PanelApp.h) opera a montagem sem o motor de jogo. [Records.h](Reactor/Records.h) mantém os três recordes em 30 bytes da EEPROM, endereços 960–989. Reserva essa zona se outros projetos usarem a mesma placa. Cada nível tem duas cópias de cinco bytes com geração, pontuação e CRC. A nova cópia é invalidada primeiro e confirmada no final. Se faltar energia fica a anterior. Só um novo máximo no jogo base produz escrita, um byte de cada vez com `EEPROM.update`.

| Recurso | Utilização |
|---|---|
| Timer0 | Relógio Arduino sem alteração do prescaler. Sem PWM em D6 |
| Timer1 | Livre a 2 MHz. Comparação A a cada 1000 contagens para a matriz. Comparação B reservada para o sinal do servo em D10, 1200–1800 µs com período de 20 ms, desativada por defeito. A biblioteca Servo também tomaria o Timer1 e por isso não é carregada. |
| Timer2 | `tone()` no piezo. D3 é apenas digital. O fim de cada som é agendado por `millis()`. |
| USB | Pacotes a 5 Hz. Prefixo A5 5A hexadecimal, 50 bytes de dados e CRC8 de polinómio 0x07. O [dashboard](dashboard.py) valida o CRC e volta a sincronizar após dados parciais. |
| Memória | 19 454 de 32 256 bytes de programa, 943 de 2048 bytes de SRAM estática, incluindo os dois bancos de 240 bytes. Restam 1105 bytes para variáveis locais e pilha. Sem alocação dinâmica no código do jogo. A margem é a diferença indicada pelo linker, não uma medição do pico de pilha. |

O compilador AVR e a verificação de flash confirmaram os 19 454 bytes. Na versão anterior, num ensaio em PC com registos, ADC, EEPROM e relógio simulados foram exercitados os três níveis, 100 sementes por nível, falha térmica, perda de rede, SCRAM, reparações, interrupção de escrita e transferências com CRC errado ou incompletas. O Uno sem componentes externos confirmou as duas missões e as duas aplicações por USB. Um programa temporário selecionou por ordem os 20 bits de LED e voltou ao menu. A confirmação física de tensões, luminosidade, botões e som segue o plano de bancada no [README](README.md).
