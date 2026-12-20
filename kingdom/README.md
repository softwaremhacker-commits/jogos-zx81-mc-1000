# KINGDOM — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 37 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Edição ZX81 confirmada

*Kingdom*, de **Andrew Johnson**, teve edição ZX81 confirmada em
descrições públicas: listagem para **T/S1000 e ZX81** publicada em
**outubro de 1983** (e também em cassete). Regras das descrições
públicas: governar uma aldeia **estação a estação por cinco
anos**, repartindo a população entre **consertar o dique**,
**plantar milho** e **defender a aldeia dos ladrões**. Começa com
**$1.000, 1.000 pessoas e 2.500 sacas de milho**; na primavera
escolhem-se as sacas a plantar; dique ou defesa abaixo de
**população/2,2** traz **enchente** ou **ladrões**; milho plantado
abaixo de **2× a população** traz **fome**; estoque abaixo de 2× a
população obriga a **comprar milho a $15–19 a saca** e o excedente
pode ser **vendido a $5–9**. A cada estação chegam **0–9 novos
moradores**, a população cresce **20%** e o dinheiro rende **9%**.
Vence quem termina **mais rico**.

## O jogo

A cada estação você reparte o povo entre **A dique**, **B
plantio** e **C defesa** (a soma não passa da população; o padrão
sugerido é 46/8/46) e, na primavera, escolhe as **D sacas** a
plantar, que saem do estoque. Dique ou defesa abaixo de
população/2,2 (cerca de 45,5%) traz enchente ou ladrões, com
mortos e perdas de milho e dinheiro. No **outono** vem a colheita
de **3× as sacas plantadas**, limitada a 20 sacas por plantador
da primavera. Cada estação consome meia saca por pessoa; faltando
milho, há fome e mortos. Depois do relatório da estação, estoque
abaixo de 2× a população abre a **compra forçada** ($15–19) e
excedente abre a **venda** ($5–9). Nível **1–3** no título escolhe
o reinado de **3, 5 ou 7 anos** (padrão 5). No fim, a patente vai
de **FALIDO** a **LENDA VIVA** conforme o dinheiro; se o povo
acabar, a vila fica vazia e o reinado termina na hora. O recorde
guarda o maior dinheiro da sessão.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `1`/`2`/`3` escolhem os **anos** (3/5/7); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do joystick**
  começa pelo joystick; `H` ajuda.
- **Teclado:** `I`/`A` (ou `7`/`6`) escolhem o **campo**,
  `O`/`P` (ou `5`/`8`) **ajustam** em passos de 10 (segurar
  repete), `B` alterna o passo para **100**, `1`–`4` saltam para
  o campo, `M`/espaço/ENTER **confirma** o campo e avança.
- **Joystick 1:** cima/baixo escolhem o campo, esquerda/direita
  ajustam, **fogo** confirma, **cima+fogo** alterna o passo.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `kingdom.wav/.cas`, `kingdom-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `kingdom-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `kingdom-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): o painel é desenhado
em letras de bloco. **O EMU1000 não renderiza SG6**; essa
versão foi conferida no harness próprio do smoke test, pelo
datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `kingdom.bin` | 12661 | $3275 |
| `kingdom-basic.bin` | 12414 | $3453 |
| `kingdom-mono.bin` | 12725 | $32B5 |
| `kingdom-mono-basic.bin` | 12478 | $3493 |
| `kingdom-sg6.bin` | 12564 | $3214 |
| `kingdom-sg6-basic.bin` | 12317 | $33F2 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **Um jogador** (o original aceita qualquer número, cada um com
  sua aldeia); o nível 1–3 vira a duração do reinado (3/5/7 anos,
  padrão 5 como no original), e nome/idade/sexo e o título de
  rei/rainha/príncipe/princesa do original viram a patente final
  pelo dinheiro.
- A alocação é por setas/joystick em passos de 10/100, em vez de
  digitar os números; o padrão 46/8/46 já passa do limiar de
  enchente/ladrões, mas deixa poucos plantadores.
- Valores e ritmos são a interpretação desta conversão onde as
  descrições não detalham: desastre mata 6×(5–14) pessoas e custa
  milho/dinheiro proporcionais; colheita no outono de 3× o
  plantado limitada a 20 sacas por plantador da primavera;
  consumo de meia saca por pessoa a cada estação, com mortos de
  fome iguais à falta; tetos de 20.000 pessoas e 30.000 de
  milho/dinheiro (inteiro de 16 bits). O que as descrições
  afirmam — início com $1.000/1.000 pessoas/2.500 sacas, três
  trabalhos, limiar população/2,2, plantio de 2× a população,
  compra a $15–19, venda a $5–9, 0–9 recém-chegados, crescimento
  de 20% e juros de 9% por estação — foi seguido. É um jogo
  duro, como o original: fome e desastres reduzem a aldeia
  depressa se o plantio for pequeno.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar (o dinheiro) espelhado nas
  variáveis do modo, IRQ da ROM não encadeada e tick próprio de
  368 Hz; matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (ajustes redesenham só a linha do campo).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
governando de verdade: título, nível 1–3, ajuda, início pelo
teclado com $1.000/1.000 pessoas/2.500 sacas, alocação padrão,
seleção e ajuste dos campos com passo 10/100, primavera com
plantio, relatório sem desastre, compra forçada a $15–19, verão,
colheita de outono, venda do excedente a $5–9, inverno virando o
ano, enchente por dique fraco, fim do reinado com recorde, vila
vazia, nova partida, abandono e, em máquina fresca, início,
seleção, ajuste, passo e confirmação pelo joystick —
**40/40 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. Valores são forçados por poke apenas
para encurtar o reinado e provocar a enchente; as decisões são
jogadas na matriz simulada.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
