# Tasty Toads - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Rumpelstiltskin nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto infantil dos irmaos Grimm. A
pasta reservada foi renomeada de
`rumpelstiltskin/` para
`tasty-toads/`, slug conferido livre
no catalogo, no repo e na sequencia
166 antes de fixar o substituto e de
novo antes de escrever.

Substituto: Tasty Toads, de Andrew
Brewster, type-in para ZX81 em
Sinclair User, julho de 1983, p. 56,
conforme o indice The Type Fantastic
dos type-ins ZX80/81 da revista. Nao
foi localizada descricao publica alem
de titulo, autor e pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: o sapo anda nas
vitorias-regias comendo as moscas
numeradas que descem, na ordem do
alvo indicado (1 a 5, em ciclo), 100
pontos cada; numero errado custa 50,
perder o alvo custa 100 e comer a
vespa custa uma vida (3 vidas); a
lingua apanha a vespa que estiver na
coluna do sapo por 25 pontos, e vespa
que cai na agua tambem vale 25; vence
quem completar a cota antes do tempo,
com bonus do tempo restante e das
vidas; as moscas aceleram a cada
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

- Teclado: O/P/A/Z move o sapo, M
  lingua. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes movem o sapo,
  fogo lingua.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `tasty-toads` e
  `tasty-toads-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `tasty-toads-mono` e
  `tasty-toads-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `tasty-toads-sg6` e
  `tasty-toads-sg6-basic`.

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

- tasty-toads.bin BSS_END=$2B43
- tasty-toads-basic.bin BSS_END=$2D21
- tasty-toads-mono.bin BSS_END=$2B64
- tasty-toads-mono-basic.bin
  BSS_END=$2D42
- tasty-toads-sg6.bin BSS_END=$2AE6
- tasty-toads-sg6-basic.bin
  BSS_END=$2CC4

Fonte unica em `src/tasty-toads.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que come as moscas na ordem,
junco bloqueando, lingua, cota
completa vencendo, derrota procurando
a vespa, pausa, recomecar, cota 15 e
joystick (sobe, baixo e come mosca).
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
