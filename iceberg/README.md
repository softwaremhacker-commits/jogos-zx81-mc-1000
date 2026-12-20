# Iceberg — ZX 81 para MC-1000 (sequência 192)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Queen
Bee**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Iceberg**, type-in para o ZX81 em
*Computer Battlegames*, de Daniel Isaaman e Jenny
Tyler (Usborne, 1982), p. 24. No livro, a listagem
principal de cada programa é a do ZX81. O slug
`iceberg` estava livre no catálogo, no repositório e
nas sequências (conferido antes de fixar); a pasta
reservada `the-queen-bee/` foi renomeada para
`iceberg/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública do programa, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Seu navio (Y) está avariado e sem armas, voltando
por um mar de 8×8 cheio de icebergs. Um navio
inimigo (Z) persegue você pela rota mais direta —
ele anda também na diagonal — mas não enxerga os
icebergs. Sua chance é atraí-lo para cima de um
iceberg: ele afunda, você não.

A cada turno você anda 1 casa (norte, sul, leste ou
oeste) ou espera; depois o inimigo anda 1 casa na
sua direção. Tocar um iceberg afunda você, e ficar
em qualquer uma das 8 casas ao redor do inimigo é
captura: perde uma vida (3 no total). Afundar o
inimigo vale +200 e cada turno sobrevivido, +10.

- Cota de 3 ou 5 inimigos afundados; bônus de 100
  por vida restante e 5 por combustível que sobrar.
- Título: **A** muda o nível (fácil: 9 icebergs,
  combustível 45 e o inimigo só anda em turno sim,
  turno não; normal: 7 icebergs e combustível 40;
  difícil: 5 icebergs e combustível 35), **B** muda
  a cota (3/5), **H** mostra a ajuda.
- Teclado: **O/P** anda para os lados, **A/Z** sobe
  e desce, **M** espera um turno. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções andam, fogo espera.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

Adaptações declaradas: no original as posições são
sorteadas; aqui você parte do canto inferior
esquerdo e o inimigo do alto, à direita, longe; os
icebergs são sorteados fora da diagonal inicial, com
pelo menos quatro no centro do mar, para sempre
haver atração possível. Esperar um turno, o
combustível por rodada (acabou, perde uma vida), a
cota, as 3 vidas, os pontos e os níveis são acréscimos
desta conversão.

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (mar azul/verde em xadrez, icebergs amarelos, seu navio vermelho de vela amarela, inimigo verde de bandeira vermelha) | `iceberg.wav/.cas` | `iceberg-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `iceberg-mono.wav/.cas` | `iceberg-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `iceberg-sg6.wav/.cas` | `iceberg-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BF3, CG6-BASIC $2DD1, RG6
$2C84, RG6-BASIC $2E62, SG6 $2C4E, SG6-BASIC $2E2C.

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
teclado, movimentos nas quatro direções com o
inimigo perseguindo, piloto BFS que planeja os
passos e atrai o inimigo para um iceberg até fechar
a cota de 3, derrota por captura gastando as 3 vidas
(no fácil, onde o inimigo lento deixa encostar nele),
pausa/recomeçar/título, cota 5 e joystick (inclusive
o "baixo" em Q andando o navio e o piloto afundando
um inimigo pelo joystick). Tudo verde: CG6 77/77,
RG6 78/78 (checagem extra de preto sobre branco),
SG6 77/77. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/iceberg.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
