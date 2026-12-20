# Egg Hunt - TS1000/ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Curly Locks nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`curly-locks/` para `egg-hunt/`,
slug conferido livre no catalogo,
no repo e na sequencia 161 antes
de fixar o substituto e de novo
antes de escrever.

Substituto: Egg Hunt, de Joey
Latimer, type-in para
Timex/Sinclair 1000 em Family
Computing, abril de 1984,
conforme o acervo Timex/Sinclair
Computers: o programa nomeia
lugares para esconder ovos de
Pascoa e o jogador procura
digitando a cor do ovo.

Mecanica recriada da descricao
publica, sem ROM, codigo, arte ou
lugares copiados. Adaptacoes
declaradas: a busca vira uma
grade 6x4 de arbustos com cursor;
cada erro da dica QUENTE, MORNO
ou FRIO pela distancia do ovo
mais perto; niveis A (FACIL 5,
NORMAL 6, DIFICIL 8 ovos); modos
B BUSCA (buscas limitadas:
ovos + 10) e TEMPO (90 segundos,
erro custa 5 segundos); combo de
acertos seguidos vale bonus;
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo),
H ajuda. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o cursor,
  M procura no arbusto. Q e inerte
  no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem o
  cursor, fogo procura.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `egg-hunt` e
  `egg-hunt-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `egg-hunt-mono` e
  `egg-hunt-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `egg-hunt-sg6` e
  `egg-hunt-sg6-basic`.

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

- egg-hunt.bin BSS_END=$2710
- egg-hunt-basic.bin BSS_END=$28EE
- egg-hunt-mono.bin BSS_END=$27B0
- egg-hunt-mono-basic.bin BSS_END=$298E
- egg-hunt-sg6.bin BSS_END=$27A7
- egg-hunt-sg6-basic.bin BSS_END=$2985

Fonte unica em `src/egg-hunt.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, cursor ate os
cantos, erro de proposito com dica
e gasto de busca, piloto acha os 6
ovos e vence, derrota gastando as
buscas em arbustos vazios, pausa,
recomecar, modo TEMPO com erro
custando 5 segundos e joystick
(baixo, move e fogo acha ovo).
Resultado: 63/63 na CG6, 64/64 na
RG6 mono (checagem extra de preto
sobre branco) e 63/63 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
