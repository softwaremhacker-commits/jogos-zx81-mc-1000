# Galactic Invasion - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Wee Willie Winkie nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil escocesa.
Substituto: **Galactic Invasion**, da fita
*Super Programs 6* (ICL, Sinclair, 1981/82, para
ZX81 + 16K RAM, ao lado de Journey into Danger,
Create, Nine Hole Golf, Solitaire e Daylight
Robbery); a Sinclair Library registra Galactic
Invasion para ZX81 16K. O slug `galactic-invasion`
estava livre no catalogo, no repo e na sequencia
145 (conferido antes de fixar e de novo antes de
escrever), e a pasta foi renomeada de
`wee-willie-winkie/` para `galactic-invasion/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
formacao de 24 naves alienigenas (4 fileiras x 6)
avanca de lado, desce a cada virada e solta bombas;
a nave defensora move e atira (10 a 40 pontos por
fileira, fileira de cima vale mais). Bomba ou
pouso da formacao tira uma vida; destruir as
2 ondas vence; 3 ou 5 vidas. Opcoes no titulo:
A velocidade (lenta/normal/rapida), B vidas (3/5),
H ajuda.

## Controles

- Teclado: O/P move a nave, A/Z altura,
  M atira, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo atira e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `galactic-invasion.wav/.cas`,
  `galactic-invasion-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `galactic-invasion-mono.wav/.cas`,
  `galactic-invasion-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `galactic-invasion-sg6.wav/.cas`,
  `galactic-invasion-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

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

- galactic-invasion.bin BSS_END=$27E0
- galactic-invasion-basic.bin BSS_END=$29BE
- galactic-invasion-mono.bin BSS_END=$2804
- galactic-invasion-mono-basic.bin BSS_END=$29E2
- galactic-invasion-sg6.bin BSS_END=$29BE
- galactic-invasion-sg6-basic.bin BSS_END=$2B9C

Fonte unica em `src/galactic-invasion.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, nave move nas
4 direcoes e atira, formacao avanca, bombas,
pausa, recomecar, relogio e joystick completo.
Resultado: 35/35 verificacoes em cada uma das tres
versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
