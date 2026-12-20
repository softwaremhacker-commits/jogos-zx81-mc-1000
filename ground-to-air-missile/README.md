# Ground to Air Missile - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Jack Sprat nao tem
edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Ground to Air Missile**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 5). O slug
`ground-to-air-missile` estava livre no catalogo,
no repo e na sequencia 145 (conferido antes de
fixar e de novo antes de escrever), e a pasta foi
renomeada de `jack-sprat/` para
`ground-to-air-missile/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
bateria antiaerea no solo, mira de altitude; o
missel sobe e explode na altura da mira, derrubando
aviao perto da explosao (+20, dourado +50). Aviao
solta bomba de vez em quando: se acertar a bateria,
tira uma vida; aviao que cruza a tela escapa.
A cada 6 derrubados sobe o nivel (avioes mais
rapidos); 20 derrubados vencem; 3 ou 5 vidas.
Opcoes no titulo: A velocidade
(lenta/normal/rapida), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P move a bateria, A/Z altura da mira,
  M lanca o missel, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem bateria e mira,
  fogo lanca e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `ground-to-air-missile.wav/.cas`,
  `ground-to-air-missile-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `ground-to-air-missile-mono.wav/.cas`,
  `ground-to-air-missile-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `ground-to-air-missile-sg6.wav/.cas`,
  `ground-to-air-missile-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms` ao
lado do `mc1000.zip`, ligue ate o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`: monte,
digite `LOAD`, Play, depois `RUN` (rebobine antes
de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB) em todos:

- ground-to-air-missile.bin BSS_END=$2A2D
- ground-to-air-missile-basic.bin BSS_END=$2C0B
- ground-to-air-missile-mono.bin BSS_END=$2A49
- ground-to-air-missile-mono-basic.bin BSS_END=$2C27
- ground-to-air-missile-sg6.bin BSS_END=$2BD1
- ground-to-air-missile-sg6-basic.bin BSS_END=$2DAF

Fonte unica em `src/ground-to-air-missile.c`
(C original, modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, bateria e mira
nas 4 direcoes, aviao cruza o ceu, lancamento do
missel (teclado e joystick), pausa, recomecar,
relogio e joystick completo. Resultado:
35/35 verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
