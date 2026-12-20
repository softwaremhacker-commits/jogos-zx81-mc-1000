# Family Quiz — ZX81 → CCE MC-1000

Sequência 123 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmação da edição ZX81

O título pedido era **Trivial Pursuit**,
mas não se confirmou edição ZX81: a
edição conhecida da **Domark (1986)** é
para **ZX Spectrum 48K** (Sinclair
Library / SpectrumComputing, ZXDB
#5423), e as outras plataformas listadas
(Amiga, Amstrad CPC, BBC Micro,
Commodore 64, MSX, Master System,
Thomson) não incluem o ZX81; as buscas
nas listas ZX81 (zx81stuff/NVG,
Timex/Sinclair Computers) não acharam
Trivial Pursuit. O slug `trivial-pursuit`
não constava do catálogo nem do
repositório do conjunto.

Substituto clássico com edição ZX81
confirmada: **Family Quiz 6**, da
**Sinclair Research**, para **ZX81**,
**1981** (Centre for Computing History;
coletânea de 4 jogos de quiz). O slug
`family-quiz` não constava do catálogo
nem do repositório e não colide com os
conversores paralelos da sequência
(risk, diplomacy, jeopardy); a pasta foi
renomeada de `trivial-pursuit/` para
`family-quiz/`. Recriação original, com
perguntas novas em pt-BR sem acentos,
sem ROM, código, perguntas ou arte
copiados.

## O jogo e as adaptações

Quiz de tabuleiro em família: role o
dado, ande pelo anel de 36 casas e
responda à pergunta da categoria da
casa — **Geografia, História, Ciência,
Esporte, Arte e Brasil**, 8 perguntas
novas por categoria (48 no total),
múltipla escolha A-D.

- Acerto vale 100 pontos e joga de novo;
  erro passa a vez.
- De 6 em 6 casas há uma **casa-medalha**
  de uma categoria: acertar nela rende a
  medalha da categoria e +200 pontos.
- Vence quem juntar a meta de medalhas
  (3, 4 ou 6, padrão 6).

No título: **A** jogadores (1 a 4, no
mesmo teclado), **B** rivais CPU
(sim/não; com CPU, os jogadores 2 em
diante são da máquina, que acerta cerca
de 55% das perguntas), **2** medalhas
para vencer, **H** ajuda.

Adaptações declaradas: o original é uma
coletânea de 4 quizzes; aqui virou um
quiz de tabuleiro único com dado, anel
de casas, categorias e medalhas, sem
pergunta final, e as perguntas são
novas, em português e sem acentos pelo
charset da máquina.

## Controles

- Teclado: **M** (ou espaço/ENTER) rola
  o dado, **A-D** responde, **T** pausa
  (ENTER volta, T de novo sai).
- Joystick 1: fogo rola o dado; as
  direções escolhem a alternativa
  (cima A, direita B, baixo C,
  esquerda D) e o fogo confirma. O baixo
  do joystick 1 é a linha do **Q**, que
  por isso não é usada no teclado.
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`family-quiz`,
  `family-quiz-basic`): mesa azul, casas
  nas cores das categorias, peões
  coloridos.
- **RG6 fiel monocromática**
  (`family-quiz-mono`,
  `family-quiz-mono-basic`): desenho
  preto sobre fundo branco, como no ZX81
  (conferido no preview).
- **SG6 em blocos** (`family-quiz-sg6`,
  `family-quiz-sg6-basic`): tela toda em
  blocos semigráficos, placar em letras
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
BSS_END < $4000 em todos: CG6 $3552 /
basic $3730; mono $35D5 / basic $37B3;
SG6 $36DE / basic $38BC.

Smoke test Z80 sem pokes (só leitura de
variáveis; a resposta certa é lida das
variáveis para acertar de propósito),
mesmo roteiro nas três versões — opções
do título, ajuda, Q inerte no teclado,
pausa, jogadas validadas uma a uma
(dado de 1 a 6, avanço no anel, categoria
da casa e da casa-medalha, pontos e
medalha ao acertar, acerto jogando de
novo, erro passando a vez) até a vitória
com meta de 3 medalhas, a CPU jogando a
vez dela e o joystick 1 escolhendo a
alternativa pelas direções (Q = baixo =
C) e confirmando no fogo: **32/32
verificações em cada versão** (CG6, RG6
e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.
