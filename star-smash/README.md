# Star Smash — ZX 81 para MC-1000 (sequência 223)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Ant and the Grasshopper**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com esse
nome.

Substituto: **Star Smash**, de Adam Hobden, type-in
para o ZX81 de 1K em *Sinclair Programs*,
julho/agosto de 1982, p. 10. Pela descrição da
revista, é parecido com os jogos de slalom, mas o
objetivo não é desviar dos obstáculos que vêm ao
encontro e sim acertar o maior número possível; a
nave anda de lado com as teclas 5 e 8 e, passado um
tempo, sai o placar. O slug `star-smash` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante sem
hífen e a fonte revista + edição + página); a pasta
reservada `the-ant-and-the-grasshopper/` foi
renomeada para `star-smash/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a nave desliza na base e
esmaga as estrelas que descem ao encontro dela:
estrela vale 20, a dourada (cada 5º objeto) vale 50
e a que passa conta como perdida. Cada 7º objeto é
um meteoro: bater nele custa uma vida (3 no total),
desviar vale 10. **M**/fogo dá impulso (nave mais
rápida por 3 segundos, recarga de 5).

- Cota de 20 ou 35 estrelas esmagadas antes de o
  tempo acabar (90/70/50 segundos conforme o
  nível); bônus de 100 por vida restante e 5 por
  segundo que sobrar.
- Título: **A** muda o nível (velocidade de
  descida, ritmo de nascimento e tempo: fácil,
  normal, difícil), **B** muda a cota (20/35),
  **H** mostra a ajuda.
- Teclado: **O/P** anda de lado, **M** dá impulso.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1) e A/Z também não fazem nada, como no
  original só havia esquerda/direita.
- Joystick 1: esquerda/direita anda, fogo dá
  impulso.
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
| CG6 colorida (céu azul, estrelas amarelas, nave e dourada vermelhas, meteoros e chão verdes, textos amarelos) | `star-smash.wav/.cas` | `star-smash-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-smash-mono.wav/.cas` | `star-smash-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; estrelas amarelas e dourada vermelha sobre preto, chão verde pela cor por byte) | `star-smash-sg6.wav/.cas` | `star-smash-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C84, CG6-BASIC $2E62, RG6
$2C98, RG6-BASIC $2E76, SG6 $2B35, SG6-BASIC
$2D13.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a nave e as estrelas
podem tingir a casa vizinha).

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
três versões: opções de nível/cota, ajuda, Q e
A/Z inertes no teclado, andar com O/P, impulso
com M, piloto que segue a estrela mais baixa,
desvia de meteoro e esmaga até cumprir a cota de
20 e vencer, tempo esgotando no difícil até a
derrota, pausa/recomeçar/título, cota 35 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 64/64,
RG6 65/65 (checagem extra de preto sobre branco),
SG6 64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/star-smash.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
