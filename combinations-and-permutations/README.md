# Combinations and Permutations - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Five Little
Monkeys nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil. Substituto: **Combinations and
Permutations**, listagem em *70 Games for
the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 174),
na secao de programas educativos. O slug
`combinations-and-permutations` estava
livre no catalogo, no repo e na sequencia
152 (conferido antes de fixar e de novo
antes de escrever; a primeira escolha,
Graph Plotter, foi tomada por outro
conversor da mesma sequencia), e a pasta
foi renomeada de `five-little-monkeys/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou perguntas copiados:
quiz de contagem em pt-BR. Cada pergunta
mostra N itens (bolas) e R vagas e um
cenario: equipe, grupo, sabores ou cartas
(sem ordem, combinacao C(N,R)) ou podio,
senha ordenada, fila ou medalhas (com
ordem, permutacao P(N,R)). Voce escolhe
entre 3 respostas contra o relogio; um
dos distratores e o resultado da outra
formula. Sao 10 perguntas e 3 vidas;
acerto vale 100 mais bonus de tempo e de
sequencia; vencer e acertar pelo menos 6.
Adaptacoes declaradas: opcoes no titulo
A nivel (facil, normal, dificil - muda a
faixa de N e R e o tempo), B modo (misto,
so combinacao, so permutacao), H ajuda
com a ideia das duas formulas.

## Controles

- Teclado: O/P move a escolha, 1/2/3
  responde direto (da esquerda para a
  direita), ENTER confirma a escolha,
  T pausa, R recomeca.
- Joystick 1: esquerda/direita move a
  escolha, fogo confirma e comeca.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio do
  jogo. Q e o baixo do joystick 1 e fica
  inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `combinations-and-permutations.wav/.cas`,
  `combinations-and-permutations-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `combinations-and-permutations-mono.wav/.cas`,
  `combinations-and-permutations-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `combinations-and-permutations-sg6.wav/.cas`,
  `combinations-and-permutations-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue ate
o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos > Cassete),
digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`:
monte, digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- combinations-and-permutations.bin BSS_END=$2552
- combinations-and-permutations-basic.bin BSS_END=$2730
- combinations-and-permutations-mono.bin BSS_END=$2582
- combinations-and-permutations-mono-basic.bin BSS_END=$2760
- combinations-and-permutations-sg6.bin BSS_END=$2683
- combinations-and-permutations-sg6-basic.bin BSS_END=$2861

Fonte unica em
`src/combinations-and-permutations.c`
(C original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel e
modo, ajuda, pergunta valida com resposta
conferida pela formula C/P em Python,
3 opcoes distintas com a correta na
posicao certa, Q inerte no teclado, O/P
movendo a escolha, erro custando vida,
acerto pontuando com sequencia e score
espelhado, pausa, recomecar, modos so
combinacao e so permutacao conferidos, e
joystick (cursor ate a resposta certa e
fogo acertando). Resultado: 55/55 na
CG6, 56/56 na RG6 mono (checagem extra
de preto sobre branco) e 55/55 na SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela
foi conferida so no harness proprio.
