# Spectral Hangman - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado I'm a Little
Teapot nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil de 1939. Substituto: **Spectral
Hangman**, listagem em *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 142),
na secao de palavras e letras. O slug
`spectral-hangman` estava livre no
catalogo, no repo e na sequencia 151
(conferido antes de fixar e de novo antes
de escrever), e a pasta foi renomeada de
`im-a-little-teapot/` para
`spectral-hangman/`. Distinto do Hangman
ja convertido: aqui nao ha forca; a cada
erro o fantasma se materializa um pedaco,
e o fantasma inteiro encerra o jogo.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou palavras copiados:
adivinhar a palavra letra a letra, com o
tema mostrado (bicho, casa, natureza ou
comida). Adaptacoes declaradas: palavras
pt-BR proprias sem acentos (32, 8 por
tema), grade A-Z com cursor para escolher
a letra, dica que revela uma letra por
30 pontos, rodadas seguidas com placar
acumulado ate o fantasma se completar.
Acerto vale 10 pontos por ocorrencia,
erro tira 5, palavra completa paga bonus
de 50 mais 20 por erro que sobrou.
Opcoes no titulo: A nivel (facil 8 erros,
normal 6, esperto 5), B tema (todos,
bicho, casa, natureza, comida), H ajuda.

## Controles

- Teclado: O/P esquerda/direita, A/Z
  cima/baixo, M escolhe a letra do cursor,
  K dica, T pausa, R recomeca, ENTER
  comeca/volta.
- Joystick 1: direcoes movem o cursor,
  fogo escolhe a letra e comeca; fogo com
  baixo segurado pede dica.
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
  `spectral-hangman.wav/.cas`,
  `spectral-hangman-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `spectral-hangman-mono.wav/.cas`,
  `spectral-hangman-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `spectral-hangman-sg6.wav/.cas`,
  `spectral-hangman-sg6-basic.wav/.cas`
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

- spectral-hangman.bin BSS_END=$279C
- spectral-hangman-basic.bin BSS_END=$297A
- spectral-hangman-mono.bin BSS_END=$280D
- spectral-hangman-mono-basic.bin BSS_END=$29EB
- spectral-hangman-sg6.bin BSS_END=$27D1
- spectral-hangman-sg6-basic.bin BSS_END=$29AF

Fonte unica em `src/spectral-hangman.c`
(C original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis, inclusive a palavra
para chutar certo e errado de proposito):
opcoes de nivel e tema, ajuda, Q inerte
no teclado, cursor ate a letra, acerto
pontuando, letra repetida sem contar,
erro materializando o fantasma, dica K,
palavra completa e proxima rodada,
relogio, pausa, recomecar, fantasma
inteiro encerrando, jogar de novo,
joystick (comecar com fogo, acertar letra
e fogo+baixo pedindo dica) e direcao do
AY sem violacao. Resultado: 33/33
verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho.
A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela
foi conferida so no harness proprio.
