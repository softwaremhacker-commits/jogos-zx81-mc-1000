# Bouncing Letters - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Michael Finnegan nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`michael-finnegan/` para
`bouncing-letters/`, slug conferido
livre no catalogo, no repo e na
sequencia 160 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Bouncing Letters,
programa em codigo de maquina para
ZX81 1K da Cassette One de Michael
Orwin (onze programas 1K), conforme
anuncio e resenha na Sinclair User
de novembro de 1982.

As regras originais nao sobrevivem
nas descricoes publicas: mecanica
recriada do titulo, sem ROM, codigo,
arte ou textos copiados. Adaptacoes
declaradas: uma cesta pega a letra
alvo (em destaque) entre 6 letras
quicando pela arena; pegar a errada
custa uma das 3 vidas; niveis A
(FACIL, NORMAL, DIFICIL), modos B
PALAVRAS (soletrar 3 palavras de 5
letras, na ordem) e TEMPO (90
segundos; pegar 10 letras alvo
vence), corrida temporaria, ESPACO
pausa (na pausa, R recomeca e T
volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a cesta, M
  corrida. Q e inerte no teclado (e
  o baixo do joystick 1). No titulo,
  A muda o nivel, B muda o modo, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes movem a
  cesta, fogo corrida.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `bouncing-letters` e
  `bouncing-letters-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `bouncing-letters-mono`
  e `bouncing-letters-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `bouncing-letters-sg6` e
  `bouncing-letters-sg6-basic`.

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

- bouncing-letters.bin BSS_END=$2848
- bouncing-letters-basic.bin BSS_END=$2A26
- bouncing-letters-mono.bin BSS_END=$286B
- bouncing-letters-mono-basic.bin BSS_END=$2A49
- bouncing-letters-sg6.bin BSS_END=$2957
- bouncing-letters-sg6-basic.bin BSS_END=$2B35

Fonte unica em
`src/bouncing-letters.c` (C original,
modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, 6
letras quicando, Q inerte no
teclado, direcoes O/P/A/Z, corrida,
pegar a letra alvo e a errada com
piloto automatico, pausa, recomecar,
modo TEMPO com relogio e joystick
(baixo, move e fogo corrida).
Resultado: 54/54 na CG6, 55/55 na
RG6 mono (checagem extra de preto
sobre branco) e 54/54 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
