# Race Track - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Goosey Goosey Gander nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`goosey-goosey-gander/` para
`race-track/`, slug conferido livre
no catalogo, no repo e na sequencia
159 antes de fixar o substituto e
de novo antes de escrever
(Slithery Jim, da mesma edicao, foi
descartado por ja haver um vizinho
`slug-slither/` na sequencia).

Substituto: Race Track, listagem da
secao ZX81 de Sinclair Programs,
outubro de 1984, conforme o sumario
da edicao (ao lado de Alien
Shootout, Pro-Printout e Slithery
Jim).

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: o carro
anda em 5 faixas de uma pista que
rola, desviando de carros rivais e
cones (bater custa uma das 3 vidas)
e pegando bandeiras (+50); passar
raspando vale bonus; niveis A
(FACIL, NORMAL, DIFICIL), modos B
3 VOLTAS (completar 3 voltas
vence) e TEMPO (90 segundos; 8
bandeiras vencem), turbo temporario,
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P troca de faixa, A
  acelera, Z freia, M turbo. Q e
  inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita troca
  de faixa, cima acelera, baixo
  freia, fogo turbo.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `race-track` e
  `race-track-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `race-track-mono` e
  `race-track-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `race-track-sg6` e
  `race-track-sg6-basic`.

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

- race-track.bin BSS_END=$2866
- race-track-basic.bin BSS_END=$2A44
- race-track-mono.bin BSS_END=$288C
- race-track-mono-basic.bin BSS_END=$2A6A
- race-track-sg6.bin BSS_END=$29E0
- race-track-sg6-basic.bin BSS_END=$2BBE

Fonte unica em `src/race-track.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda,
entidades surgindo, distancia e
pontos andando, Q inerte no
teclado, direcao O/P ate as faixas
extremas, A acelera e Z freia,
turbo, dirigir com piloto seguro,
bater de proposito e perder vida,
pausa, recomecar, modo TEMPO com
relogio e joystick (baixo freia,
move e fogo turbo).
Resultado: 55/55 na CG6, 56/56 na
RG6 mono (checagem extra de preto
sobre branco) e 55/55 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
