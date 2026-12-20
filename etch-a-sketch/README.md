# Etch-a-Sketch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Truth or Dare → Etch-a-Sketch

O cogitado era **Truth or Dare** (verdade ou desafio),
mas não há edição ZX81/TS1000 confirmada desse jogo:
nas buscas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff) não apareceu um Truth or Dare de
ZX81 — só a brincadeira de festa. Por isso houve troca,
com a pasta renomeada de `truth-or-dare/` para
`etch-a-sketch/` dentro da sequência 137.

Substituto: **Etch-a-Sketch**, programa de 1K de
*The ZX81 Pocket Book* (Trevor Toms, Phipps Associates,
1981, p. 44): as teclas de cursor desenham a linha
enquanto apertadas, como o brinquedo de dois botões.
O slug `etch-a-sketch` estava livre no catálogo, no
`repo/` e na sequência 137 (conferido antes de fixar o
substituto e de novo antes de escrever; o *Artist* já
convertido é outro programa).

Recriação original em C a partir da descrição pública,
com textos em pt-BR sem acentos e desenho próprio: sem
ROM, código ou arte copiados do original.

## O jogo e as adaptações

- Um desenho-alvo pontilhado aparece na lousa (casa,
  barco ou flor, desenhos próprios). Mova o cursor com
  a caneta abaixada para copiar o traço: cobrir 85% do
  alvo completa o desenho antes do tempo acabar.
- Ponto coberto vale 10; traço fora do alvo tira 5.
  Completar rende bônus de 200 mais 2 por segundo
  restante. São 3 desenhos por jogo, girando os motivos.
- Opções no título: **A** alterna o desenho inicial
  (casa/barco/flor), **B** alterna o tempo por desenho
  (60/90/120 s).
- Adaptações declaradas: o original era desenho livre,
  sem alvo nem pontos; o jogo de copiar, a cobertura de
  85%, a pontuação, os 3 desenhos, o tempo e as opções
  são desta conversão. Levantar a caneta (M/fogo) e
  sacudir para apagar (S, como virar o brinquedo de
  cabeça para baixo) também são adaptações.

## Controles

- Título: **A** desenho, **B** tempo, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P**/**A**/**Z** move desenhando
  (diagonal combinando), **M** levanta/abaixa a caneta,
  **S** sacode e apaga o traço. **T** pausa (ENTER
  volta, **T** de novo sai para o título), **R**
  recomeça a partida. **Q** é o baixo do joystick 1 e
  fica inerte no teclado.
- Joystick 1: direções movem desenhando, fogo
  levanta/abaixa a caneta (sem sacudir, pausa nem
  recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `etch-a-sketch` | `etch-a-sketch-basic` |
| RG6 fiel monocromática (preto sobre branco) | `etch-a-sketch-mono` | `etch-a-sketch-mono-basic` |
| SG6 em blocos (placar em blocos) | `etch-a-sketch-sg6` | `etch-a-sketch-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000 o
SG4/SG6 é global pela porta `$80`, sem mistura de texto e
blocos célula a célula, então o placar também é desenhado
em blocos. O EMU1000 não renderiza SG6 e não há teste em
hardware real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte
e rebobine a fita, digite `TLOAD` e aperte Play. Se não
carregar, use a fita `-basic` correspondente: monte,
`LOAD`, Play, e depois `RUN` (rebobine antes de tentar de
novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do
projeto do Freeway (alvo `+mc1000`), e confere
`BSS_END < $4000` (16 KB) nos seis builds:

- `etch-a-sketch.bin` — BSS_END `$26D5`
- `etch-a-sketch-basic.bin` — BSS_END `$28B3`
- `etch-a-sketch-mono.bin` — BSS_END `$26F8`
- `etch-a-sketch-mono-basic.bin` — BSS_END `$28D6`
- `etch-a-sketch-sg6.bin` — BSS_END `$2877`
- `etch-a-sketch-sg6-basic.bin` — BSS_END `$2A55`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
desenhar nas quatro direções, traço registrado, tempo
correndo, levantar/abaixar a caneta, sacudir e apagar,
pausa e recomeço e joystick (desenha com direita/baixo/
cima e levanta a caneta com o fogo), com conferência do
modo de vídeo, do BSS e do registrador 7 do AY.
Resultado: **35/35 verificações em cada versão** (CG6,
RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a
RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
