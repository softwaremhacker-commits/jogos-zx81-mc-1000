# City Lander - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Over in the Meadow nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil de contagem
(1870), sem jogo de ZX81. A pasta
reservada foi renomeada de
`over-in-the-meadow/` para
`city-lander/`, slug conferido
livre no catalogo, no repo e na
sequencia 164 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: City Lander, de
R. Entwhistle, type-in para ZX81
em Sinclair Programs, setembro
de 1983, p. 40, conforme o
indice The Type Fantastic dos
programas ZX80/81 da revista
(comp 81, jogo, BASIC).

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
cidade propria de 6 predios com
plataforma marcada num telhado;
pousar devagar nela vale 100
mais o combustivel restante;
3 pousos bons vencem; cair em
outro telhado ou no chao, ou
chegar rapido demais, custa uma
nave; combustivel limitado e
vento lateral; niveis A (FACIL
sem vento e mais combustivel,
NORMAL, DIFICIL vento forte e
menos combustivel); B naves 3
ou 5; ESPACO pausa (na pausa,
R recomeca e T volta ao titulo),
H ajuda. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P propulsor lateral,
  A ou M propulsor principal (sobe),
  Z desce mais rapido. Q e inerte
  no teclado (e o baixo do
  joystick 1). No titulo, A muda
  o nivel, B muda as naves, H
  ajuda, ENTER comeca.
- Joystick 1: esquerda/direita
  lateral, cima ou fogo propulsor,
  baixo desce mais rapido.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `city-lander` e
  `city-lander-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `city-lander-mono`
  e `city-lander-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `city-lander-sg6` e
  `city-lander-sg6-basic`.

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

- city-lander.bin BSS_END=$2793
- city-lander-basic.bin BSS_END=$2971
- city-lander-mono.bin BSS_END=$27B6
- city-lander-mono-basic.bin BSS_END=$2994
- city-lander-sg6.bin BSS_END=$2A5A
- city-lander-sg6-basic.bin BSS_END=$2C38

Fonte unica em `src/city-lander.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e naves, ajuda, Q
inerte no teclado, propulsor e
combustivel, lateral O/P, piloto
automatico pousa 3 vezes e vence,
derrota deixando cair 3 vezes,
pausa, recomecar, naves 5 e
joystick (baixo, fogo propulsor e
direita). Resultado: 61/61 na CG6,
62/62 na RG6 mono (checagem extra
de preto sobre branco) e 61/61
na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
