# Smaug — ZX 81 para MC-1000 (sequência 202)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Wishing Table**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Smaug**, de Cathryn M Corns, type-in
para o ZX81 em *Sinclair Programs*, maio/junho de
1982, p. 37 (The Type Fantastic também o registra
com autor, edição e página). A descrição pública é
a de um labirinto circular de salas em que o
objetivo é atravessá-lo, achar Smaug, o dragão, e
matá-lo. O slug `smaug` estava livre no catálogo,
no repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-wishing-table/` foi renomeada para
`smaug/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o herói na caverna de anéis circulares de
salas, com a câmara do dragão no centro. Junte as
pilhas de ouro espalhadas pelos anéis (+50 cada):
só com a cota fechada a espada fere Smaug. Ele
dorme na câmara, mas acorda se você entrar nela ou
fechar a cota — e passa a perseguir você pelos
anéis. De perto, golpeie com M/fogo (+100 por
golpe; o dragão fica atordoado um instante a cada
golpe). Ser alcançado por ele, ou deixar a tocha
apagar, custa uma vida (3 no total); o herói volta
à entrada e Smaug, à câmara.

- Cota de 6 ou 10 pilhas de ouro; bônus de 100 por
  vida restante e 2 por segundo de tocha que sobrar.
- Título: **A** muda o nível (velocidade e vida do
  dragão e tempo de tocha: fácil 2 golpes/240 s,
  normal 3/180 s, difícil 4/120 s), **B** muda a
  cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** golpeia. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o herói, fogo golpeia.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (caverna verde, pedra azul, ouro amarelo, dragão vermelho) | `smaug.wav/.cas` | `smaug-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `smaug-mono.wav/.cas` | `smaug-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `smaug-sg6.wav/.cas` | `smaug-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F2A, CG6-BASIC $3108, RG6
$303A, RG6-BASIC $3218, SG6 $2F32, SG6-BASIC $3110.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, Q inerte no
teclado, parede barrando o herói, movimento nas
quatro direções, balanço da espada no ar, piloto que
navega pelos anéis juntando o ouro até fechar a cota
de 6 (o que acorda o dragão), golpes de perto até
matar Smaug com bônus, golpe sem cota não ferindo e
acordando o dragão, derrota sendo alcançado até
zerar as vidas no difícil, pausa/recomeçar/título,
cota 10 com dez pilhas e joystick (inclusive o
"baixo" em Q movendo o herói e o fogo golpeando).
Tudo verde: CG6 74/74, RG6 75/75 (checagem extra de
preto sobre branco), SG6 74/74. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/smaug.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
