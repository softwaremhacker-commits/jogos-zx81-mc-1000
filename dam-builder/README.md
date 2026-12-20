# Dam Builder - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Three Little Pigs nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers e
zx81stuff); e o conto infantil dos
tres porquinhos. A pasta reservada
foi renomeada de
`the-three-little-pigs/` para
`dam-builder/`, slug conferido
livre no catalogo, no repo e na
sequencia 165 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Dam Builder, de David
Jackson, type-in para ZX81 em
Sinclair Programs, dezembro de
1983, p. 47, conforme o indice
The Type Fantastic dos type-ins
ZX80/81 da revista. Nao foi
localizada descricao publica alem
de titulo, autor e pagina.

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
8 troncos descem o rio nas faixas,
nos dois sentidos, e voltam pela
outra margem; o gancho do
guindaste pega o tronco que
estiver na celula dele para erguer
a barragem (tronco comum 100
pontos, dourado 250, sorteado ao
repor); errar o gancho racha o
muro - 3 rachaduras derrubam a
obra; vence quem fechar a cota de
troncos antes do tempo, com bonus
do tempo restante e do muro; os
troncos aceleram a cada pega;
niveis A (FACIL 90 s, NORMAL
60 s, DIFICIL 40 s, com tronco
mais rapido); B cota 8 ou 12;
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo),
H ajuda. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o gancho
  pelo rio, M baixa o gancho. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem o
  gancho, fogo baixa o gancho.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `dam-builder` e
  `dam-builder-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `dam-builder-mono`
  e `dam-builder-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `dam-builder-sg6` e
  `dam-builder-sg6-basic`.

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

- dam-builder.bin BSS_END=$2859
- dam-builder-basic.bin BSS_END=$2A37
- dam-builder-mono.bin BSS_END=$2880
- dam-builder-mono-basic.bin BSS_END=$2A5E
- dam-builder-sg6.bin BSS_END=$283F
- dam-builder-sg6-basic.bin BSS_END=$2A1D

Fonte unica em `src/dam-builder.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, margem
bloqueando, movimentos, erro que
racha o muro, piloto que intercepta
os troncos e completa a cota
vencendo, derrota com 3
rachaduras, pausa, recomecar, cota
12 e joystick (sobe, baixo e pega
tronco). Resultado: 65/65 na CG6,
66/66 na RG6 mono (checagem extra
de preto sobre branco) e 65/65 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
