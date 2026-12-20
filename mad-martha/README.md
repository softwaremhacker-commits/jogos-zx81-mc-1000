# Mad Martha - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
The Pied Piper nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
conto/cantiga. Substituto:
**Mad Martha** (Saturnsoft, 1982),
aventura em BASIC anunciada para
Spectrum ou ZX81 em 16K em
*Computer and Video Games*,
dez/1982; depois Mikro-Gen no
Spectrum. O slug `mad-martha`
estava livre no catalogo, no repo
e na sequencia 156 (conferido
antes de fixar e de novo antes de
escrever), e a pasta foi renomeada
de `the-pied-piper/` para
`mad-martha/`.

Mecanica recriada das descricoes
publicas, sem ROM, codigo, arte ou
textos copiados: Henry pega as
notas escondidas pela casa (de 50
para 100) e sai pela porta,
fugindo de Martha e do gato, sem
acordar o bebe. Adaptacoes
declaradas: a aventura vira
furtividade em grade, 5 notas de
10 por noite, 3 noites, 3 vidas;
correr perto do berco acorda o
bebe e Martha acelera em alerta;
niveis A (velocidade de Martha),
modos B TEMPO (45 s por noite) e
LIVRE (sem relogio), H ajuda.

## Controles

- Teclado: O/P/A/Z move, M corre
  (segurado), T pausa, R recomeca.
- Joystick 1: direcoes movem, fogo
  corre e comeca.
- Quem comeca escolhe o controle;
  nao misture teclado e joystick
  no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa (BASIC
LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `mad-martha.wav/.cas`,
  `mad-martha-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `mad-martha-mono.wav/.cas`,
  `mad-martha-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `mad-martha-sg6.wav/.cas`,
  `mad-martha-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a
pasta `roms` ao lado do
`mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita
(Gerenciador de Arquivos >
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

- mad-martha.bin BSS_END=$2975
- mad-martha-basic.bin BSS_END=$2B53
- mad-martha-mono.bin BSS_END=$299E
- mad-martha-mono-basic.bin BSS_END=$2B7C
- mad-martha-sg6.bin BSS_END=$2AB7
- mad-martha-sg6-basic.bin BSS_END=$2C95

Fonte unica em `src/mad-martha.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, parede
bloqueando, nota pega e pontos,
Martha se movendo, pausa,
recomecar, tempo/Martha custando
vida, modo livre e joystick
(quatro direcoes, Q desce).
Resultado: 48/48 na CG6, 49/49 na
RG6 mono (checagem extra de preto
sobre branco) e 48/48 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
