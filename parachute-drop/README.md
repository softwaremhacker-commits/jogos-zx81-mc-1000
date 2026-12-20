# Parachute Drop - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Steadfast Tin Soldier nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen (1838), sem jogo
ZX81 localizado. A pasta reservada
foi renomeada de
`the-steadfast-tin-soldier/` para
`parachute-drop/`, slug conferido
livre no catalogo, no repo e na
sequencia 169 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Parachute Drop, type-in
da secao ZX-81 de Sinclair Programs,
outubro de 1983, p. 27, conforme o
sumario da revista. Nao foi
localizada descricao publica alem de
titulo e pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: o aviao cruza o topo da
tela (grade 16x11) e o jogador salta
dele, guiando o paraquedas ate pousar
no alvo no campo; pouso vale 100,
mais bonus conforme o alvo encolhe a
cada dois pousos (de 5 ate 2 casas) e
+50 no centro do alvo; fora do alvo
custa uma vida (3 vidas) e 3 voltas
do aviao sem saltar tambem custam
uma vida; o vento de cada salto
(-1, 0 ou +1, mostrado no placar)
empurra o paraquedas de lado durante
a queda, sem vento no nivel FACIL;
completar a cota vence, com bonus
das vidas restantes. Niveis A (FACIL,
NORMAL, DIFICIL: ritmo do aviao e da
queda e vento); B cota 6 ou 10
pousos; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: M salta do aviao, O/P guia
  o paraquedas, Z acelera a queda, A
  freia a queda. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: fogo salta, esquerda e
  direita guiam, baixo acelera a
  queda, cima freia.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `parachute-drop` e
  `parachute-drop-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `parachute-drop-mono` e
  `parachute-drop-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `parachute-drop-sg6` e
  `parachute-drop-sg6-basic`.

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

- parachute-drop.bin BSS_END=$28FB
- parachute-drop-basic.bin
  BSS_END=$2AD9
- parachute-drop-mono.bin
  BSS_END=$2922
- parachute-drop-mono-basic.bin
  BSS_END=$2B00
- parachute-drop-sg6.bin
  BSS_END=$286A
- parachute-drop-sg6-basic.bin
  BSS_END=$2A48

Fonte unica em `src/parachute-drop.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que salta do aviao guiando o
paraquedas ate o centro do alvo,
cota completa vencendo, derrota por
3 pousos fora do alvo, pausa,
recomecar, cota 10 e joystick (baixo
e pouso no alvo).
Resultado: 55/55 na CG6, 56/56 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 55/55 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
