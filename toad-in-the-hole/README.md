# Toad in the Hole - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Mary Had a Little Lamb -> Toad in the Hole

O cogitado Mary Had a Little Lamb nao tem edicao
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff); e
cantiga infantil (poema de Sarah Josepha Hale,
1830), sem jogo ZX81 localizado.

Substituto: **Toad in the Hole**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 38), no
sumario publico do livro. O slug `toad-in-the-hole`
estava livre no catalogo, no repo e na sequencia
142 (conferido antes de fixar o substituto e de
novo antes de escrever). A pasta reservada
`mary-had-a-little-lamb/` foi renomeada para
`toad-in-the-hole/`.

Mecanica recriada do titulo/genero, sem ROM, codigo,
arte ou textos copiados; adaptacoes declaradas: o
sapo come moscas que vagam pelo jardim (10 pontos
cada, nasce outra), cumprir a cota do nivel vale
100 e sobe o nivel (cobra mais rapida), 5 niveis
vencem o jogo. A cobra persegue pelo caminho mais
curto e tira uma vida ao pegar; os buracos sao
abrigo (a cobra nao pega o sapo dentro deles).
Sao 3 ou 5 vidas. M/fogo da um pulo rapido curto
com recarga. Opcoes no titulo: A velocidade da
cobra (lento/normal/rapido), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P/A/Z move, M pula rapido, T pausa,
  R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo pula e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `toad-in-the-hole.wav/.cas`,
  `toad-in-the-hole-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco:
  `toad-in-the-hole-mono.wav/.cas`,
  `toad-in-the-hole-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `toad-in-the-hole-sg6.wav/.cas`,
  `toad-in-the-hole-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms` ao
lado do `mc1000.zip`, ligue ate o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`: monte,
digite `LOAD`, Play, depois `RUN` (rebobine antes
de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB) em todos:

- toad-in-the-hole.bin BSS_END=$2A0E
- toad-in-the-hole-basic.bin BSS_END=$2BEC
- toad-in-the-hole-mono.bin BSS_END=$2A32
- toad-in-the-hole-mono-basic.bin BSS_END=$2C10
- toad-in-the-hole-sg6.bin BSS_END=$2BAC
- toad-in-the-hole-sg6-basic.bin BSS_END=$2D8A

Fonte unica em `src/toad-in-the-hole.c` (C original,
modo de jogo, IRQ propria, teclado direto da matriz
AY com reg7 reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, sapo move nas
4 direcoes, cobra anda, pulo rapido, pausa,
recomecar, relogio e joystick completo.
Resultado: 33/33 verificacoes em cada uma das tres
versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
