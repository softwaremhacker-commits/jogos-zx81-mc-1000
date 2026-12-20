# Bat-and-Ball — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Musical Bumps → Bat-and-Ball

O cogitado era **Musical Bumps**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparece a brincadeira tradicional de festa de sentar no
chão quando a música para (e jogos modernos homônimos).
Por isso houve troca, com a pasta renomeada de
`musical-bumps/` para `bat-and-ball/` dentro da
sequência 139.

Substituto: **Bat-and-Ball**, programa para ZX81/TS1000
listado em Timex/Sinclair Computers, descrito como um
jogo simples de raquete e bola: a bola quica na
horizontal, o jogador move a raquete por teclas e os
blocos são desenhados em vídeo inverso. O slug
`bat-and-ball` estava livre no catálogo, no `repo/` e na
sequência 139 (conferido antes de fixar o substituto e de
novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada a partir da descrição pública,
com adaptações declaradas:

- Quadra fechada com paredes laterais e teto; a raquete
  fica embaixo e a bola quica pela quadra. O original não
  tinha colisão entre raquete e bola nem placar: aqui a
  rebatida existe e vale pontos.
- Rebatida vale 10 pontos; rebatida no centro da raquete
  vale 25. A direção da bola depende de onde ela bate na
  raquete. Deixar a bola cair custa uma vida.
- Opções no título: **A** alterna as vidas (3/5/7), **B**
  alterna a velocidade (lenta/normal/rápida).
- O nível sobe a cada 8 rebatidas: a bola acelera e a
  raquete estreita.

## Controles

- Título: **A** vidas, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P** move a raquete, **M** lança a bola
  no saque. **T** pausa (ENTER volta, **T** de novo sai
  para o título), **R** recomeça a partida. **Q** é o baixo
  do joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita move a raquete, fogo lança
  a bola (sem pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bat-and-ball` | `bat-and-ball-basic` |
| RG6 fiel monocromática (preto sobre branco) | `bat-and-ball-mono` | `bat-and-ball-mono-basic` |
| SG6 em blocos (placar em blocos) | `bat-and-ball-sg6` | `bat-and-ball-sg6-basic` |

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

- `bat-and-ball.bin` — BSS_END `$1FFA`
- `bat-and-ball-basic.bin` — BSS_END `$21D8`
- `bat-and-ball-mono.bin` — BSS_END `$20F6`
- `bat-and-ball-mono-basic.bin` — BSS_END `$22D4`
- `bat-and-ball-sg6.bin` — BSS_END `$219E`
- `bat-and-ball-sg6-basic.bin` — BSS_END `$237C`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas). A RG6 desenha em 1bpp de verdade (preto sobre
branco), com retângulo em assembly.

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
raquete para os dois lados, lançamento e rebatidas
seguindo a bola com pontos coerentes, relógio, pausa e
recomeço e joystick (move com esquerda/direita e lança e
rebate com o fogo), com conferência do modo de vídeo, do
BSS e do registrador 7 do AY. Resultado: **29/29
verificações em cada versão** (CG6, RG6 e SG6), e os 6
previews PNG (`preview*.png`, `preview-title*.png`) foram
conferidos visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
