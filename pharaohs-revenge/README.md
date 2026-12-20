# Pharaoh's Revenge - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado **Little Bo Peep**
nao tem edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) - e so a
cantiga, com a personagem aparecendo em
aventuras de outras maquinas. Substituto:
**Pharaoh's Revenge**, listagem em *70 Games
for the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 16),
sumario do livro conferido. O slug
`pharaohs-revenge` estava livre no catalogo,
no repo (`pharaohs-tomb` e outro titulo) e na
sequencia 143 (conferido antes de fixar e de
novo antes de escrever); a pasta reservada
`little-bo-peep/` foi renomeada para
`pharaohs-revenge/`.

A mecanica foi recriada do titulo e do genero,
sem ROM, codigo, arte ou textos copiados, com
adaptacoes declaradas: o explorador recolhe
escaravelhos na tumba fugindo da mumia que
persegue contornando os blocos. Escaravelho
vale 10, dourado vale 50; a cada 5 recolhidos
sobe o nivel (mumia mais rapida; segunda
mumia a partir do nivel 3); 25 recolhidos
vencem; mumia que encosta tira uma vida (3 ou
5 vidas). M/fogo acende a tocha e atordoa as
mumias proximas, com recarga. Opcoes no
titulo: A velocidade da mumia
(lenta/normal/rapida), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P/A/Z move o explorador, M acende
  a tocha, T pausa, R recomeca, ENTER
  comeca/volta.
- Joystick 1: direcoes movem, fogo acende a
  tocha e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o
  baixo do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `pharaohs-revenge.wav/.cas`,
  `pharaohs-revenge-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco:
  `pharaohs-revenge-mono.wav/.cas`,
  `pharaohs-revenge-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `pharaohs-revenge-sg6.wav/.cas`,
  `pharaohs-revenge-sg6-basic.wav/.cas` (previews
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

- pharaohs-revenge.bin BSS_END=$2B6B
- pharaohs-revenge-basic.bin BSS_END=$2D49
- pharaohs-revenge-mono.bin BSS_END=$2B8F
- pharaohs-revenge-mono-basic.bin BSS_END=$2D6D
- pharaohs-revenge-sg6.bin BSS_END=$2CCF
- pharaohs-revenge-sg6-basic.bin BSS_END=$2EAD

Fonte unica em `src/pharaohs-revenge.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, explorador move
nas 4 direcoes, mumia persegue, tocha, pausa,
recomecar, relogio e joystick completo. Resultado:
35/35 verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
