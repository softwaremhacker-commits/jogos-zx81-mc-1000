# Dress Designer — ZX 81 para MC-1000 (sequência 218)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Three Spinning Women**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm (KHM 14), sem jogo ZX81 localizado com
esse nome.

Substituto: **Dress Designer**, de Grant e Claire
Ritchie (Dalkeith, Midlothian), type-in para o
ZX81 de 16K em *Sinclair Programs*, outubro de
1984, pp. 39–40 (seção ZX-81). Pela descrição da
revista, o jogador segura espiões, engana guardas
e desenha roupas deslumbrantes; o local é
desconhecido e é preciso explorar: dá para trocar
modas, entrar numa sala, costurar vestidos ao
achar uma máquina de costura ou roubar desenhos
ao achar um cavalete; se um guarda sai da sala
para se admirar, dá para entrar e achar uma moda;
no fim aparecem o poder da agulha, o número de
desenhos e de modas coletadas, os espiões mortos
e o placar; há ainda o ghoul (fantasma) mau. O
slug `dress-designer` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista+edição+página); a pasta reservada
`the-three-spinning-women/` foi renomeada para
`dress-designer/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a exploração vira um ateliê
contínuo por vestido. Cada vestido é uma sala de
16×9 casas com manequins, 6 rolos de tecido (+50
cada), um cavalete com o molde para roubar (+100),
4 montinhos de alfinetes e a máquina de costura
na borda direita (+200 e bônus do tempo restante,
até 50, ao costurar com o molde). Dois espiões
perseguem a estilista (do segundo vestido em
diante, três — o terceiro é o ghoul); encostar num
espião, ou deixar o tempo acabar (90/75/60
segundos conforme o nível), custa uma vida (3 no
total) e o vestido recomeça. Pisar nos alfinetes
desconta 50 pontos e acelera os espiões por 5
segundos. Sem o molde, a máquina não costura.

- Cota de 3 ou 5 vestidos; bônus de 100 por vida
  restante e 25 por carga de agulha que sobrar.
- Título: **A** muda o nível (ritmo dos espiões:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move a estilista, **M** usa
  o poder da agulha — atordoa por 3 segundos os
  espiões a até 2 casas (3 cargas, +1 a cada
  vestido, teto de 3). A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direção move, fogo usa a agulha.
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
| CG6 colorida (chão do ateliê azul, tecidos e textos amarelos, espiões e manequins verdes, estilista, máquina e alfinetes vermelhos) | `dress-designer.wav/.cas` | `dress-designer-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dress-designer-mono.wav/.cas` | `dress-designer-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; tecidos amarelos, manequins verdes, alfinetes vermelhos pela cor por byte) | `dress-designer-sg6.wav/.cas` | `dress-designer-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $361C, CG6-BASIC $37FA, RG6
$3657, RG6-BASIC $3835, SG6 $3365, SG6-BASIC
$3543.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a estilista pode
tingir-se da cor do tecido ou do manequim vizinho).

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
cima, agulha com M, piloto que pega os 6 tecidos
e o molde fugindo dos espiões e dos alfinetes
(Dijkstra na grade) e costura na máquina até
cumprir a cota de 3 vestidos e vencer, espião
pegando a estilista parada até zerar as vidas no
difícil, pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 64/64, RG6 65/65
(checagem extra de preto sobre branco), SG6
64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/dress-designer.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
