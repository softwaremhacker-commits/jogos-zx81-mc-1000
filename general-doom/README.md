# General Doom — ZX 81 para MC-1000 (sequência 218)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Sweetheart Roland**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **General Doom**, de Jonathan Huffer
(Walsall, West Midlands), type-in para o ZX81 de
16K em *Sinclair Programs*, janeiro de 1984, p. 52
(seção ZX-81). Pela descrição da revista, o
perverso General Doom capturou a Princesa Leya e
a missão é achá-la e levá-la em segurança à sua
nave; os comandos do original são T (pegar), D
(largar), Q (sair), P (apertar), S (atirar), H
(bater), R (correr) e M (mover, com F/B/S —
frente/trás/lado); só se atira com blaster e
munição, e só se carregam três coisas por vez,
incluindo a princesa. O slug `general-doom`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante sem hífen e a fonte revista + edição +
página); a pasta reservada `sweetheart-roland/`
foi renomeada para `general-doom/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a aventura de comandos vira
um resgate contínuo por cruzador. Cada cruzador é
uma sala de 16×9 casas com pilares, o blaster
(+25), 2 pacotes de munição (+25 cada, +3 tiros
por pacote), 4 tesouros, a Princesa Leya (+50),
4 placas de sensor e a nave na borda direita
(+200 e bônus do tempo restante, até 50, ao sair
com a princesa). Como no original, só se carregam
**3 coisas por vez** (blaster, munição, princesa
e tesouro contam uma mão cada; com as mãos
cheias, o item fica no chão) e só se atira com
blaster e munição: o tiro vaporiza o guarda mais
perto, a até 4 casas (+150); sem blaster ou sem
munição, o mesmo botão é um soco que atordoa por
3 segundos o guarda vizinho. O tesouro só vale
entregue na nave (+100 cada) e ocupa uma mão até
lá — entregar não encerra o cruzador, sair com a
princesa sim (tesouro na mão também é entregue).
Dois guardas perseguem o herói (do segundo
cruzador em diante, três — o terceiro é o robô de
ataque); encostar num guarda, ou deixar o tempo
acabar (90/75/60 segundos conforme o nível),
custa uma vida (3 no total) e o cruzador
recomeça, sem blaster, munição, tesouro nem
princesa. Pisar no sensor desconta 50 pontos e
acelera os guardas por 5 segundos. Sem a
princesa (e sem tesouro para entregar), a nave
não parte.

- Cota de 3 ou 5 resgates; bônus de 100 por vida
  restante e 10 por tiro de munição que sobrar.
- Título: **A** muda o nível (ritmo dos guardas:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move o herói, **M** atira
  (ou dá o soco). A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direção move, fogo atira/soco.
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
| CG6 colorida (piso do cruzador azul, tesouros e textos amarelos, guardas e pilares verdes, herói, nave e sensor vermelhos) | `general-doom.wav/.cas` | `general-doom-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `general-doom-mono.wav/.cas` | `general-doom-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; tesouros amarelos, pilares verdes, sensor vermelho pela cor por byte) | `general-doom-sg6.wav/.cas` | `general-doom-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $392A, CG6-BASIC $3B08, RG6
$395D, RG6-BASIC $3B3B, SG6 $375E, SG6-BASIC
$393C.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o herói pode tingir-se
da cor do tesouro ou do pilar vizinho).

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
inerte no teclado, mover para a direita e para
cima, soco com M sem blaster, piloto que pega o
blaster, a munição e um tesouro, entrega o
tesouro na nave, pega a princesa e foge para a
nave atirando nos guardas (Dijkstra na grade) até
cumprir a cota de 3 resgates e vencer, guarda
pegando o herói parado até zerar as vidas no
difícil, pausa/recomeçar/título, cota 5 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 65/65,
RG6 66/66 (checagem extra de preto sobre branco),
SG6 65/65. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/general-doom.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
