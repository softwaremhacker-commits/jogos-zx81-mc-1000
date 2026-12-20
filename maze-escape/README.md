# Maze Escape — ZX 81 para MC-1000 (sequência 209)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Hut
in the Forest**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 169), sem jogo ZX81 localizado com esse
nome.

Substituto: **Maze Escape**, de Tomas Whitlock,
type-in para o ZX81 16K em *Sinclair Programs*,
agosto de 1983, p. 19 (seção ZX-81 da revista;
também citado como Maze Monsters). A descrição
pública da revista: um labirinto do qual só uma
pequena área se vê de cada vez; procurando a saída,
dá para ganhar pontos matando monstros e pegando
tesouros. O slug `maze-escape` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`the-hut-in-the-forest/` foi renomeada para
`maze-escape/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O labirinto (23x15) é maior que a vista (12x8) e a
névoa esconde tudo além do raio do nível — só se vê
perto do herói. Ache a porta da saída no canto
inferior direito, pegando tesouros (50 pontos) e
matando monstros com a espada (100 pontos, só com o
monstro ao lado). A saída vale 100 mais o tempo
restante. Monstro que pega o herói, ou o tempo
zerado, custa uma vida (3 no total) e volta ao
início do mesmo labirinto com o tempo renovado.
São 3 traçados próprios em rodízio, com tesouros e
monstros sorteados a cada labirinto; os monstros
vagueiam e farejam o herói de perto.

- Cota de 3 ou 6 saídas; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (raio da vista,
  monstros e tempo: fácil raio 5/2 monstros/120s,
  normal 4/3/90s, difícil 3/5/60s; o ritmo dos
  monstros também aperta), **B** muda a cota (3/6),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** é a espada. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1). Encostar
  no monstro não mata: ataque com **M** ao lado dele.
- Joystick 1: direções movem, fogo é a espada.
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
| CG6 colorida (chão verde, muro azul, herói e tesouro amarelos, monstro e saída vermelhos) | `maze-escape.wav/.cas` | `maze-escape-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maze-escape-mono.wav/.cas` | `maze-escape-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, fundo preto e ponto colorido por casa) | `maze-escape-sg6.wav/.cas` | `maze-escape-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3832, CG6-BASIC $3A10, RG6
$3855, RG6-BASIC $3A33, SG6 $3AA5, SG6-BASIC $3C83.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. Como
a cor na SG6 é por byte, cada casa é um ponto
colorido sobre fundo preto, para a cor não vazar
para a casa vizinha.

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
teclado, muro barrando, piloto BFS que anda pelo
labirinto, pega tesouro, caça e mata monstro com a
espada, acha as saídas até fechar a cota de 3,
derrota no difícil até zerar as vidas,
pausa/recomeçar/título, cota 6 e joystick
(inclusive o "baixo" em Q movendo o herói e a saída
achada pelo joystick). Tudo verde: CG6 75/75, RG6
76/76 (checagem extra de preto sobre branco), SG6
75/75. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (a névoa
deixa só o raio ao redor do herói visível; na SG6 a
casa é ponto sobre fundo preto pela cor por byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/maze-escape.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
