# Conveyor Belt - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Puss in Boots nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto infantil do gato de botas. A
pasta reservada foi renomeada de
`puss-in-boots/` para
`conveyor-belt/`, slug conferido livre
no catalogo, no repo e na sequencia
167 antes de fixar o substituto e de
novo antes de escrever.

Substituto: Conveyor Belt, de Gerald
Hayden, type-in para ZX81 em
Sinclair Programs, julho de 1984,
p. 40, conforme o indice The Type
Fantastic dos type-ins ZX80/81 da
revista. Nao foi localizada descricao
publica alem de titulo, autor e
pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: a esteira no topo solta
caixas numeradas que descem pelas
calhas da fabrica; o operario anda no
piso (duas fileiras) pegando as
caixas na ordem do pedido indicado
(1 a 5, em ciclo), 100 pontos cada;
numero errado custa 50, perder a
caixa do pedido custa 100 e pegar a
bomba custa uma vida (3 vidas); o
gancho apanha a bomba que estiver na
coluna do operario por 25 pontos, e
bomba que cai no piso tambem vale 25;
vence quem completar a cota antes do
tempo, com bonus do tempo restante e
das vidas; as caixas aceleram a cada
acerto; niveis A (FACIL 100 s, NORMAL
80 s, DIFICIL 55 s, com descida mais
rapida); B cota 10 ou 15; ESPACO
pausa (na pausa, R recomeca e T volta
ao titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o operario, M
  gancho. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes movem o
  operario, fogo gancho.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `conveyor-belt` e
  `conveyor-belt-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `conveyor-belt-mono` e
  `conveyor-belt-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `conveyor-belt-sg6` e
  `conveyor-belt-sg6-basic`.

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

- conveyor-belt.bin BSS_END=$2B40
- conveyor-belt-basic.bin BSS_END=$2D1E
- conveyor-belt-mono.bin BSS_END=$2B61
- conveyor-belt-mono-basic.bin
  BSS_END=$2D3F
- conveyor-belt-sg6.bin BSS_END=$2AC4
- conveyor-belt-sg6-basic.bin
  BSS_END=$2CA2

Fonte unica em `src/conveyor-belt.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que pega as caixas na ordem,
pilar bloqueando, gancho, cota
completa vencendo, derrota procurando
a bomba, pausa, recomecar, cota 15 e
joystick (sobe, baixo e pega caixa).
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
