# Number Master — ZX81 → CCE MC-1000

Sequência 127 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Clue** (Cluedo), mas não
há edição ZX81/TS1000 confirmada: nas
buscas (NVG/WOS, INDEX TSLIB/NVG,
Sinclair Library, Timex/Sinclair
Computers, zx81stuff) o **ZX Cluedo**
(1984) consta só para o **ZX Spectrum
48K** e o **Executive Clue** só para o
**TS2068**. Além disso, o clone **Kludo**
(edição ZX81 da Meow Micros, 1983) já
foi convertido neste conjunto. Não
presumimos ZX81.

Substituto: **Number Master**, programa
para **ZX81/TS1000** publicado na
**Synchro-Sette** de junho de 1983
(lista do Timex/Sinclair Computers),
descrito como jogo de quebrar código no
estilo Mastermind usando dígitos de
**1 a 6**: código secreto de **4
dígitos** e até **9 tentativas**, com
retorno de dígitos certos no lugar e
certos fora do lugar. O slug
`number-master` não constava do catálogo
nem do repositório do conjunto nem das
pastas da sequência 127. Recriação
original pelas regras públicas, sem ROM,
código ou arte copiados, textos em pt-BR
sem acentos pelo charset da máquina.

## O jogo e as adaptações

Monte um palpite de 4 dígitos e confirme.
A resposta é **C** (dígitos certos no
lugar certo) e **P** (dígitos certos fora
do lugar), contados em duas passadas para
tratar repetidos corretamente. Quebrar o
código em até 9 tentativas vence e rende
pontos conforme as tentativas restantes;
errar todas revela o código. O placar
mostra tentativas, pontos, vitórias,
derrotas, sequência e o histórico das
últimas tentativas com C/P de cada uma.

No título: **A** tentativas (9, 12 ou 6),
**B** faixa dos dígitos (1 a 6, 1 a 9 ou
1 a 4), **2** repetidos no código (sim ou
não), **H** ajuda. O padrão é o fiel ao
original: 9 tentativas, dígitos de 1 a 6
e repetidos permitidos.

Adaptações declaradas: as opções acima
além do padrão fiel; pontos por vitória e
placar de partidas; histórico na tela.

## Controles

- Teclado: **O/P** move o cursor, **A/Z**
  muda o dígito, **M** (ou espaço/ENTER)
  confirma o palpite, **T** pausa (ENTER
  volta, T de novo sai).
- Joystick 1: esquerda/direita move o
  cursor, cima/baixo muda o dígito e o
  fogo confirma. O baixo do joystick 1 é
  a linha do **Q**, que por isso não é
  usada no teclado.
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`number-master`,
  `number-master-basic`): fundo verde,
  texto amarelo e detalhe vermelho.
- **RG6 fiel monocromática**
  (`number-master-mono`,
  `number-master-mono-basic`): desenho
  preto sobre fundo branco, como no ZX81
  (conferido no preview).
- **SG6 em blocos** (`number-master-sg6`,
  `number-master-sg6-basic`): tela toda
  em blocos semigráficos, placar em letras
  de bloco. No MC-1000 o SG4/SG6 é global
  (porta $80), sem mistura de texto e
  blocos célula a célula.

Para carregar: copie o WAV para a pasta
das ROMs, inicie a máquina até o prompt
do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play. Se não carregar, use a
fita `-basic` com `LOAD`, Play e depois
`RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título
`preview-title*.png`, conferidos
visualmente.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`) e confere
BSS_END < $4000 em todos: CG6 $2813 /
basic $29F1; mono $2836 / basic $2A14;
SG6 $293F / basic $2B1D.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções do título, ajuda, Q
inerte no teclado, cursor e dígito com
voltas nas pontas, pausa, partida com
dois palpites errados (um com repetidos)
e o exato vencendo, com C/P e histórico
conferidos em Python em cada palpite,
pontos da vitória, partida perdida
errando as 9 tentativas, opção sem
repetidos com segredo distinto e o
joystick 1 movendo cursor/dígito pelas
direções (Q = baixo) e confirmando no
fogo: **43/43 verificações em cada
versão** (CG6, RG6 e SG6), via
`tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.
