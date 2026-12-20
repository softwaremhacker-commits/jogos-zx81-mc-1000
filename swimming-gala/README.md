# Swimming Gala — ZX 81 para MC-1000 (sequência 222)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Story of the Youth Who Went Forth to Learn
What Fear Was**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Swimming Gala**, de Graham Turpin
(12 anos, de Tonbridge, Kent), type-in para o
ZX81 16K em *Sinclair Programs*, julho de 1984,
p. 39. Pela descrição da revista, o jogador
aposta num dos sete nadadores, que nadam um
comprimento da piscina; terminada a prova, o
vencedor é mostrado de pé no pódio. O slug
`swimming-gala` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição + página); a pasta reservada
`the-youth-who-learned-fear/` foi renomeada para
`swimming-gala/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a aposta vira controle direto
do nadador numa piscina de 16×9 casas com raias.
Nade do bloco de partida, na borda esquerda, até
a parede da direita, faça a virada e volte ao
bloco para fechar a volta — cada volta vale +100
e bônus de rapidez (até 50). Os rivais (3/4/5
conforme o nível) cruzam as raias derivando para
a coluna do nadador e, ao chegar à raia de baixo,
voltam ao topo; encostar num rival ou deixar o
tempo da volta acabar (50/40/30 segundos conforme
o nível) custa uma vida (3 no total) e a volta
recomeça. O impulso (3 cargas no início, +1 por
volta fechada) afasta os rivais próximos de volta
ao topo (+10 cada); garrafas de energia na raia
de baixo (3 por volta) valem +25 e recarregam um
impulso; boias na raia acima bloqueiam a passagem
de quem sobe para desviar.

- Cota de 6 ou 10 voltas fechadas; bônus de 100
  por vida restante e 10 por carga de impulso que
  sobrar.
- Título: **A** muda o nível (quantidade e
  velocidade dos rivais e tempo da volta: fácil,
  normal, difícil), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** impulso. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o nadador, fogo usa
  o impulso.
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
| CG6 colorida (água azul, textos e raias amarelos, nadador e boias vermelhos, rivais verdes) | `swimming-gala.wav/.cas` | `swimming-gala-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `swimming-gala-mono.wav/.cas` | `swimming-gala-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; rivais verdes e boias vermelhas pela cor por byte) | `swimming-gala-sg6.wav/.cas` | `swimming-gala-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FED, CG6-BASIC $31CB, RG6
$3016, RG6-BASIC $31F4, SG6 $2F52, SG6-BASIC
$3130.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o bloco de partida e a
parede podem tingir a casa vizinha da raia).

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
inerte no teclado, mover o nadador nas quatro
direções, impulso com M, piloto que nada até a
parede, faz a virada e volta ao bloco (usando o
impulso se um rival cruza perto) até cumprir a
cota de 6 voltas e vencer, tempo curto e 5 rivais
no difícil, rival batendo no nadador parado até
zerar as vidas, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota completa
pelo joystick). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6
69/69. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/swimming-gala.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
