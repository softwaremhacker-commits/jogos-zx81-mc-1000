# Snail Trail — ZX 81 para MC-1000 (sequência 216)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Gnome**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é o conto dos Grimm, sem
jogo ZX81 localizado com esse nome.

Substituto: **Snail Trail**, de William Hoyland
(Surbiton, Surrey), type-in para o ZX81 de 16K em
*Sinclair Programs*, novembro de 1983, p. 47
(seção ZX-81). Pela descrição da revista, é um
jogo para dois jogadores: o caracol do jogador um
atravessa a tela da esquerda para a direita (as
teclas Q e A movem para cima e para baixo) e o do
jogador dois da direita para a esquerda (O e L);
ambos devem evitar as bolinhas de lesmicida e o
rastro gosmento do outro. O slug `snail-trail`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar; distinto do
Supa Snail, de *Sinclair Programs* de abril de
1984, já convertido); a pasta reservada
`the-gnome/` foi renomeada para `snail-trail/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: um jogador contra o caracol
rival da CPU (o original é para dois jogadores no
mesmo teclado). O jardim tem 16×9 casas com 20
bolinhas de lesmicida. Os dois caracóis avançam
sozinhos um em direção ao outro — o seu da
esquerda para a direita, o rival da direita para a
esquerda, desviando do lesmicida e do seu rastro
— e você só desvia o seu para cima e para baixo,
deixando um rastro de baba pelo caminho. Encostar
no lesmicida, no rastro do rival ou no próprio
rival, ou deixar o rival atravessar primeiro,
custa uma vida (3 no total) e a rodada recomeça.
Chegar à faixa da direita fecha a travessia (+100
e bônus do tempo restante, até 30). O rival acelera
um pouco a cada travessia sua. O tempo de cada
rodada é de 90/75/60 segundos conforme o nível.

- Cota de 3 ou 5 travessias; bônus de 100 por
  vida restante e 25 por carga de baba que sobrar.
- Título: **A** muda o nível (ritmo dos caracóis:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **A** sobe, **Z** desce, **M** usa a
  baba — dissolve o lesmicida logo à frente (+10)
  ou, sem lesmicida à frente, vira concha-escudo
  por 3 segundos (3 cargas, +1 a cada travessia,
  teto de 3). A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: cima/baixo desvia, fogo usa a baba.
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
| CG6 colorida (jardim verde, lesmicida e rival azuis, textos e rastro amarelos, caracol de concha vermelha) | `snail-trail.wav/.cas` | `snail-trail-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `snail-trail-mono.wav/.cas` | `snail-trail-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; rastro do jogador vermelho, do rival azul, lesmicida amarelo pela cor por byte) | `snail-trail-sg6.wav/.cas` | `snail-trail-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F79, CG6-BASIC $3157, RG6
$2F8B, RG6-BASIC $3169, SG6 $2ECC, SG6-BASIC
$30AA.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o caracol pode tingir-se
da cor do lesmicida ou do rastro vizinho).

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
inerte no teclado, desviar para cima/baixo, baba
com M, piloto que atravessa desviando do
lesmicida e do rastro do rival (programação
dinâmica de fileiras) até cumprir a cota de 3
travessias e vencer, lesmicida matando até zerar
as vidas no difícil, pausa/recomeçar/título, cota
5 e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 62/62,
RG6 63/63 (checagem extra de preto sobre branco),
SG6 62/62. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/snail-trail.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
