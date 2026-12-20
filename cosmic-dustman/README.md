# Cosmic Dustman - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Thumbelina nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto infantil de Andersen. A
pasta reservada foi renomeada de
`thumbelina/` para
`cosmic-dustman/`, slug conferido
livre no catalogo, no repo e na
sequencia 168 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Cosmic Dustman, de
Andrew Pitcher, type-in para ZX81
em Sinclair Programs, agosto de
1984, p. 64, conforme o indice The
Type Fantastic dos type-ins ZX80/81
da revista. Nao foi localizada
descricao publica alem de titulo,
autor e pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: a nave lixeira anda nas
duas fileiras de baixo e apara a
sucata que cai do alto; a boca
alcanca a coluna vizinha; sucata
vale 100, dourada 250, mina aparada
custa uma vida (3 vidas); sucata que
chega ao solo custa 25 e conta erro,
e 3 erros custam uma vida; mina no
solo vale 25; M liga o aspirador e
puxa a sucata (nunca a mina) de ate
3 fileiras acima na coluna; vence
quem completar a cota antes do
tempo, com bonus do tempo restante e
das vidas; a queda acelera a cada
coleta; niveis A (FACIL 100 s, NORMAL
80 s, DIFICIL 55 s, com queda mais
rapida); B cota 10 ou 15; ESPACO
pausa (na pausa, R recomeca e T volta
ao titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a nave, M
  liga o aspirador. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  a cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem a nave,
  fogo liga o aspirador.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `cosmic-dustman` e
  `cosmic-dustman-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `cosmic-dustman-mono` e
  `cosmic-dustman-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `cosmic-dustman-sg6` e
  `cosmic-dustman-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play
no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- cosmic-dustman.bin BSS_END=$2BF4
- cosmic-dustman-basic.bin
  BSS_END=$2DD2
- cosmic-dustman-mono.bin
  BSS_END=$2C17
- cosmic-dustman-mono-basic.bin
  BSS_END=$2DF5
- cosmic-dustman-sg6.bin
  BSS_END=$2C74
- cosmic-dustman-sg6-basic.bin
  BSS_END=$2E52

Fonte unica em `src/cosmic-dustman.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que apara a sucata fugindo das
minas, pedra bloqueando, aspirador,
cota completa vencendo, derrota por 9
sucatas perdidas (3 erros por vida),
pausa, recomecar, cota 15 e joystick
(sobe, desce e apara sucata).
Resultado: 66/66 na CG6, 67/67 na RG6
mono (checagem extra de preto sobre
branco) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
