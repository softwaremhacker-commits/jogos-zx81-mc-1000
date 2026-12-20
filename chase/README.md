# Chase — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Tag → Chase

O cogitado era **Tag** (pega-pega), mas não há edição
ZX81/TS1000 confirmada desse jogo: o *Tag* do
Timex/Sinclair Computers usa `BORDER`, `PAPER`, `INK` e
`FLASH`, comandos do BASIC do TS2068/Spectrum que o ZX81
não tem; e o *Tag* da Sinclair Library é do Sinclair QL.
Nas buscas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff) não apareceu um Tag de ZX81. Por
isso houve troca, com a pasta renomeada de `tag/` para
`chase/` dentro da sequência 136.

Substituto: **Chase**, listagem para ZX80/ZX81 da revista
SYNC, vol. 2 nº 5 (set/out 1982), catalogada no
Timex/Sinclair Computers: jogo de sobrevivência num campo
de 20×10 cercado por uma cerca letal, com minas
espalhadas e robôs guerreiros perseguindo o jogador; o
objetivo é sobreviver o máximo de tempo. O slug `chase`
estava livre no catálogo, no `repo/` e na sequência 136
(conferido antes de fixar o substituto e de novo antes de
escrever; `treasure-chase` já convertido é outro jogo).

Recriação original em C a partir das regras públicas,
com textos em pt-BR sem acentos e desenho próprio: sem
ROM, código ou arte copiados do original.

## O jogo e as adaptações

- Você está no centro de um campo 20×10 cercado por cerca
  letal e minas espalhadas. Robôs saem dos cantos e
  perseguem você passo a passo. Sobreviver rende 10
  pontos por segundo.
- Tocar na cerca, numa mina ou num robô custa uma vida
  (3 vidas). Robô que pisa em mina ou bate na cerca
  explode e vale 50 pontos — atrair os robôs para as
  minas é a defesa.
- Sobreviver 30 segundos ou limpar todos os robôs sobe o
  nível (+100), com mais minas, mais robôs e robôs mais
  rápidos.
- Opções no título: **A** alterna os robôs iniciais
  (2/3/4), **B** alterna a velocidade dos robôs
  (lento/normal/rápido).
- Adaptações declaradas: robô explodindo em mina/cerca
  com pontos, teleporte (3 por vida, pode cair em mina
  ou robô), 3 vidas, níveis e as opções do título são
  desta conversão; o núcleo — campo 20×10, cerca letal,
  minas, perseguição e pontos por sobrevivência — é o do
  original da SYNC.

## Controles

- Título: **A** robôs, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P**/**A**/**Z** move nas quatro
  direções (diagonal combinando), **M** teleporta.
  **T** pausa (ENTER volta, **T** de novo sai para o
  título), **R** recomeça a partida. **Q** é o baixo do
  joystick 1 e fica inerte no teclado.
- Joystick 1: direções movem, fogo teleporta (sem pausa
  nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chase` | `chase-basic` |
| RG6 fiel monocromática (preto sobre branco) | `chase-mono` | `chase-mono-basic` |
| SG6 em blocos (placar em blocos) | `chase-sg6` | `chase-sg6-basic` |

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

- `chase.bin` — BSS_END `$2733`
- `chase-basic.bin` — BSS_END `$2911`
- `chase-mono.bin` — BSS_END `$2752`
- `chase-mono-basic.bin` — BSS_END `$2930`
- `chase-sg6.bin` — BSS_END `$28D7`
- `chase-sg6-basic.bin` — BSS_END `$2AB5`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, mover
nas quatro direções, robô perseguindo, pontos por tempo,
teleporte, pausa e recomeço e joystick (move com
direita/baixo/cima e teleporta com o fogo), com
conferência do modo de vídeo, do BSS e do registrador 7 do
AY. Resultado: **32/32 verificações em cada versão** (CG6,
RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a RG6
é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
