# Guess That Animal — ZX81 → CCE MC-1000

Sequência 128 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Guess Who** (o jogo de
tabuleiro de dedução de rostos, de 1979),
mas não há edição ZX81/TS1000 confirmada:
nas buscas (NVG/WOS, INDEX TSLIB/NVG,
Sinclair Library, Timex/Sinclair
Computers, zx81stuff) o Guess Who de
computador consta só na versão DOS de
1999; no ZX Spectrum aparece apenas o
**Guess Who's Coming to Dinner?** (1984),
que é outro jogo. Não presumimos ZX81.

Substituto: **Guess That Animal**,
type-in para **Sinclair ZX81/TS1000** de
16K publicado na **COMPUTE!** de maio de
1983 (Ralph Kennedy; consta da lista do
Timex/Sinclair Computers): você pensa num
animal, o computador faz perguntas de sim
ou não descendo uma árvore de decisão até
o palpite e, quando erra, **aprende** o
animal novo com uma pergunta que o separa
do palpite errado. É o mesmo espírito de
dedução por perguntas do cogitado. O slug
`guess-that-animal` não constava do
catálogo nem do repositório do conjunto
nem das pastas da sequência 128 (conferido
antes de fixar o substituto e de novo
antes de escrever). Recriação original
pelas regras públicas, sem ROM, código,
arte ou perguntas copiados, textos em
pt-BR sem acentos pelo charset da máquina.

## O jogo e as adaptações

Pense num animal e responda **sim** ou
**não** às perguntas. A árvore começa com
**2 bichos** (nada? peixe/pássaro), como
no gênero. Ao chegar a uma folha, o
computador palpita: se acertar, vence a
rodada; se errar, você ensina o bicho
certo — o nome, uma pergunta que separa
os dois e a resposta dela para o seu
bicho — e a árvore cresce na hora, valendo
para as próximas rodadas da sessão. Errar
o palpite rende **10 pontos** a você. O
placar mostra bichos conhecidos, perguntas
da rodada, vitórias, derrotas e quantos
bichos ele já aprendeu com você. A árvore
cabe até 31 bichos (63 nós); cheia, ele
avisa "MEMORIA CHEIA".

No título: **A** árvore inicial (2 ou 11
bichos, com perguntas próprias em pt-BR),
**B** aprender (sim ou não), **2** zera a
árvore (apaga o aprendido), **H** ajuda.
O padrão é o fiel: 2 bichos e aprender sim.
Trocar o **A** também reinicia a árvore.

Adaptações declaradas: a árvore de 11
bichos como opção; aprender ligável e
desligável; pontos e placar de partidas;
a árvore aprendida vive só na sessão (sem
salvar em fita, ao contrário do type-in
original, que salvava os dados junto do
programa); no ensino pelo joystick, o nome
e a pergunta são montados por seletor de
letras; a pergunta digitada vai sem o
ponto de interrogação (a matriz do MC-1000
não tem a tecla).

## Controles

- Teclado: **S** sim, **N** não, **T**
  pausa (ENTER volta, T de novo sai). No
  ensino, as letras e o espaço digitam,
  **]** apaga e **ENTER** confirma.
- Joystick 1: direita ou fogo = sim,
  esquerda ou baixo = não. No ensino,
  esquerda/direita escolhe a letra, fogo
  põe a letra, baixo apaga e cima confirma.
  O baixo do joystick 1 é a linha do **Q**,
  que por isso não é usada no teclado (no
  ensino ela digita a letra Q normalmente,
  pois ali quem manda é a matriz inteira).
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`guess-that-animal`,
  `guess-that-animal-basic`): fundo verde,
  texto amarelo e detalhe vermelho, com a
  patinha desenhada na tela.
- **RG6 fiel monocromática**
  (`guess-that-animal-mono`,
  `guess-that-animal-mono-basic`): desenho
  preto sobre fundo branco, como no ZX81
  (conferido no preview).
- **SG6 em blocos** (`guess-that-animal-sg6`,
  `guess-that-animal-sg6-basic`): tela toda
  em blocos semigráficos, placar em letras
  de bloco e patinha em blocos. No MC-1000
  o SG4/SG6 é global (porta $80), sem
  mistura de texto e blocos célula a célula.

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
BSS_END < $4000 em todos: CG6 $348A /
basic $3668; mono $34B3 / basic $3691;
SG6 $35CD / basic $37AB.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções do título (árvore 2/11,
aprender sim/não), ajuda, Q inerte no
teclado, pausa, descida sim/não até o
palpite, acerto do computador, ensino
digitado completo (nome com correção pelo
apagar, pergunta e resposta) com os nós da
árvore conferidos em Python, reutilização
da árvore aprendida achando o bicho novo,
zerar a árvore, árvore de 11 achando a
baleia, aprender desligado encerrando no
erro e o joystick 1 respondendo pelas
direções (Q = baixo) e ensinando pelo
seletor de letras: **42/42 verificações em
cada versão** (CG6, RG6 e SG6), via
`tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.
