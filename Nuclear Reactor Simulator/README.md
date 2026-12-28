# Nuclear Reactor Simulator

Jogo de gestão de um reator fictício para **Arduino Uno R3** com uma breadboard de 400 pontos. O mesmo firmware corre o jogo, missões personalizadas e aplicações independentes.

[Como jogar a primeira partida](ComoJogar.md) · No dashboard, usa **Como jogar** ou F1.

[Montagem completa](montagem.png) · [16 fios entre o Uno e a breadboard](ligacoes.png) · [Esquema elétrico](esquema.svg) · [Cálculos e modelo do jogo](Engenharia.md) · [Criar programas em RAM](Programar.md)

## Sensores reais · firmware atual

O diagrama de 16 fios abaixo mostra a base. Para usar os sensores reais são necessárias mais duas ligações ao Uno. Na versão atual mantém D6 em A16. Nos diagramas anteriores troca A1 por A2 (F26) e A2 por A3 (J16). A1 recebe a luz e A5 controla o piezo. O desenho antigo do piezo em D11 não se aplica. Desliga USB e pilha antes de mexer.

- **A1 recebe luz** do grupo F30–J30, onde está o emissor. Com fio macho–macho usa G30. Com ficha fêmea podes retirar R14 de C10 e C13, pôr uma perna em G30 e encaixar a outra na ficha do fio que vai para A1. Mantém o metal afastado dos restantes terminais.
- **A4 recebe temperatura** da perna central do TMP36. Com fio macho–macho usa I22. Com ficha fêmea liga-a diretamente à perna central fora de G22, apenas se encaixar firmemente. Conserva as pernas exteriores em G21 e G23, face plana para a fila A. Nunca deixes os terminais encostados.
- **Piezo** liga o + ao A5 do Uno. Liga o − pelo cabo preto a A7 ou C7 da breadboard. Mantém R13 entre B7 e B4. Muda R12 para C4–N3. As duas resistências de 220 Ω ficam em série até à massa. Retira D11–B1. Não ligues o sensor de luz a A5.

No menu, tapa o sensor 3 s e prime B3. Descobre-o e aguarda 3 s antes de iniciar com B5. Sem contraste suficiente usa-se a leitura direta de luz. A temperatura fora de 5–45 °C gera aviso e o jogo assume 23 °C. Para verificar os sinais usa `python panel.py Apps/Sensores.panel` e observa A1 e A4 no dashboard se carregares a aplicação através dele.

## Montagem anterior de 16 fios · antes da troca de A1 e A2

**Instala o firmware atual antes de ligar B1 a D6.** A versão antiga usa D6 como saída. Se mudares de firmware, retira primeiro o fio de D6 com a alimentação desligada. Nunca ligues uma saída diretamente a um botão que fecha para a massa.

Para adaptar o painel anterior, desliga USB e pilha. Conserva as pontas no Uno e muda apenas as da breadboard. Se existirem W30, W35 ou W45, retira-os primeiro. A3, A4 e A5 ficam livres. A matriz e as 28 pontes locais mantêm-se.

| Fio | Mantém no Uno | Tira de | Coloca em | Função |
|---|---|---|---|---|
| W44 | A2 | I22 | **J16** | B2 a B5 por tensão |
| W47 | D6 | B10 | **A16** | B1 independente |

Os dois furos têm o número 16, em metades diferentes. J16 fica junto a J17, à esquerda do primeiro potenciómetro. Inclina o corpo de R6 para a esquerda, mantendo as pontas em I16 e P13 e sem tocar em outros terminais. H16 e J16 são equivalentes. Usa só um deles. Se um cabo não chegar, aproxima o Uno sem esticar os fios. Volta a ligar com os botões soltos. O TMP36, o fototransístor e o filtro de diagnóstico podem ficar montados. O programa simula a temperatura e a luz. A oficina identifica a avaria nos LEDs.

## Antes de começar

**Desliga o USB e a pilha antes de mexer nos fios.** Retira todas as ligações de outros circuitos. Neste projeto, D2 é uma saída e deve ligar-se à matriz através de uma resistência. Para a primeira instalação, segue o [guia de programação](Programar.md#instalar-o-firmware) com o Uno isolado.

Os testes de software e comunicação USB foram feitos sem periféricos. Confirma o encaixe real, os comprimentos dos fios, a identificação dos sensores, o brilho e as tensões. A versão base mostra o risco na barra vermelha ao manter B5 premido. Deixa o servo fora do circuito até se conhecer a sua corrente máxima. [Orçamento elétrico e limites](Engenharia.md)

Os diagramas 1–6 mostram os componentes e as pontes locais. Os diagramas 7–10 mostram os fios até ao Uno, agrupados por função. A ficha USB fica à direita em todos os desenhos. O Uno aparece acima ou abaixo da breadboard para facilitar a leitura. Podes deixá-lo na mesma posição durante toda a montagem.

No [mapa de ligações do Uno](ligacoes.png), segue o traço desde o pino até ao **ponto redondo** na breadboard. A etiqueta quadrada ao lado identifica o fio na tabela. Por exemplo, no diagrama 9, a etiqueta 04 indica o fio W04, que liga D2 ao furo I1. As cores ajudam a seguir os fios. Usa as coordenadas mesmo que tenhas fios de outras cores.

![Dez diagramas com as peças, a breadboard e as ligações ao Arduino Uno](montagem.png)

## Como ler a breadboard

Coloca **J em cima, A em baixo e 1 à esquerda**. Os 300 furos do centro estão divididos em 60 grupos de cinco. Dentro de cada grupo há uma mola metálica que une os cinco furos. Por exemplo, A7, B7, C7, D7 e E7 estão ligados. F7 até J7 formam outro grupo isolado. A ranhura central separa os dois. Mudar de número também muda de grupo.

Os 100 furos compridos junto aos bordos formam quatro barramentos. Dá a cada um a letra abaixo. Conta os **furos reais** de 1 a 25 da esquerda para a direita, saltando os intervalos entre grupos de cinco. A cor impressa é uma marca de orientação. É a cablagem que define a função.

| Do topo para baixo | Marca original | Função nesta montagem | Ligação ao Uno |
|---|---|---|---|
| S | Azul superior, exterior | Cátodos dos LEDs vermelhos | D8 |
| P | Vermelho superior, interior | Alimentação regulada | 5V |
| N | Azul inferior, interior | Massa comum | GND |
| Z | Vermelho inferior, exterior | Cátodos dos LEDs amarelos | D13 |

**Nunca unas S a N nem P a Z.** Os únicos barramentos de alimentação são P e N. Os pontos roxos identificam fios que saem da breadboard. Um cruzamento de traços representa fios a alturas diferentes. Só os furos indicados devem fazer contacto.

O pino **Uno D13** vai ao barramento Z. O **furo D13** pertence à fila D, coluna 13, e fica sem sinal de diagnóstico. O mesmo cuidado aplica-se a A0…A5 do Uno, à designação B1 do botão e às referências de peças como C1. Na tabela, tudo o que estiver na coluna dos terminais sem o prefixo “Uno” ou “Piezo” é um furo.

## Verificação a seco

1. **Multímetro.** Fio preto em COM e vermelho em V/Ω. Com a placa sem alimentação, seleciona continuidade e toca com uma ponta na outra. O apito indica um caminho condutor. Verifica A1–E1 e F1–J1. A1–F1 e A1–A2 devem ficar abertos. Verifica 1–25 em cada barramento e isolamento entre barramentos. Se uma linha tiver uma interrupção a meio, liga os dois segmentos da mesma letra com um fio extra em furos livres. Confirma novamente. A contagem abaixo assume linhas contínuas.
2. **Espaço.** Experimenta primeiro os cinco botões B–E e os dois potenciómetros na fila J, ainda sem fios. Cada botão deve ter dois pares ligados internamente, com espaçamento compatível com 5,08 × 7,62 mm. Os centros de botões vizinhos distam 7,62 mm. O corpo de um botão de 6 mm cabe neste passo. Se não encaixar sem esforço, retira-o e confirma a orientação com continuidade. Não uses os furos de C e D tapados pelos botões. Os eixos dos potenciómetros estão separados 20,32 mm. Insere os terminais na borda com o corpo a sair para cima da placa. Se os knobs se tocarem ou taparem a luz, usa só os eixos. Os potenciómetros azuis ocupam as filas F a J. Coloca a perna isolada na fila J e as duas exteriores na fila F. Antes de encaixar o corpo, prepara os fios nos furos livres das filas J e F. Os três furos da fila F ficam lado a lado, com o fio do cursor ao centro. Confirma o encaixe sem forçar nem dobrar as pernas.
3. **LEDs.** Os centros horizontais ficam separados 7,62 mm. Nas filas F e E deixa os corpos centrados sobre as próprias filas, sem os inclinar para a ranhura. Em J e A abre as pernas para alcançar a linha exterior. Dobra suavemente a alguns milímetros do plástico, com folga vertical para passar sobre a linha de alimentação. Os símbolos no desenho estão deslocados para tornar visíveis os furos. Confirma também espaço para os dois condensadores e conserva os terminais compridos até acabar o ensaio.
4. **Fios.** Separa 16 ligações ao Uno, 28 pontes locais e os dois fios macho–fêmea do piezo. Reserva os mais compridos para A0–A2 e alimentação. Usa os cabos compridos vermelho e preto em W02 e W01 se ambas as pontas encaixarem. Evita cobre exposto fora dos furos.
5. **Alcance.** Faz uma prova de alcance com os fios ao lado das peças. As tabelas dão a distância reta aproximada entre furos, sem curvas, alturas ou pernas de inserção. Para estimar os fios externos coloca o Uno por baixo do bordo A, USB para a direita, conector digital virado para a breadboard, D0 aproximadamente debaixo da coluna 16 e a 10 mm da fila Z. A posição na base pode mudar estas distâncias. Deixa margem para contornar teclas e levantar componentes. Se os fios não chegarem, aproxima e roda o Uno, ou usa uma ponte intermédia numa coluna completamente livre como A20–E20 **apenas se os furos estiverem acessíveis**. Verifica isolamento antes. Não estiques as pernas das peças nem unas dois contactos à força.
6. **Resistências.** Mede-as fora do circuito em Ω. Separa 5 × 560 Ω, 5 × 220 Ω, 1 × 1 kΩ, 1 × 10 kΩ e 2 × 4,7 kΩ. Uma resistência limita a corrente nos dois sentidos. Os condensadores eletrolíticos e LEDs têm polaridade. A faixa lateral do condensador indica o negativo. Usa apenas condensadores com tensão nominal superior a 5 V.

O mapa utiliza 177 furos distintos. Foi verificada a continuidade prevista de cada um dos 31 nós, incluindo os pares internos dos botões. A tabela segue as camadas da imagem. Começa pelos componentes mais baixos de cada zona, deixando os fios compridos para o fim. Monta inicialmente os fios do Uno só do lado da breadboard.

### Identificar as resistências da imagem

Começa na ponta oposta à faixa de tolerância, que fica mais afastada das outras. No código de quatro faixas, as duas primeiras são os algarismos e a terceira é o multiplicador. No de cinco faixas, há três algarismos antes do multiplicador. A faixa final dourada indica ±5% e a castanha ±1%. Por exemplo, verde, azul e castanho dão 56 × 10 = 560 Ω.

| Peças | Valor | Faixas da montagem.png |
|---|---:|---|
| R1–R5 | 560 Ω | Verde · azul · castanho · dourado |
| R6 | 1 kΩ | Castanho · preto · vermelho · dourado |
| R7–R9, R12 e R13 | 220 Ω | Vermelho · vermelho · preto · preto · castanho |
| R10 e R14 | 4,7 kΩ | Amarelo · violeta · vermelho · dourado |
| R11 | 10 kΩ ±1% | Corpo azul · de H23 para H30 · castanho · preto · preto · vermelho · castanho |

O desenho usa cinco faixas para 220 Ω e 10 kΩ e quatro para os restantes valores. Se o número de faixas diferir, confirma o valor com o multímetro. O valor medido é mais fiável do que a cor do corpo. Uma resistência pode ser instalada em qualquer sentido.

### 1 · Alimentação e potenciómetros

Os potenciómetros são divisores de tensão. As extremidades ficam em GND e 5 V. O cursor central fornece uma tensão variável para o conversor analógico do Uno. Mede com o multímetro quais são os dois terminais que mantêm 10 kΩ entre si independentemente da posição. O terceiro é o cursor. Prepara W01 e W02, mas só liga a alimentação depois das verificações.

| Peça ou fio | Terminais pela ordem de montagem | Função ou orientação | Mín. geométrico |
|---|---|---|---:|
| W01 · Massa comum | Uno GND → N23 |  | 63 mm |
| W02 · Alimentação | Uno 5V → P20 |  | 102 mm |
| Potência | F17 → J18 → F19 | GND · cursor · +5 V. Perna isolada na fila J. | — |
| W36 · Cursor | Uno A0 → F18 |  | 86 mm |
| W37 · +5 V | J19 → P16 |  | 7 mm |
| Refrigeração | F25 → J26 → F27 | GND · cursor · +5 V. Perna isolada na fila J. | — |
| W38 · Cursor | Uno A1 → F26 |  | 87 mm |
| W39 · +5 V | J27 → P22 |  | 7 mm |
| W40 · Massa principal | J17 → N13 | Contornar as teclas. | 35 mm |
| W41 · Massa do sensor | J23 → N19 |  | 35 mm |
| W42 · Massa do segundo comando | I23 → J25 |  | 6 mm |

### 2 · Botões e escada de resistências

Monta os cinco botões na metade inferior. Para B1, B16 e E16 têm continuidade permanente, B18 e E18 também. B16 só se liga a B18 ao carregar. Repete a verificação nas outras quatro colunas de teclas. Com a alimentação desligada, encaixa primeiro os cinco botões até ficarem assentes. Não prendas fios debaixo deles nem os forces entre teclas. Com a fila A em baixo, leva W31 e W32 pela esquerda de B1 e W33 e W34 pela direita de B5. Faz arcos com os fios isolados acima dos componentes fixos ou pelo exterior da placa. Mantém os êmbolos livres e testa se todos voltam a subir. A tabela indica a distância em linha reta. Para os desvios, escolhe fios mais compridos e dá prioridade a W32 e W33. R6 mantém A2 alto em repouso. As três resistências seguintes criam tensões diferentes consoante a tecla. R8 passa em arco por cima das ligações isoladas, junto ao bordo superior. R9 liga G24 a G28. Dobra as pernas para deixar o corpo junto à ranhura central, livre de P2 e dos botões. Deixa F24 e F28 acessíveis. W34 liga F28 a A28 pelo lado direito de B5. Se já montaste a versão anterior, desliga a alimentação e retira primeiro a ponte I28–N24. Muda também R11 e C1 como indicado na etapa 5. A metade F–J da coluna 28 passa a ser o sinal de B5 e não pode ficar ligada à massa. F26 e J26 pertencem ao cursor de P2. O SCRAM usa uma entrada dedicada com resistência interna. Ao montar, deixa os botões soltos.

| Peça ou fio | Terminais pela ordem de montagem | Função ou orientação | Mín. geométrico |
|---|---|---|---:|
| B1 · SCRAM | E16 → B16 → E18 → B18 | Os dois primeiros terminais formam um par permanente. Os últimos dois, outro. | — |
| W25 · Massa B1 | A18 → N15 |  | 7 mm |
| B2 · Frio | E19 → B19 → E21 → B21 | Os dois primeiros terminais formam um par permanente. Os últimos dois, outro. | — |
| W26 · Massa B2 | A21 → N17 |  | 7 mm |
| B3 · Purga | E22 → B22 → E24 → B24 | Os dois primeiros terminais formam um par permanente. Os últimos dois, outro. | — |
| W27 · Massa B3 | A24 → N20 |  | 7 mm |
| B4 · Oficina | E25 → B25 → E27 → B27 | Os dois primeiros terminais formam um par permanente. Os últimos dois, outro. | — |
| W28 · Massa B4 | A27 → N22 |  | 7 mm |
| B5 · OK | E28 → B28 → E30 → B30 | Os dois primeiros terminais formam um par permanente. Os últimos dois, outro. | — |
| W29 · Massa B5 | A30 → N25 |  | 7 mm |
| W47 · B1 · SCRAM | Uno D6 → A16 | Entrada com pull-up | 25 mm |
| W31 · B2 → escada | A19 → F16 | Contornar B1 pela esquerda. | 20 mm |
| W32 · B3 → escada | A22 → F20 | Contornar B1 pela esquerda. | 19 mm |
| W33 · B4 → escada | A25 → F24 | Contornar B5 pela direita. | 18 mm |
| W34 · B5 → escada | A28 → F28 | Contornar B5 pela direita. | 18 mm |
| R6 · 1 kΩ | I16 → P13 | Polarização da escada | — |
| R7 · 220 Ω | G16 → G20 | Degrau do teclado | — |
| R8 · 220 Ω | J20 → J24 | Degrau do teclado | — |
| R9 · 220 Ω | G24 → G28 | Degrau do teclado | — |
| W44 · Teclas B2 a B5 | Uno A2 → J16 | Escada de resistências | 96 mm |

### 3 · Matriz de LEDs e retornos

Monta primeiro as pontes baixas G–D e os fios que unem os cátodos. Depois eleva ligeiramente as resistências R1–R5 sobre os fios isolados. Uma ponta de cada resistência recebe a saída digital. A outra alimenta os quatro LEDs de uma posição. Os retornos de cor nunca vão diretamente à massa.

| Peça ou fio | Terminais pela ordem de montagem | Função ou orientação | Mín. geométrico |
|---|---|---|---:|
| R1 · 560 Ω | H1 → C2 | Limita a corrente da coluna 1 | — |
| W03 · Ânodos 1 | G2 → D2 | Ponte sobre a ranhura, por baixo da resistência. | 13 mm |
| W04 · Coluna 1 | Uno D2 → I1 |  | 62 mm |
| R2 · 560 Ω | H4 → C5 | Limita a corrente da coluna 2 | — |
| W05 · Ânodos 2 | G5 → D5 | Ponte sobre a ranhura, por baixo da resistência. | 13 mm |
| W06 · Coluna 2 | Uno D3 → I4 |  | 59 mm |
| R3 · 560 Ω | H7 → C8 | Limita a corrente da coluna 3 | — |
| W07 · Ânodos 3 | G8 → D8 | Ponte sobre a ranhura, por baixo da resistência. | 13 mm |
| W08 · Coluna 3 | Uno D4 → I7 |  | 56 mm |
| R4 · 560 Ω | H10 → C11 | Limita a corrente da coluna 4 | — |
| W09 · Ânodos 4 | G11 → D11 | Ponte sobre a ranhura, por baixo da resistência. | 13 mm |
| W10 · Coluna 4 | Uno D5 → I10 |  | 53 mm |
| R5 · 560 Ω | H13 → C14 | Limita a corrente da coluna 5 | — |
| W11 · Ânodos 5 | G14 → D14 | Ponte sobre a ranhura, por baixo da resistência. | 13 mm |
| W12 · Coluna 5 | Uno D7 → I13 |  | 52 mm |
| W13 · Retorno · Vermelho | Uno D8 → S16 |  | 58 mm |
| W14 · Cátodos · Azul | G3 → G6 |  | 8 mm |
| W15 · Cátodos · Azul | H6 → H9 |  | 8 mm |
| W16 · Cátodos · Azul | G9 → G12 |  | 8 mm |
| W17 · Cátodos · Azul | H12 → H15 |  | 8 mm |
| W18 · Retorno · Azul | Uno D9 → H3 |  | 72 mm |
| W19 · Cátodos · Verde | D3 → D6 |  | 8 mm |
| W20 · Cátodos · Verde | C6 → C9 |  | 8 mm |
| W21 · Cátodos · Verde | D9 → D12 |  | 8 mm |
| W22 · Cátodos · Verde | C12 → C15 |  | 8 mm |
| W23 · Retorno · Verde | Uno D12 → C3 |  | 70 mm |
| W24 · Retorno · Amarelo | Uno D13 → Z16 |  | 28 mm |

### 4 · LEDs por ordem de leitura

A perna comprida é o ânodo. O lado plano do invólucro costuma indicar o cátodo. Se as pernas tiverem sido cortadas, usa o teste de díodo fora do circuito. Algumas escalas não conseguem acender um LED azul. Confirma a polaridade no teste individual descrito abaixo.

| Peça ou fio | Terminais pela ordem de montagem | Função ou orientação | Mín. geométrico |
|---|---|---|---:|
| Vermelho 1 | J2 → S1 | Primeiro ânodo (+), depois cátodo (−). | — |
| Vermelho 2 | J5 → S4 | Primeiro ânodo (+), depois cátodo (−). | — |
| Vermelho 3 | J8 → S6 | Primeiro ânodo (+), depois cátodo (−). | — |
| Vermelho 4 | J11 → S9 | Primeiro ânodo (+), depois cátodo (−). | — |
| Vermelho 5 | J14 → S11 | Primeiro ânodo (+), depois cátodo (−). | — |
| Azul 1 | F2 → F3 | Primeiro ânodo (+), depois cátodo (−). | — |
| Azul 2 | F5 → F6 | Primeiro ânodo (+), depois cátodo (−). | — |
| Azul 3 | F8 → F9 | Primeiro ânodo (+), depois cátodo (−). | — |
| Azul 4 | F11 → F12 | Primeiro ânodo (+), depois cátodo (−). | — |
| Azul 5 | F14 → F15 | Primeiro ânodo (+), depois cátodo (−). | — |
| Verde 1 | E2 → E3 | Primeiro ânodo (+), depois cátodo (−). | — |
| Verde 2 | E5 → E6 | Primeiro ânodo (+), depois cátodo (−). | — |
| Verde 3 | E8 → E9 | Primeiro ânodo (+), depois cátodo (−). | — |
| Verde 4 | E11 → E12 | Primeiro ânodo (+), depois cátodo (−). | — |
| Verde 5 | E14 → E15 | Primeiro ânodo (+), depois cátodo (−). | — |
| Amarelo 1 | A2 → Z1 | Primeiro ânodo (+), depois cátodo (−). | — |
| Amarelo 2 | A5 → Z4 | Primeiro ânodo (+), depois cátodo (−). | — |
| Amarelo 3 | A8 → Z6 | Primeiro ânodo (+), depois cátodo (−). | — |
| Amarelo 4 | A11 → Z9 | Primeiro ânodo (+), depois cátodo (−). | — |
| Amarelo 5 | A14 → Z11 | Primeiro ânodo (+), depois cátodo (−). | — |

### 5 · Piezo e componentes opcionais

Só o piezo comunica com o Uno nesta etapa. As linhas de TMP36, W43, fototransístor, R10, R11, C1, R14 e C2 documentam peças que podes deixar no sítio. Se começares de raiz podes omiti-las.

Confirma primeiro a referência TMP36 no encapsulamento. Com a face plana voltada para ti, pernas para baixo, a sequência da esquerda para a direita é alimentação, saída e massa. Na placa, a face plana olha para a fila A. Usa a pinagem do fabricante para distinguir coletor e emissor do fototransístor. Se a identificação for incerta, faz o ensaio limitado por R10 e R11 descrito mais abaixo. Afasta a janela do sensor dos LEDs. R11 liga H30 a H23. Contorna P2 pelo lado da fila J, sem tocar em R8 ou R10. F23 e H23 partilham a massa de J23. Coloca C1 com o positivo em F30 e a faixa negativa em F23. Deixa espaço entre as pernas de C1 e R9. Inclina C1 para a ranhura e C2 para o exterior, à direita do LED 20. Os seus terminais devem ficar separados.

| Peça ou fio | Terminais pela ordem de montagem | Função ou orientação | Mín. geométrico |
|---|---|---|---:|
| TMP36 | G21 → G22 → G23 | Face plana virada para A. +5 V · sinal · GND. | — |
| W43 · Alimentação TMP36 | I21 → P18 |  | 9 mm |
| Fototransístor | J29 → J30 | Coletor · emissor. Identificar pela referência do componente. | — |
| R10 · 4,7 kΩ | I29 → P25 | Limite do coletor | — |
| R11 · 10 kΩ | H30 → H23 | Emissor à massa | — |
| C1 · 100 µF | F30 → F23 | + em F30, faixa − em F23. Filtra a luz. | — |
| R12 · 220 Ω | C1 → C4 | Proteção do piezo | — |
| R13 · 220 Ω | B4 → B7 | Em série com R12 | — |
| W46 · Som | Uno D11 → B1 |  | 71 mm |
| Piezo · vermelho | C7 → Piezo + | Fio macho-fêmea. Fêmea no terminal + do piezo, fora da placa. | — |
| Piezo · preto | N8 → Piezo − | Fio macho-fêmea. Fêmea no outro terminal. Manter as pernas separadas. | — |
| R14 · 4,7 kΩ | C10 → C13 | Filtro do ponto de teste | — |
| C2 · 100 µF | B13 → N14 | + em B13, faixa − em N14. Corpo voltado para fora. | — |

**Onde está o piezo?** Fica ao lado da breadboard sobre a base de plástico. Encaixa a ficha fêmea vermelha no pino + e a preta no outro pino. As pontas macho vão respetivamente para C7 e N8. Se os terminais do piezo forem demasiado finos para as fichas, usa dois grupos de cinco furos ainda isolados. Por exemplo, com passo de 10 mm e pernas flexíveis, experimenta A17 e A20 com o corpo para fora do bordo e duas pontes E17–C7 e E20–N8. Confirma a acessibilidade e isolamento antes de inserir. Este recurso alternativo ocupa as colunas 17 e 20 inferiores e acrescenta dois fios. O som sai do orifício do piezo. Deixa-o desimpedido.

## Primeira ligação e diagnóstico

1. **Sem energia**, confirma os resistores, orientações e cada ponta da tabela. A escala de continuidade deve confirmar P20–P13, N23–N21, S1–S16 e Z1–Z16. Entre P e N não deve existir curto permanente. Um condensador a carregar pode produzir uma indicação momentânea. Verifica que nenhum terminal nu toca no vizinho, em particular onde R1–R5, R11 e C2 atravessam outros grupos.
2. **Alimenta só as redes passivas primeiro.** Com o USB desligado, liga W01 e W02 ao Uno. Mantém desligados do Uno os fios de sinal. Liga o USB. Seleciona tensão contínua V⎓, escala acima de 5 V, preto em N21 e vermelho num furo livre P. Espera aproximadamente 5 V. Se houver queda acentuada, cheiro ou aquecimento, desliga imediatamente. Para estas medições o cabo vermelho fica em V/Ω. A entrada A/mA em paralelo entre 5 V e massa cria um curto.
3. **Testa os controlos antes da ligação das entradas.** Com a ponta preta em N21, mede na ponta livre de W36 e depois na de W38, ainda desligadas do Uno. Cada comando deve percorrer aproximadamente 0 V até à tensão P. Se o sentido estiver invertido, troca apenas os extremos do potenciómetro com a placa desligada, respeitando a distribuição das massas. Se montaste os sensores opcionais, podes medi-los localmente. Em H22, 0,75 V corresponde a cerca de 25 °C para um TMP36. Em I30 a luz deve elevar a tensão, e a sombra deve baixá-la ao fim de 2–3 segundos. Se variar pouco, confirma a identificação do fototransístor e a ligação do emissor. Desliga antes de o reposicionar. A corrente fica limitada por R10 e R11.
4. **Escada dos botões.** Antes de ligar W44, mede J16. Com alimentação de 5,00 V, espera 5,00 V em repouso, 0 V com B2, 0,90 V com B3, 1,53 V com B4 e 1,99 V com B5. Usa só uma destas quatro teclas de cada vez. B1 pode ser premido separadamente. No circuito desligado, B1 deve unir A16 a N apenas quando carregado.
5. **Desliga o USB**, termina os fios de sinal e volta a ligar. Deixa todos os botões soltos no primeiro segundo. B4 abre o ensaio. B3 avança um LED, B2 recua. O primeiro é vermelho. Percorre as 20 posições. B5 sai. Se ficar uma barra inteira apagada, verifica o retorno dessa cor. Se falhar a mesma posição nas quatro cores, verifica o resistor e a ponte G–D da coluna. Desliga antes de corrigir.
6. **Mede a queda direta de cada cor no ensaio.** Em vez de tentar tocar nas pernas encostadas, usa furos livres das mesmas redes. Para o primeiro LED de cada barra usa a ponta vermelha em H2. Ponta preta em S2, I3, B3 ou Z2 para vermelho, azul, verde ou amarelo respetivamente. Anota Vf. Para calcular a corrente usa a ponta vermelha em G1 e a preta em H2, mede a queda em R1 e divide por 560. Por exemplo, 2,8 V / 560 Ω = 5 mA. Se faltar uma cor, confirma o sentido do LED e testa-o sozinho. Fora do ensaio o multímetro vê a média dos impulsos.
7. **Ensaio dos botões.** Executa `python panel.py Apps/Teclas.panel`. Prime B1 a B5 por ordem. Cada botão deve acender o vermelho da mesma posição e tocar um som diferente. O azul e o verde acompanham os potenciómetros. Mantém B1 premido 3 s para sair.

## Primeira partida

1. No menu, a barra vermelha segue a potência e a azul segue a refrigeração. A verde indica a dificuldade com 1, 2 ou 3 LEDs. B2 alterna entre iniciação, operador e veterano. O arranque inicial é em operador. A amarela mostra a luz simulada, com um LED por cada 20%.
2. B3 percorre os níveis de luz simulada de 20 a 100%. O valor inicial é 60%. A temperatura ambiente varia automaticamente entre 22 e 26 °C.
3. Roda a potência para o mínimo (até 5%) e a refrigeração para perto de metade (mínimo 20%). Prime B5. Um tom grave de recusa indica que tens de corrigir os comandos. A animação dura 3 s. Para o primeiro pedido em operador, experimenta potência a meio e refrigeração entre 40 e 50%. Espera pelo aquecimento antes de corrigir.
4. **Segue a barra verde.** Durante 0,55 s a cada 2,4 s aparece um único ponto na posição 1, 2, 3, 4 ou 5. O pedido é, respetivamente, 30, 40, 50, 60 ou 70 MW. No resto do intervalo a barra mostra a produção em passos de 20 MW. Um corte breve de brilho indica que atingiste a tolerância. Se aparecer o padrão 1–3–5 a piscar a verde, a dívida à rede já atingiu 70%. Ajusta a produção para a reduzir.
5. **Vigia o núcleo.** Os cinco vermelhos entram aos 45, 65, 80, 95 e 108 °C simulados. A barra azul indica caudal, 20% por LED até encher. Os amarelos entram às 30, 55, 75, 95 e 105 unidades de pressão. Uma pulsação amarela 1–3–5 indica um evento solar. O calor adicional depende do nível de luz escolhido no menu. Uma luz vermelha total intermitente com alarme indica risco de pelo menos 70%.
6. **Sobrevive e pontua.** Ganhas pontos pela produção e por manter o pedido. A tolerância diminui e os eventos aceleram com o tempo. A bomba acima de 92% durante cerca de 25 s seguidos pode avariar. Reduz a potência antes de esgotar os recursos. Os danos de sobreaquecimento e sobrepressão acumulam-se até ao fim da partida.

| Comando em jogo | Efeito |
|---|---|
| B1 · SCRAM | Corta o pedido do núcleo, mantém o arrefecimento automático e inicia a paragem. Continua a haver calor residual. |
| B2 · Frio | Soma 60 pontos de caudal pedido durante 6 s. Começas com 4, 3 ou 2 reservas conforme a dificuldade. |
| B3 · Purga | Despressuriza durante 2 s, reduz temporariamente a produção e só volta a ficar disponível 9 s depois do toque. |
| B4 · Oficina | Abre ou fecha a reparação. A simulação continua. |
| Manter B5 | Mostra risco a vermelho, reservas a azul, dívida a verde e esforço da bomba a amarelo. |

### Como reparar

Quando as pontas das quatro barras piscam em simultâneo, existe uma avaria. Abre a oficina com B4, usa B2 para escolher uma barra e B5 para confirmar. A seleção começa sempre no vermelho. Podes usar B1 e B3 enquanto escolhes. O padrão intermitente 1–3–5 assinala a primeira avaria por ordem da tabela. A barra cheia indica a tua seleção. Podem existir várias ao mesmo tempo.

| Ordem | Barra | Avaria | Efeito |
|---|---|---|---|
| 0 | Nenhuma | Sem avaria | Sai com B4 |
| 1 | Vermelha | Sensor | Indicação 24 °C abaixo da temperatura simulada real |
| 2 | Azul | Bomba | Caudal normal reduzido a 55% |
| 3 | Verde | Turbina | Produção bruta reduzida a 58% |
| 4 | Amarela | Válvula | Purga enfraquecida |

A reparação demora 4 s. Se acertares nos primeiros 8 s da oficina, ganhas 30 pontos. Depois disso ganhas 10 pontos. Uma resposta errada acrescenta seis pontos de dano. A oficina fecha ao fim de 20 s. Se entretanto surgir uma avaria de prioridade superior, volta a observar o padrão.

### Fim de jogo e recordes

Atingir 100% de dívida força uma paragem. O SCRAM bem-sucedido termina após pelo menos 10 s, com núcleo abaixo de 65 °C, pressão inferior a 45 e potência residual do comando abaixo de 1%. A fusão ocorre aos 135 °C, às 140 unidades de pressão ou com 100% de dano. A animação dura 5 s e a pontuação fica reduzida a metade.

No resultado, lê as barras da vermelha à amarela como milhares, centenas, dezenas e unidades. Zero fica apagado. De 1 a 5 acendem-se os LEDs correspondentes. De 6 a 9 soma cinco ao número de LEDs que piscam. Por exemplo, 2 fixos, 1 a piscar, 0 e 4 fixos representam 2604. B2 alterna resultado e recorde e B5 regressa ao menu. Espera um segundo antes de cortar a alimentação para concluir uma eventual gravação. Os recordes do jogo base são persistentes por dificuldade. As missões personalizadas têm recordes temporários separados.

## USB, pilha e aplicações

Na pasta deste projeto abre um terminal PowerShell e executa `python dashboard.py`. Se necessário, instala a dependência com `python -m pip install pyserial`. Fecha o monitor série, escolhe a porta do Uno e clica em **Ligar** antes de começar. A abertura da porta reinicia o Uno. Escolhe **Abrir em RAM…** antes de ligar para usar uma missão ou uma aplicação diferente. Fecha a ligação para libertar a porta. O Uno continua a executar o programa que recebeu enquanto mantiver alimentação e não for reiniciado.

Para jogar autonomamente, desliga o USB e usa o conector da pilha de 9 V na entrada redonda do Uno apenas se for a ficha apropriada, centro positivo. Se o adaptador tiver pontas separadas, identifica a polaridade no multímetro antes de ligar o positivo a VIN e o negativo a GND do Uno. **Os 9 V ficam exclusivamente na entrada de alimentação do Uno.** A breadboard recebe 5 V regulados. Com pilha fraca, quedas de tensão podem provocar reinícios. O jogo base arranca sem PC. A mudança de alimentação apaga os programas em RAM.

O [guia de programação](Programar.md) explica como modificar o painel sem voltar a escrever na flash. O mapa elétrico é o do NRS. Para voltar à montagem física do Hexágono, desliga tudo, retira a cablagem do NRS e instala o respetivo firmware com o Uno isolado antes de refazer as ligações.
