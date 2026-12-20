# Bouncing-Bombs - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Itsy Bitsy Spider -> Bouncing-Bombs

O cogitado Itsy Bitsy Spider nao tem edicao
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff): so
consta a cantiga infantil e apps modernos. O
Spider-Dan ja convertido no conjunto e outro jogo
(Synchro-Sette, 1982).

Substituto: **Bouncing-Bombs**, programa do lado 16K
da fita da Synchro-Sette v1 n1 (abril/1982),
revista/fita de programas para o ZX-81, com descricao
publica no archive.org. O slug `bouncing-bombs` estava
livre no catalogo, no repo e na sequencia 142
(conferido antes de fixar o substituto e de novo
antes de escrever). A pasta reservada
`itsy-bitsy-spider/` foi renomeada para
`bouncing-bombs/`.

Mecanica recriada da descricao publica, sem ROM,
codigo, arte ou textos copiados: cidade aleatoria de
blocos; o bombardeiro voa sobre a cidade da esquerda
para a direita e depois ao contrario; Z solta a
bomba, que cai a 45 graus no sentido do voo, uma por
vez; bloco atingido some e vale 1 ponto; bomba que
nao remove bloco conta erro; 3 erros encerram;
remover 70% ou mais da cidade passa da faixa inicial,
com mensagens por faixa no fim.

Adaptacoes declaradas: a bomba rebota ao remover um
bloco (o sentido horizontal inverte) e nas paredes,
podendo encadear varios blocos numa queda; cidade
limpa sobe o nivel (predios mais altos, bonus de 10,
erros zerados) em vez de seguir ate gastar os erros;
altitude do aviao ajustavel e velocidade regulavel;
opcoes no titulo: A velocidade inicial do aviao
(lento/normal/rapido), B erros permitidos (3/5, como
a descricao sugeria ao iniciante), H ajuda.

## Controles

- Teclado: Z ou M solta a bomba, A/S altitude,
  O/P freia/acelera, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: cima/baixo altitude, esquerda/direita
  freia/acelera, fogo solta a bomba e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `bouncing-bombs.wav/.cas`,
  `bouncing-bombs-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco:
  `bouncing-bombs-mono.wav/.cas`,
  `bouncing-bombs-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `bouncing-bombs-sg6.wav/.cas`,
  `bouncing-bombs-sg6-basic.wav/.cas` (previews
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

- bouncing-bombs.bin BSS_END=$24DF
- bouncing-bombs-basic.bin BSS_END=$26BD
- bouncing-bombs-mono.bin BSS_END=$2509
- bouncing-bombs-mono-basic.bin BSS_END=$26E7
- bouncing-bombs-sg6.bin BSS_END=$26C8
- bouncing-bombs-sg6-basic.bin BSS_END=$28A6

Fonte unica em `src/bouncing-bombs.c` (C original,
modo de jogo, IRQ propria, teclado direto da matriz
AY com reg7 reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, aviao anda, sobe,
desce, acelera e freia, Z solta a bomba e ela remove
bloco ou conta erro, pontos coerentes, pausa,
recomecar, relogio e joystick completo.
Resultado: 33/33 verificacoes em cada uma das tres
versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
