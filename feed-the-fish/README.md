# Feed the Fish - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Rapunzel nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto infantil dos irmaos Grimm. A
pasta reservada foi renomeada de
`rapunzel/` para `feed-the-fish/`,
slug conferido livre no catalogo, no
repo e na sequencia 167 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Feed the Fish, de Fiona
Ede, type-in para ZX81 em Sinclair
Programs, abril de 1984, p. 39,
conforme o indice The Type Fantastic
dos type-ins ZX80/81 da revista. Nao
foi localizada descricao publica alem
de titulo, autor e pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: o barco anda na
superficie e solta racao (ate 3
caindo) para os 5 peixes que nadam
nas faixas abaixo; a boca alcanca a
coluna vizinha; peixe vale 100,
dourado 250, piranha come a racao e
custa uma vida (3 vidas); racao que
chega ao fundo custa 25 e conta
erro, e 3 erros custam uma vida;
vence quem completar a cota antes do
tempo, com bonus do tempo restante e
das vidas; os peixes aceleram a cada
acerto; niveis A (FACIL 100 s, NORMAL
80 s, DIFICIL 55 s, com nado mais
rapido); B cota 10 ou 15; ESPACO
pausa (na pausa, R recomeca e T volta
ao titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o barco, M
  solta racao. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem o barco,
  fogo solta racao.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `feed-the-fish` e
  `feed-the-fish-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `feed-the-fish-mono` e
  `feed-the-fish-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `feed-the-fish-sg6` e
  `feed-the-fish-sg6-basic`.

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

- feed-the-fish.bin BSS_END=$2E44
- feed-the-fish-basic.bin BSS_END=$3022
- feed-the-fish-mono.bin BSS_END=$2E69
- feed-the-fish-mono-basic.bin
  BSS_END=$3047
- feed-the-fish-sg6.bin BSS_END=$2E15
- feed-the-fish-sg6-basic.bin
  BSS_END=$2FF3

Fonte unica em `src/feed-the-fish.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que alimenta os peixes, pedra
bloqueando, racao, cota completa
vencendo, derrota por 9 racoes
perdidas (3 erros por vida), pausa,
recomecar, cota 15 e joystick (desce,
sobe e alimenta peixe).
Resultado: 67/67 na CG6, 68/68 na RG6
mono (checagem extra de preto sobre
branco) e 67/67 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
