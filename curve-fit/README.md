# Curve Fit — ZX 81 para MC-1000 (sequência 214)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Ear
of Corn**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Curve Fit**, de I. C. Kemp, type-in
para o ZX81 16K em *Sinclair Programs*, maio de
1983, p. 53 (seção ZX-81 da revista; consta também
na Sinclair Library como ZX81 16K). O utilitário
original ajustava um polinômio a pontos de dados
por mínimos quadrados; aqui ele vira jogo. O slug
`curve-fit` estava livre no catálogo, no repositório
e nas sequências (conferido antes de fixar,
incluindo variantes com e sem hífen;
`plotting-sine-curves` é outro título); a pasta
reservada `the-ear-of-corn/` foi renomeada para
`curve-fit/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

O gráfico mostra 13 pontos de medição (amarelos na
CG6) que seguem uma parábola escondida, com ruído.
Você ajusta os coeficientes da curva
`v = C + B*x/4 + A*x*x/16` — **A** curvatura
(-3 a 3), **B** inclinação (-5 a 5) e **C** altura
(0 a 8) — e confirma. O erro é a soma das
distâncias verticais da curva aos 13 pontos:
confirmar com erro até a meta do nível (fácil 16,
normal 12, difícil 9) ajusta a curva e vale
100 - 4 por ponto de erro + o tempo que sobrar
(mínimo 30); confirmar fora da meta mostra o erro
e custa 3 segundos. O ruído é sorteado de modo que
a parábola verdadeira sempre fique abaixo da meta,
então toda curva é possível. Tempo por curva:
60/45/35 s por nível; tempo esgotado custa uma
vida (3 no total) e sorteia outros pontos.

- Cota de 6 ou 10 curvas ajustadas; bônus de 100
  por vida restante.
- Título: **A** muda o nível (tempo por curva e
  meta de erro: fácil 60 s/meta 16, normal
  45 s/meta 12, difícil 35 s/meta 9), **B** muda a
  cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** escolhe o coeficiente (A, B ou
  C, mostrado como SEL no placar), **A/Z** ajusta o
  coeficiente escolhido, **M** confirma o ajuste. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita escolhe o
  coeficiente, cima/baixo ajusta, fogo confirma.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (papel verde, pontos e eixos amarelos, curva azul, acerto vermelho) | `curve-fit.wav/.cas` | `curve-fit-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `curve-fit-mono.wav/.cas` | `curve-fit-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; pontos amarelos, curva e eixos azuis) | `curve-fit-sg6.wav/.cas` | `curve-fit-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BAA, CG6-BASIC $2D88, RG6
$2BAB, RG6-BASIC $2D89, SG6 $2C94, SG6-BASIC
$2E72.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos e a
cor é por byte.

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
teclado, escolher e ajustar coeficientes, confirmar
fora da meta custando tempo, piloto que lê os pontos
da memória, busca os coeficientes de menor erro e
digita o ajuste pelas teclas até vencer a cota de 6
curvas, tempo esgotado tirando vida até zerar as
vidas no difícil, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota completa
pelo joystick). Tudo verde: CG6 71/71, RG6 72/72
(checagem extra de preto sobre branco), SG6 71/71.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/curve-fit.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
