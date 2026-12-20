# Planet Destroyer — ZX 81 para MC-1000 (sequência 222)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Frederick and Catherine**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto dos Grimm, sem jogo ZX81 localizado com
esse nome.

Substituto: **Planet Destroyer**, de P Sansom
(Wisbech, Cambridgeshire), type-in para o ZX81
16K em *Sinclair Programs*, maio de 1985 (página
não localizada no texto digitalizado). Pela
descrição da revista, o engenheiro de demolição
da rodovia espacial deve explodir o planeta
abaixo, pilotando a nave por três níveis contra
os defensores da Federação; dirigir a nave,
atirar e dirigir os mísseis sem bater nas
paredes, com medidor de tempo do nível. O slug
`planet-destroyer` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição); a pasta reservada
`frederick-and-catherine/` foi renomeada para
`planet-destroyer/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a nave voa num campo de
16×9 casas, da plataforma na borda esquerda até
o planeta na borda direita, que precisa de 2
impactos de míssil para cair — cada impacto vale
+50, o planeta destruído vale +100 e bônus de
rapidez (até 50). O míssil voa para a direita e
pode ser dirigido com sobe/desce durante o voo,
como no original; asteroide no caminho é
destruído (+10) e bloqueia a nave. Os defensores
da Federação (3/4/5 conforme o nível) perseguem
a nave; derrubar um vale +50 e ele demora a
voltar. Encostar num defensor gasta uma carga de
escudo (3 no início, +1 por planeta e por estrela
de energia, que vale +25); sem escudo, ou com o
tempo do planeta esgotado (50/40/30 segundos
conforme o nível), custa uma vida (3 no total) e
o planeta recomeça.

- Cota de 3 ou 5 planetas destruídos; bônus de
  100 por vida restante e 10 por carga de escudo
  que sobrar.
- Título: **A** muda o nível (quantidade e
  velocidade dos defensores e tempo do planeta:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce (com o míssil em voo, A/Z dirigem o
  míssil), **M** atira. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem a nave (e dirigem o
  míssil em voo), fogo atira.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (espaço azul, textos e estrelas amarelos, nave e defensores vermelhos, planeta e asteroides verdes) | `planet-destroyer.wav/.cas` | `planet-destroyer-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `planet-destroyer-mono.wav/.cas` | `planet-destroyer-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; planeta verde e núcleo vermelho pela cor por byte) | `planet-destroyer-sg6.wav/.cas` | `planet-destroyer-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $32B2, CG6-BASIC $3490, RG6
$32D5, RG6-BASIC $34B3, SG6 $31FD, SG6-BASIC
$33DB.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o planeta pode tingir
a casa vizinha).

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
inerte no teclado, mover a nave nas quatro
direções, tiro com M, piloto que alinha numa
fileira livre do planeta e atira (derrubando os
defensores que interceptam) até cumprir a cota
de 3 planetas e vencer, tempo curto e 5
defensores no difícil, defensor pegando a nave
parada (escudo segura os primeiros impactos) até
zerar as vidas, pausa/recomeçar/título, cota 5 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 69/69,
RG6 70/70 (checagem extra de preto sobre branco),
SG6 69/69. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/planet-destroyer.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
