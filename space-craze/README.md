# Space Craze — ZX 81 para MC-1000 (sequência 211)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Old
Woman in the Wood**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 123), sem jogo ZX81 localizado com esse
nome.

Substituto: **Space Craze**, de P Roberts, type-in
para o ZX81 1K em *Sinclair Programs*, agosto de
1983, p. 32 (seção ZX-81 da revista; o índice grafa
"SPACE GRAZE", mas o texto da página diz Space
Craze). A descrição pública da revista: a nave fica
no rodapé da tela com uma horda de formas escuras
acima, correndo de um lado para o outro e atirando
nelas; o jogo acaba ao atirar num espaço vazio ou
ao acabar o tempo. O slug `space-craze` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar, com variantes de hífen e
fragmentos do título); a pasta reservada
`the-old-woman-in-the-wood/` foi renomeada para
`space-craze/`. Applejack não foi usado: já foi
convertido na sequência 162 como `apple-jack/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A nave anda pelo rodapé sob uma horda de 16 formas
em 4 fileiras que deriva de um lado para o outro e
desce a cada três viradas. O tiro é um raio
instantâneo na coluna da nave e acerta a forma mais
baixa daquela coluna (10 a 25 pontos, mais alto vale
mais). Tiro no vazio, tempo da onda zerado ou a
horda pousando tiram uma vida (3 no total, em vez do
fim imediato do original) e a horda volta ao topo.
Limpar a onda vale +100 mais o tempo que sobrar e a
onda seguinte deriva um pouco mais rápido.

- Cota de 16 ou 32 formas destruídas (1 ou 2 ondas);
  bônus de 100 por vida restante e 5 por segundo que
  sobrar ao fechar a cota.
- Título: **A** muda o nível (deriva da horda e tempo
  por onda: fácil 75 s, normal 50 s, difícil 35 s),
  **B** muda a cota (16/32), **H** mostra a ajuda.
- Teclado: **O/P** move a nave, **M** atira. A tecla
  **Q** é inerte no teclado (é o "baixo" do joystick
  1).
- Joystick 1: esquerda/direita movem, fogo atira.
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
| CG6 colorida (céu azul, nave amarela, formas vermelhas) | `space-craze.wav/.cas` | `space-craze-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-craze-mono.wav/.cas` | `space-craze-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `space-craze-sg6.wav/.cas` | `space-craze-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2A55, CG6-BASIC $2C33, RG6
$2A97, RG6-BASIC $2C75, SG6 $2AA5, SG6-BASIC
$2C83.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então as formas aparecem em
vermelho/verde sobre o fundo preto.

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
teclado, mover a nave para os lados, piloto que
alinha sob uma forma viva e atira até fechar a cota
de 16 sem perder vida, tiro no vazio tirando vida
até zerar as vidas no difícil, pausa/recomeçar/
título, cota 32 e joystick (inclusive o "baixo" em Q
e acerto pelo joystick). Tudo verde: CG6 69/69, RG6
70/70 (checagem extra de preto sobre branco), SG6
69/69. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/space-craze.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
