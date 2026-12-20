# Channel Crossing — ZX 81 para MC-1000 (sequência 206)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Star
Money**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Channel Crossing**, de Bjoern Wolter e
Henrik Wolter, type-in para o ZX81 em *Sinclair
Programs*, setembro/outubro de 1982, p. 26 (seção
ZX-81 da revista; The Type Fantastic também o
registra com autores, edição e página). O slug
`channel-crossing` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-star-money/` foi renomeada para
`channel-crossing/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(atravessar o canal), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o nadador na margem de baixo e precisa cruzar
o canal até a margem de cima, fugindo dos barcos das
8 faixas de água (2 barcos por faixa, sentidos
alternados). O jogo é por turnos: cada passo seu — ou
cada espera — avança os barcos um tanto; se ficar
parado demais, eles andam do mesmo jeito. Barco que
atropela custa uma vida (3 no total). Chegar à outra
margem vale +100 e recomeça a travessia; a boia
salva-vidas vale +25 e +5 segundos. O tempo total
corre sem parar e zerar também custa vida.

- Cota de 4 ou 8 travessias; bônus de 100 por vida
  restante e 2 por segundo que sobrar.
- Título: **A** muda o nível (ritmo dos barcos e
  tempo total: fácil/normal/difícil), **B** muda a
  cota (4/8), **H** mostra a ajuda.
- Teclado: **O/P** nada para os lados, **A/Z** sobe e
  desce, **M** espera um turno. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções nadam, fogo espera um turno.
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
| CG6 colorida (água azul, barcos vermelhos, margens verdes com bandeiras) | `channel-crossing.wav/.cas` | `channel-crossing-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `channel-crossing-mono.wav/.cas` | `channel-crossing-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, cor única por célula) | `channel-crossing-sg6.wav/.cas` | `channel-crossing-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BF9, CG6-BASIC $2DD7, RG6
$2C1E, RG6-BASIC $2DFC, SG6 $2ACF, SG6-BASIC $2CAD.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e
cada célula usa uma cor só (na SG6 a cor é por byte
e acento de outra cor recolore o byte todo).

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
teclado, nadador nas margens nas quatro direções,
espera avançando os barcos, piloto BFS que simula os
barcos por turno e atravessa até fechar a cota de 4
sem perder vida, barco atropelando até zerar as vidas
no difícil (cota 8), pausa/recomeçar/título, cota 8 e
joystick (inclusive o "baixo" em Q e uma travessia
inteira no joystick). Tudo verde: CG6 72/72, RG6
73/73 (checagem extra de preto sobre branco), SG6
72/72. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke e
foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/channel-crossing.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
