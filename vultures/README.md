# Vultures — ZX 81 para MC-1000 (sequência 221)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Gold-Children**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Vultures**, de S Lancaster
(Newcastle-under-Lyme), type-in para o ZX81 16K em
*Sinclair Programs*, maio de 1984, p. 59.
Pela descrição da revista, o jogador corre pelo
rodapé da tela até o ninho, rouba um ovo com os
urubus descendo sobre ele, volta à posição de
partida e repete o procedimento; volta mais
rápida vale mais pontos (teclas 5 e 8 no
original). O slug `vultures` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante
sem hífen e a fonte revista + edição + página);
a pasta reservada `the-gold-children/` foi
renomeada para `vultures/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o ladrão de ovos corre na
fileira do chão de um campo de 16×9 casas, da
tenda na borda esquerda até o ninho na borda
direita, pega o ovo e o entrega de volta na tenda
— cada ovo vale +100 e bônus de rapidez da viagem
(até 50), como no original. Os urubus (3/4/5
conforme o nível) descem derivando para a coluna
do ladrão e, ao chegar ao chão, voltam ao topo;
encostar num urubu ou deixar o tempo da viagem
acabar (50/40/30 segundos conforme o nível)
custa uma vida (3 no total) e a viagem recomeça.
O grito (3 cargas no início, +1 por ovo entregue)
espanta os urubus próximos de volta ao topo
(+10 cada); pedras no chão (3 por viagem) valem
+25 e recarregam um grito; cactos acima do chão
bloqueiam a passagem de quem sobe para desviar.

- Cota de 6 ou 10 ovos entregues; bônus de 100
  por vida restante e 10 por carga de grito que
  sobrar.
- Título: **A** muda o nível (quantidade e
  velocidade dos urubus e tempo da viagem: fácil,
  normal, difícil), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** grita. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o ladrão, fogo grita.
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
| CG6 colorida (céu azul, chão e textos amarelos, ladrão e ninho vermelhos, urubus e cactos verdes) | `vultures.wav/.cas` | `vultures-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `vultures-mono.wav/.cas` | `vultures-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; chão amarelo, urubus e cactos verdes e ninho vermelho pela cor por byte) | `vultures-sg6.wav/.cas` | `vultures-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3057, CG6-BASIC $3235, RG6
$3051, RG6-BASIC $322F, SG6 $2F8A, SG6-BASIC
$3168.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a tenda e o ninho podem
tingir a casa vizinha do chão).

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
inerte no teclado, mover o ladrão nas quatro
direções, grito com M, piloto que corre ao ninho,
rouba os ovos e os entrega na tenda (gritando se
um urubu desce perto) até cumprir a cota de 6
ovos e vencer, tempo curto e 5 urubus no difícil,
urubu pegando o ladrão parado até zerar as vidas,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 69/69, RG6 70/70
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

- `src/vultures.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
