# Werewolf Lair — ZX 81 para MC-1000 (sequência 217)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Wolf and the Fox**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Werewolf Lair**, de Neil Stevens
(Shoreham-by-Sea, Sussex), type-in para o ZX81
de 16K em *Sinclair Programs*, outubro de 1983,
p. 48 (seção ZX-81). Pela descrição da revista,
o jogador está preso no labirinto que é o covil
do lobisomem e o lobisomem vem no seu rastro;
é preciso evitá-lo o máximo possível e pegar
todo o tesouro que ele larga; escondido na
porta marcada "E", o lobisomem não consegue
farejar o jogador. O slug `werewolf-lair`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
variantes de grafia e a fonte revista+edição+
página; outro candidato, Sharp Shooter, já tinha
sido reservado por outro conversor da mesma
sequência e foi evitado); a pasta reservada
`the-wolf-and-the-fox/` foi renomeada para
`werewolf-lair/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptações declaradas: labirinto próprio de
16×9 casas com paredes de pedra e a porta E no
centro; o caçador começa no canto inferior
esquerdo e o lobisomem no superior direito. O
lobisomem persegue pelo caminho mais curto e
larga um saco de ouro a cada 6 passos (teto de
5 sacos no chão, além dos 3 iniciais). Cada
saco vale +50. Na porta E o caçador fica
escondido: o lobisomem vagueia sem farejá-lo e
não entra na porta. Ser pego ou deixar o tempo
acabar (120/90/60 segundos conforme o nível)
custa uma vida (3 no total) e a rodada recomeça
dos cantos, mantendo os ouros já pegos. O
lobisomem acelera um pouco a cada 3 ouros.

- Cota de 6 ou 10 ouros; bônus de 100 por vida
  restante, 25 por carga de alho que sobrar e
  até 60 do tempo restante.
- Título: **A** muda o nível (ritmo do
  lobisomem e tempo: fácil, normal, difícil),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O**/**P** esquerda/direita, **A**
  sobe, **Z** desce, **M** joga o alho —
  atordoa o lobisomem por 3 segundos (3 cargas,
  +1 a cada 3 ouros, teto de 3). A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções andam, fogo joga o alho.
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
| CG6 colorida (covil azul-noite, paredes verdes, textos e ouro amarelos, lobisomem vermelho) | `werewolf-lair.wav/.cas` | `werewolf-lair-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `werewolf-lair-mono.wav/.cas` | `werewolf-lair-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; paredes verdes, ouro e porta E amarelos, lobisomem vermelho pela cor por byte) | `werewolf-lair-sg6.wav/.cas` | `werewolf-lair-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis builds;
ver `./build.sh`): CG6 $2F5B, CG6-BASIC $3139,
RG6 $2F7D, RG6-BASIC $315B, SG6 $2E98, SG6-BASIC
$3076.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o caçador pode
tingir-se da cor da parede ou do ouro vizinho).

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
inerte no teclado, andar nas quatro direções,
alho com M atordoando o lobisomem, piloto que
pega o ouro que o lobo larga fugindo dele
(Dijkstra no labirinto, escondendo-se na porta E
quando não há ouro) até cumprir a cota de 6
ouros e vencer, lobisomem pegando até zerar as
vidas no difícil, pausa/recomeçar/título, cota
10 e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 66/66,
RG6 67/67 (checagem extra de preto sobre
branco), SG6 66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/werewolf-lair.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
