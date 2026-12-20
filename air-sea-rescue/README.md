# Air-Sea Rescue - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Little Mermaid nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen (e o filme e o
jogo de NES de 1991). A pasta
reservada foi renomeada de
`the-little-mermaid/` para
`air-sea-rescue/`, slug conferido
livre no catalogo, no repo e na
sequencia 168 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Air-Sea Rescue, de Andrew
Blackburn, type-in para ZX81 em
Sinclair Programs, setembro/outubro
de 1982, p. 13, conforme o indice
The Type Fantastic dos type-ins
ZX80/81 da revista. Nao foi
localizada descricao publica alem de
titulo, autor e pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: o helicoptero voa sobre
o mar (farol a esquerda, navio de
resgate a direita) e desce a cesta
do guincho ate a superficie; nadador
a ate uma coluna e icado, e o ponto
vale ao entregar no navio (resgate
+150, ferido de boia vermelha +250);
o tubarao patrulha a superficie e
cesta sobre ele custa uma vida (3
vidas); nadador que espera demais se
afoga e tambem custa vida, com aviso
SOS quando cansado; vence quem
completar a cota antes do tempo, com
bonus do tempo restante e das vidas;
deriva e tubarao aceleram a cada
resgate; niveis A (FACIL 100 s,
NORMAL 80 s, DIFICIL 55 s, com
paciencia e deriva mais apertadas);
B cota 8 ou 12; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z voa, M desce a
  cesta. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes voam, fogo
  desce a cesta.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `air-sea-rescue` e
  `air-sea-rescue-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `air-sea-rescue-mono` e
  `air-sea-rescue-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `air-sea-rescue-sg6` e
  `air-sea-rescue-sg6-basic`.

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

- air-sea-rescue.bin BSS_END=$319F
- air-sea-rescue-basic.bin
  BSS_END=$337D
- air-sea-rescue-mono.bin
  BSS_END=$31C6
- air-sea-rescue-mono-basic.bin
  BSS_END=$33A4
- air-sea-rescue-sg6.bin
  BSS_END=$30F6
- air-sea-rescue-sg6-basic.bin
  BSS_END=$32D4

Fonte unica em `src/air-sea-rescue.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
farol bloqueando, guincho, piloto que
ica os nadadores longe do tubarao e
entrega no navio, cota completa
vencendo, derrota por afogamentos,
pausa, recomecar, cota 12 e joystick
(desce, sobe e resgata).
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
