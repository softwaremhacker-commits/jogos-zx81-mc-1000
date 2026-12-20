# Ape Hunt - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Goldilocks nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers e
zx81stuff); o jogo educativo
conhecido e do ZX Spectrum 48K
(Arrow, 1984). A pasta reservada
foi renomeada de `goldilocks/` para
`ape-hunt/`, slug conferido livre
no catalogo, no repo e na
sequencia 164 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Ape Hunt, de Martin
Booth, type-in ZX81 16K em
Sinclair Programs, setembro de
1983, p. 20 (a capa e o indice da
revista chamam Ape Hunter; a lista
de type-ins da Sinclair Programs e
a Sinclair Library registram Ape
Hunt, ZX81 16K).

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
selva propria de 16x11 celulas de
arvores; 5 macacos errantes pela
selva; M/fogo joga a rede, que
captura o macaco encostado ou ate
4 casas na direcao do olhar (+100
cada); 5 bananas valem 50 cada;
macaco que encosta no cacador
custa uma vida; capturar todos
antes do tempo vence, com bonus de
200 mais tempo e vidas restantes;
niveis A (FACIL 120 s, NORMAL
90 s, DIFICIL 60 s, com macaco
mais rapido); B vidas 3 ou 5;
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o cacador
  pela selva, M joga a rede. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda as vidas, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  joga a rede.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `ape-hunt` e
  `ape-hunt-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `ape-hunt-mono` e
  `ape-hunt-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `ape-hunt-sg6` e
  `ape-hunt-sg6-basic`.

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

- ape-hunt.bin BSS_END=$2CF4
- ape-hunt-basic.bin BSS_END=$2ED2
- ape-hunt-mono.bin BSS_END=$2D1B
- ape-hunt-mono-basic.bin BSS_END=$2EF9
- ape-hunt-sg6.bin BSS_END=$2B2C
- ape-hunt-sg6-basic.bin BSS_END=$2D0A

Fonte unica em `src/ape-hunt.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e vidas, ajuda, Q
inerte no teclado, arvore
bloqueando, movimentos, banana,
piloto BFS (busca em largura na
selva) persegue e captura os 5
macacos com a rede e vence,
derrota encostando nos macacos,
pausa, recomecar, vidas 5 e
joystick (baixo, volta a entrada e
captura). Resultado: 64/64 na CG6,
65/65 na RG6 mono (checagem extra
de preto sobre branco) e 64/64 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
