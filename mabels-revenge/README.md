# Mabel's Revenge — ZX 81 para MC-1000 (sequência 197)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Willow-Wren and the Bear**. Não foi confirmada
edição ZX81/TS1000 distinta desse título nas
buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Mabel's Revenge**, de S. Foster,
type-in para o ZX81 em *Sinclair Programs*,
outubro de 1984, p. 48 (seção ZX-81 da revista;
sumário e texto da página conferidos no acervo
digital da revista). O slug `mabels-revenge`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar); a pasta
reservada `the-willow-wren-and-the-bear/` foi
renomeada para `mabels-revenge/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública (ordenhar a vaca Mabel, fugir
do rabo dela quando ela se irrita, levar o balde
cheio para casa e esvaziar antes de voltar), com
as adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

A Mabel espera no pasto, à direita; a casa fica à
esquerda. Vá até junto do úbere, segure a tecla de
ordenhar e encha o balde (0 a 10, +5 por passo).
O rabo dela avisa levantando — quando varre a zona
de ordenha, quem estiver ali leva a rabada, perde
uma vida (3 no total) e o balde esvazia. Com o
balde cheio, encoste na casa para entregar (+100);
cada entrega deixa a Mabel mais brava e o rabo
varre com mais frequência.

- Cota de 3 ou 5 baldes entregues; bônus de 100
  por vida restante ao fechar a cota.
- Título: **A** muda o nível (ritmo do rabo:
  fácil/normal/difícil), **B** muda a cota (3/5),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** segurado ordenha junto do úbere.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo segurado
  ordenha.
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
| CG6 colorida (pasto verde, casa azul de telhado vermelho, Mabel amarela de manchas azuis) | `mabels-revenge.wav/.cas` | `mabels-revenge-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mabels-revenge-mono.wav/.cas` | `mabels-revenge-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `mabels-revenge-sg6.wav/.cas` | `mabels-revenge-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $30AE, CG6-BASIC $328C, RG6
$313C, RG6-BASIC $331A, SG6 $2E10, SG6-BASIC $2FEE.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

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
teclado, movimento nas quatro direções, ordenhar
longe do úbere não enche, piloto que espera o rabo
calmo, ordenha até encher o balde, entrega na casa
e repete até fechar a cota de 3, derrota levando
três rabadas no difícil, pausa/recomeçar/título,
cota 5 e joystick (inclusive o "baixo" em Q movendo
o jogador e uma entrega completa pelo joystick).
Tudo verde: CG6 70/70, RG6 71/71 (checagem extra de
preto sobre branco), SG6 70/70. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/mabels-revenge.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
