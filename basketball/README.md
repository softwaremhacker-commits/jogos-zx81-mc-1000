# Basketball — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Dodgeball → Basketball

O cogitado era **Dodgeball** (queimada), mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) não
apareceu um Dodgeball de ZX81. Na lista da Sinclair Library
os vizinhos são *Dodge It* (ZX81 16K, já convertido como
`dodge-it`) e *Dodgems* (ZX81 16K, já convertido), sem
Dodgeball entre eles. Por isso houve troca, com a pasta
renomeada de `dodgeball/` para `basketball/` dentro da
sequência 135.

Substituto: **Basketball**, com edição ZX81/TS1000
confirmada — *Basketball* da R. H. Enterprises, 1K, para
ZX81 e TS 1000, no catálogo da Timex/Sinclair Computers;
type-ins *Basketball* na Sinclair Programs (jan/1985) e na
Sinclair User (out/1984); e *Strategy Basketball* (1984),
simulação de técnico em texto, em dois tempos com
prorrogação no empate. O slug `basketball` estava livre no
catálogo, no `repo/` e na sequência 135 (conferido antes de
fixar o substituto e de novo antes de escrever).

Recriação original em C a partir das regras públicas do
basquete, com textos em pt-BR sem acentos e desenho
próprio: sem ROM, código ou arte copiados do original.

## O jogo e as adaptações

- Arremesso arcade contra o relógio: você se posiciona na
  quadra, mira o ângulo (40 a 80 graus, com pontinhos de
  mira), segura o botão para carregar a força na barra e
  solta para arremessar. A bola voa com gravidade, bate na
  tabela, no aro e no piso.
- Cesta vale 2 pontos; de longe (perto da borda esquerda)
  vale 3. A cada posse a posição inicial muda.
- Um defensor patrulha perto da cesta saltando de braços
  para cima e pode bloquear arremessos baixos. A cada 5
  cestas o nível sobe e o defensor fica mais rápido.
- Meta de cestas conforme o tempo escolhido: 8 em 60s, 11
  em 90s, 14 em 120s. Bater a meta vence a partida.
- Opções no título: **A** alterna o tempo (60/90/120),
  **B** alterna o defensor (lento/normal/rápido). Recorde
  e vitórias ficam na tela de título.
- Adaptações declaradas: o original de técnico era em
  texto, por escolhas de jogada; esta conversão é o
  arremesso arcade de mira e força, com defensor, meta e
  cesta de 3 desta conversão. O núcleo — basquete, placar
  e relógio — é o do esporte e das edições do ZX81.

## Controles

- Título: **A** tempo, **B** defensor, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P** move, **A**/**Z** mira para
  cima/baixo, segure **M** para a força e solte para
  arremessar. **T** pausa (ENTER volta, **T** de novo sai
  para o título), **R** recomeça a partida. **Q** é o
  baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita move, cima/baixo mira,
  fogo segura para a força e solta para arremessar (sem
  pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `basketball` | `basketball-basic` |
| RG6 fiel monocromática (preto sobre branco) | `basketball-mono` | `basketball-mono-basic` |
| SG6 em blocos (placar em blocos) | `basketball-sg6` | `basketball-sg6-basic` |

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

- `basketball.bin` — BSS_END `$2B35`
- `basketball-basic.bin` — BSS_END `$2D13`
- `basketball-mono.bin` — BSS_END `$2B76`
- `basketball-mono-basic.bin` — BSS_END `$2D54`
- `basketball-sg6.bin` — BSS_END `$2CC6`
- `basketball-sg6-basic.bin` — BSS_END `$2EA4`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas; a velocidade do arremesso é calculada em passos
para não estourar o int de 16 bits).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, mover
e mirar, pausa e recomeço, cesta de 3 da posição de longe
com força medida na leitura, arremesso fraco que não entra
e a posse voltando, defensor patrulhando e joystick
(move, mira com baixo/cima e arremessa com o fogo), com
conferência do modo de vídeo, do BSS e do registrador 7 do
AY. Resultado: **38/38 verificações em cada versão** (CG6,
RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a RG6
é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
