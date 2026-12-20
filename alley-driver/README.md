# Alley Driver - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado This Little Piggy nao tem
edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Alley Driver**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 56). O slug
`alley-driver` estava livre no catalogo,
no repo e na sequencia 146 (conferido antes de
fixar e de novo antes de escrever), e a pasta foi
renomeada de `this-little-piggy/` para
`alley-driver/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
carro desce o beco entre muros; latas e caixas
descem na contramao e bater tira uma vida; lata
de combustivel pega vale +50; cada desvio vale
+10, e o turbo acelera tudo e dobra o desvio.
A cada 8 desvios sobe o nivel (obstaculos mais
rapidos); 30 desvios vencem; 3 ou 5 vidas.
Opcoes no titulo: A velocidade
(lenta/normal/rapida), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P move o carro, A/Z sobe/desce,
  M liga o turbo, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem o carro,
  fogo e turbo e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `alley-driver.wav/.cas`,
  `alley-driver-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `alley-driver-mono.wav/.cas`,
  `alley-driver-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `alley-driver-sg6.wav/.cas`,
  `alley-driver-sg6-basic.wav/.cas`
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

- alley-driver.bin BSS_END=$27F5
- alley-driver-basic.bin BSS_END=$29D3
- alley-driver-mono.bin BSS_END=$280F
- alley-driver-mono-basic.bin BSS_END=$29ED
- alley-driver-sg6.bin BSS_END=$2997
- alley-driver-sg6-basic.bin BSS_END=$2B75

Fonte unica em `src/alley-driver.c`
(C original, modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, carro nas
4 direcoes, obstaculo desce o beco, turbo
(teclado e joystick), pausa, recomecar,
relogio e joystick completo. Resultado:
35/35 verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
