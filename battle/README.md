# Battle - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Baby Shark nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil. Substituto: **Battle**, de
Chris Callender, listagem em *70 Games for
the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 96), na
secao de jogos de tabuleiro e simulacao. O
slug `battle` estava livre no catalogo, no
repo e na sequencia 150 (conferido antes de
fixar e de novo antes de escrever), e a
pasta foi renomeada de `baby-shark/` para
`battle/`.

Regras da descricao publica do livro:
tabuleiro 9x8, mover na diagonal, capturar
pousando na peca adversaria, sem saltos
multiplos, o computador joga primeiro e
vence quem capturar seis pecas do
adversario; voce joga de baixo (O) e o
computador de cima (X). Sem ROM, codigo,
arte ou textos copiados. Adaptacoes
declaradas: 9 pecas por lado nas casas
escuras das duas fileiras de cada ponta,
cursor com marca/move em vez de digitar
coordenadas, niveis de CPU e meta de 4 ou 6
capturas no titulo, ficar sem jogada perde
e limite de 200 lances decide pelas
capturas. Opcoes no titulo: A nivel
(facil sorteia o lance, normal captura e
avanca evitando cair ao alcance, forte evita
o dobro), B meta (6/4 capturas), H ajuda.

## Controles

- Teclado: O/P esquerda/direita, A/Z
  cima/baixo, M marca a sua peca e move na
  diagonal, T pausa, R recomeca, ENTER
  comeca/volta.
- Joystick 1: direcoes movem o cursor, fogo
  marca/move e comeca.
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
  `battle.wav/.cas`,
  `battle-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no preview):
  `battle-mono.wav/.cas`,
  `battle-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `battle-sg6.wav/.cas`,
  `battle-sg6-basic.wav/.cas` (previews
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

- battle.bin BSS_END=$30CA
- battle-basic.bin BSS_END=$32A8
- battle-mono.bin BSS_END=$316E
- battle-mono-basic.bin BSS_END=$334C
- battle-sg6.bin BSS_END=$2FC2
- battle-sg6-basic.bin BSS_END=$31A0

Fonte unica em `src/battle.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so leitura
de variaveis): opcoes, ajuda, Q inerte no
teclado, computador jogando primeiro, 9
pecas por lado nas casas escuras, cursor nas
4 direcoes, marca invalida em casa vazia,
marcar e desmarcar, dois lances validos
lendo o tabuleiro da memoria com a resposta
da CPU e as contas de capturas, pausa,
recomecar com a CPU abrindo de novo, relogio
e joystick (direcoes e lance com fogo).
Resultado: 41/41 verificacoes em cada uma
das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real - isso e
teste de Marcelo no aparelho. A versao SG6
nao tem teste em hardware real e o EMU1000
nao renderiza SG6; ela foi conferida so no
harness proprio.
