# Danger UXB — ZX 81 para MC-1000 (sequência 226)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Crow and the Pitcher**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Danger UXB**, de Roger
Harmsworth, type-in para o ZX81 em *ZX
Computing*, fevereiro/março de 1984 (vol. 1,
n. 11), p. 13. No sumário da revista, é um jogo
ZX81 de bomba não detonada (UXB, *unexploded
bomb*) do qual não se "explode" fora. O slug
`danger-uxb` estava livre no catálogo, no
repositório e nas sequências (conferido antes
de fixar, incluindo a variante `dangeruxb`,
slug com/sem hífen, o título e a fonte revista
+ edição + página); a pasta reservada
`the-crow-and-the-pitcher/` foi renomeada para
`danger-uxb/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

Adaptação declarada: o desativador anda pela
rua 16x8 com escombros que barram o passo.
Cada bomba pede o alicate primeiro: pegar o
alicate vale 10 pontos; sobre a bomba, **M**/fogo
corta um fio por vez (+20), e cortar os 3 fios
desativa a bomba (+40) e cumpre a cota. O
fusível começa em 70 e drena com o tempo (o
nível manda no ritmo); zerar explode e custa
uma das 3 vidas. Na metade da cota o fusível
acelera. Fora da bomba, **M**/fogo é a sonda:
custa 5 de tempo e congela o fusível por
alguns quadros. Bônus de 100 por vida restante
e 2 por tempo que sobrar.

- Cota de 6 ou 10 bombas desativadas; bônus de
  100 por vida restante e 2 por tempo restante.
- Título: **A** muda o nível (ritmo do fusível:
  fácil, normal, difícil), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** corta o fio ou sonda. A
  tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: direções movem, fogo corta/sonda.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (rua verde, desativador amarelo/vermelho, bomba vermelha, alicate e escombros azuis) | `danger-uxb.wav/.cas` | `danger-uxb-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `danger-uxb-mono.wav/.cas` | `danger-uxb-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; rua azul, barreiras e bomba vermelhas, escombros verdes pela cor por byte) | `danger-uxb-sg6.wav/.cas` | `danger-uxb-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2D92, CG6-BASIC
$2F70, RG6 $2DC1, RG6-BASIC $2F9F, SG6 $2D75,
SG6-BASIC $2F53.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor da bomba ou de
um escombro pode tingir a casa vizinha).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, mover nas quatro direções,
sonda custando tempo e congelando o fusível,
piloto em busca em largura que pega o alicate,
vai à bomba e corta os 3 fios desviando dos
escombros até cumprir a cota de 6 e vencer,
fusível acelerando na metade da cota, deixar o
tempo zerar até zerar as vidas, pausa/
recomeçar/título, cota 10 e joystick (inclusive
o "baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 71/71, RG6 72/72 (checagem extra
de preto sobre branco), SG6 71/71. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/danger-uxb.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
