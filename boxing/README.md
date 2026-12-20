# Boxing - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Old Mother Hubbard nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`old-mother-hubbard/` para
`boxing/`, slug conferido livre no
catalogo, no repo e na sequencia
156 antes de fixar o substituto e
de novo antes de escrever.

Substituto: Boxing, type-in de
G. Toplass publicado em Sinclair
Programs, dezembro de 1983, p. 8,
para o ZX81 de 16K. A descricao
publica da revista: o pugilista do
computador fica de um lado da tela,
controlado ao acaso mas depressa;
o jogador tenta nocautea-lo
movendo-se para tras e para a
frente e desferindo socos, subindo
de categoria a cada vitoria ate o
campeonato.

Mecanica recriada dessa descricao,
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: energia dos
dois pugilistas no HUD, guarda que
corta o dano recebido, folego que
enfraquece o soco quando baixo,
combo de acertos seguidos com
bonus, niveis A (FACIL, NORMAL,
DIFICIL - velocidade, agressividade
e guarda da CPU), modos B TITULO
(3 adversarios seguidos por
nocaute, cada um mais forte, com
recuperacao parcial entre lutas) e
ROUNDS (3 rounds de 30 segundos,
decisao por pontos, nocaute encerra
antes), H ajuda, T pausa e R
recomeca. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move para tras e
  para a frente, M soca, Z guarda.
  Q e inerte no teclado (e o baixo
  do joystick 1). No titulo, A muda
  o nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita move,
  fogo soca, baixo guarda.

Chegue perto para o soco alcancar;
soco no vazio quebra o combo e
gasta folego. Guardar impede mover
e socar, mas reduz o dano a 1.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `boxing` e
  `boxing-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `boxing-mono` e
  `boxing-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `boxing-sg6` e `boxing-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds
com o z88dk `+mc1000` local do
projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB)
em todos:

- boxing.bin BSS_END=$2AFD
- boxing-basic.bin BSS_END=$2CDB
- boxing-mono.bin BSS_END=$2B24
- boxing-mono-basic.bin BSS_END=$2D02
- boxing-sg6.bin BSS_END=$2C15
- boxing-sg6-basic.bin BSS_END=$2DF3

Fonte unica em `src/boxing.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, avancar e recuar,
guarda com Z, soco acertando a CPU
e pontuando, pausa, recomecar,
nocaute do primeiro adversario e
segundo mais forte, modo ROUNDS com
o relogio encerrando o round
guardando, e joystick (move nas
duas direcoes, baixo guarda, fogo
soca). Resultado: 56/56 na CG6,
57/57 na RG6 mono (checagem extra
de preto sobre branco) e 56/56 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
