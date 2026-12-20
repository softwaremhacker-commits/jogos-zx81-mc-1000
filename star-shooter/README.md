# Star Shooter - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Cinderella nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff e indices de type-ins
como The Type Fantastic); e o conto
infantil da Cinderela. A pasta
reservada foi renomeada de
`cinderella/` para `star-shooter/`,
slug conferido livre no catalogo,
no repo e na sequencia 166 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Star Shooter, type-in
para ZX81 publicado na secao ZX-81
de Sinclair Programs, setembro de
1983, p. 50 (sumario da edicao).
Nao foi localizada descricao
publica alem do titulo e da pagina.

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: a nave se
move na base e atira nas estrelas
que descem, 100 pontos cada;
atirar num asteroide custa 50;
estrela que chega ao chao custa
100, asteroide que chega ao chao
rende 25; colisao com estrela ou
asteroide custa uma vida (3
vidas); vence quem completar a
cota antes do tempo, com bonus do
tempo restante e das vidas; a
queda acelera a cada acerto;
niveis A (FACIL 100 s, NORMAL
80 s, DIFICIL 55 s, com queda mais
rapida); B cota 10 ou 15; ESPACO
pausa (na pausa, R recomeca e T
volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a nave,
  M atira. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem a
  nave, fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `star-shooter`
  e `star-shooter-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `star-shooter-mono` e
  `star-shooter-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `star-shooter-sg6` e
  `star-shooter-sg6-basic`.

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

- star-shooter.bin BSS_END=$29B1
- star-shooter-basic.bin BSS_END=$2B8F
- star-shooter-mono.bin BSS_END=$29D0
- star-shooter-mono-basic.bin BSS_END=$2BAE
- star-shooter-sg6.bin BSS_END=$29DA
- star-shooter-sg6-basic.bin BSS_END=$2BB8

Fonte unica em `src/star-shooter.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, piloto que
abate as estrelas, parede
bloqueando, tiro, cota completa
vencendo, derrota por colisao,
pausa, recomecar, cota 15 e
joystick (sobe, baixo e abate
estrela). Resultado: 66/66 na CG6,
67/67 na RG6 mono (checagem extra
de preto sobre branco, conferido
tambem visualmente no
preview-mono) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
