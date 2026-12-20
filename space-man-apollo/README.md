# Space Man Apollo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Kick the Can → Space Man Apollo

O cogitado era **Kick the Can**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
apareceu a brincadeira de rua de esconde-esconde com uma
lata e jogos modernos homônimos, sem Kick the Can nos
catálogos do ZX81, e ele não estava convertido sob outro
nome no catálogo nem no `repo/`. Por isso houve troca, com
a pasta renomeada de `kick-the-can/` para
`space-man-apollo/` dentro da sequência 136.

Substituto: **Space Man Apollo**, com edição ZX81
confirmada — ICT Software, 1984, na lista de jogos do
ZX81, com fita listada no zx81stuff. O slug
`space-man-apollo` estava livre no catálogo, no `repo/` e
na sequência 136 (conferido antes de fixar o substituto e
de novo antes de escrever; vizinhos `ball-and-bucket`,
`chase` e `ski-run`).

A mecânica do original não consta das descrições públicas
localizadas; foi recriada do título, em C original, com
textos em pt-BR sem acentos e desenho próprio: sem ROM,
código ou arte copiados.

## O jogo e as adaptações

- Você é o astronauta Apollo na superfície da Lua: colha
  as 5 pedras lunares espalhadas pelo solo e volte ao
  módulo lunar, à direita, para completar o nível.
- Duas crateras cortam o solo: pule com a gravidade fraca
  da Lua; cair numa cratera custa uma vida. Meteoros caem
  do céu e também custam uma vida ao acertar (não nascem
  em cima do astronauta). São 3 vidas.
- O oxigênio corre contra você: pedra vale 50 pontos,
  completar o nível vale 200 mais o dobro do oxigênio
  restante, e o nível seguinte devolve 30 de oxigênio (até
  o teto escolhido) com meteoro mais rápido a partir do
  nível 3 e de novo no 5.
- Opções no título: **A** alterna o oxigênio (60/90/120),
  **B** alterna o meteoro (lento/normal/rápido). Recorde
  e níveis completos ficam na tela de título.
- Adaptações declaradas: coleta de pedras, crateras,
  meteoros, oxigênio, vidas e níveis são desta conversão,
  a partir do título; do original só se confirma a edição
  ZX81.

## Controles

- Título: **A** oxigênio, **B** meteoro, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P** move, **M** (ou **A**) pula.
  **T** pausa (ENTER volta, **T** de novo sai para o
  título), **R** recomeça a partida. **Q** é o baixo do
  joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita move, cima ou fogo pula,
  baixo desce rápido (sem pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-man-apollo` | `space-man-apollo-basic` |
| RG6 fiel monocromática (preto sobre branco) | `space-man-apollo-mono` | `space-man-apollo-mono-basic` |
| SG6 em blocos (placar em blocos) | `space-man-apollo-sg6` | `space-man-apollo-sg6-basic` |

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

- `space-man-apollo.bin` — BSS_END `$29FF`
- `space-man-apollo-basic.bin` — BSS_END `$2BDD`
- `space-man-apollo-mono.bin` — BSS_END `$2A40`
- `space-man-apollo-mono-basic.bin` — BSS_END `$2C1E`
- `space-man-apollo-sg6.bin` — BSS_END `$2AEC`
- `space-man-apollo-sg6-basic.bin` — BSS_END `$2CCA`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, mover
e pular, pausa e recomeço, colher as 5 pedras pulando as
crateras e completar o nível voltando ao módulo, e
joystick (move, pula com o fogo e desce com o baixo), com
conferência do modo de vídeo, do BSS e do registrador 7 do
AY. Resultado: **34/34 verificações em cada versão** (CG6,
RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a RG6
é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
