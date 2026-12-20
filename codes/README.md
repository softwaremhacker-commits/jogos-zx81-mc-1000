# Codes - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Five Little
Ducks nao tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, INDEX
TSLIB/NVG); na Sinclair Library consta so
no ZX Spectrum 48K (Arrow, 1984), cantiga
infantil de contagem. Substituto: **Codes**,
listagem em *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell, Addison-Wesley,
1983, p. 134), na secao de jogos cerebrais.
O slug `codes` estava livre no catalogo, no
repo e na sequencia 150 (conferido antes de
fixar e de novo antes de escrever), e a pasta
foi renomeada de `five-little-ducks/` para
`codes/`.

A mecanica foi recriada do titulo e da secao,
sem ROM, codigo, arte ou textos copiados, com
adaptacoes declaradas: uma palavra pt-BR
propria (24 no banco) aparece codificada por
deslocamento de letras (cifra de Cesar, de 1
a 25). Gire o deslocamento de 0 a 25 vendo a
previa da decodificacao e confirme: acerto
vale 100 pontos mais bonus do tempo restante,
erro custa uma vida e 5 segundos. K e dica
(3 por partida) e revela a primeira letra.
Decifrar a meta de palavras vence; perder as
3 vidas (erro ou tempo esgotado) encerra.
Opcoes no titulo: A modo (facil 45 s por
palavra, normal 30 s, rapido 20 s e previa so
com as pontas), B meta (5/10 palavras),
H ajuda.

## Controles

- Teclado: O/P gira o deslocamento, A/Z salta
  de 5, M decide, K dica, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: esquerda/direita gira, cima/baixo
  salta de 5, fogo decide e comeca; fogo com
  baixo segurado pede dica.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o
  baixo do joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `codes.wav/.cas`, `codes-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no preview):
  `codes-mono.wav/.cas`,
  `codes-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `codes-sg6.wav/.cas`,
  `codes-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms`
ao lado do `mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita (Gerenciador
de Arquivos > Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite `LOAD`,
Play, depois `RUN` (rebobine antes de tentar
de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do Freeway
(ou o do PATH) e confere BSS_END < $4000
(16 KB) em todos:

- codes.bin BSS_END=$23DC
- codes-basic.bin BSS_END=$25BA
- codes-mono.bin BSS_END=$2405
- codes-mono-basic.bin BSS_END=$25E3
- codes-sg6.bin BSS_END=$244E
- codes-sg6-basic.bin BSS_END=$262C

Fonte unica em `src/codes.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so leitura
de variaveis): opcoes, ajuda, Q inerte no
teclado, cifra conferida na memoria (letra
codificada = clara + deslocamento), giro do
deslocamento nas 4 direcoes, erro custando
vida, dica revelando, decifrar duas palavras
girando ate o deslocamento lido da memoria
(pontos e score), pausa, recomecar, relogio,
joystick (giro, saltos, decifrar com fogo e
fogo+baixo pedindo dica). Resultado: 40/40
verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real - isso e
teste de Marcelo no aparelho. A versao SG6
nao tem teste em hardware real e o EMU1000
nao renderiza SG6; ela foi conferida so no
harness proprio.
