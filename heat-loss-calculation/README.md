# Heat Loss Calculation — ZX 81 para MC-1000 (sequência 227)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Wolf in Sheep's Clothing**. Não foi
confirmada edição ZX81/TS1000 desse título nas
buscas: é a fábula de Esopo, sem jogo ZX81
localizado com esse nome.

Substituto: **Heat Loss Calculation**, de
M K Payne, type-in para o ZX81 16K em
*Sinclair Programs*, novembro de 1983, p. 50
(seção ZX-81 da revista; o programa calcula a
perda de calor de um cômodo em watts a partir
da estrutura, da área, do valor U e da
diferença de temperatura). O slug
`heat-loss-calculation` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo variantes
com/sem hífen e a fonte revista + edição +
página); a pasta reservada
`the-wolf-in-sheeps-clothing/` foi renomeada
para `heat-loss-calculation/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir
do título e da descrição pública, com as
adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

Adaptação declarada: o utilitário vira jogo de
cálculo. A casa mostra a estrutura destacada
(janela, parede, telhado ou porta), a área em
m2, o valor U e a diferença de temperatura DT.
O jogador move o cursor entre 4 cartões e
confirma o cartão com a perda certa:
**W = área x U x DT** (em watts). Acerto vale
50 pontos mais o relógio que sobrar e cumpre a
cota; cartão errado ou relógio zerado custa
uma das 3 vidas. Na metade da cota o relógio
aperta (4 segundos a menos por rodada). O
nível manda no relógio de cada rodada: fácil
30 s, normal 20 s, difícil 12 s. Bônus de 100
por vida restante e 2 por segundo que sobrar
na rodada final.

- Cota de 8 ou 12 acertos; bônus de 100 por
  vida restante e 2 por segundo restante.
- Título: **A** muda o nível (relógio da
  rodada: fácil, normal, difícil), **B** muda
  a cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce entre os cartões, **M** confirma.
  A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem o cursor, fogo
  confirma.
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
| CG6 colorida (noite azul, casa verde, telhado e destaques vermelhos, texto amarelo) | `heat-loss-calculation.wav/.cas` | `heat-loss-calculation-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `heat-loss-calculation-mono.wav/.cas` | `heat-loss-calculation-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `heat-loss-calculation-sg6.wav/.cas` | `heat-loss-calculation-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2B9E, CG6-BASIC
$2D7C, RG6 $2BAE, RG6-BASIC $2D8C, SG6 $2D84,
SG6-BASIC $2F62.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um cartão ou
da casa pode tingir a casa vizinha).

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
inerte no teclado, cursor nas quatro direções,
cartão errado custando vida, piloto que calcula
W = área x U x DT dos dados mostrados e confirma
o cartão certo até cumprir a cota de 8 e vencer,
relógio apertando na metade da cota, ficar
parado até o relógio zerar as vidas no difícil,
pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 73/73, RG6 74/74
(checagem extra de preto sobre branco), SG6
73/73. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/heat-loss-calculation.c` — fonte C
  original (z88dk +mc1000), modo de jogo, IRQ
  própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
