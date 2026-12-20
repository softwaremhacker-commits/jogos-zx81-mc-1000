# Reversal — ZX 81 para MC-1000 (sequência 231)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Old Man and Death**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Reversal**, de Timothy England, de
Worksop, Nottinghamshire, type-in para o ZX81
16K em *Sinclair Programs*, julho de 1983, p. 19
(seção ZX-81 do sumário). A descrição pública da
revista: o computador embaralha os números de um
a nove e o jogador tem 15 tentativas para pô-los
em ordem numérica invertendo blocos de números,
com instruções no próprio programa.

O slug `reversal` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, slug com/sem hífen e a fonte revista +
edição + página). A pasta reservada
`the-old-man-and-death/` foi renomeada para
`reversal/` após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: nove peças com os números
1 a 9 embaralhados (o embaralhamento inverte
blocos a partir da ordem, então sempre há
solução dentro do limite). **O/P** move o cursor
que marca o corte do bloco — a faixa no topo das
peças e a barra embaixo mostram o bloco — e
**M**/fogo inverte o bloco do começo até o
cursor. Peça no lugar certo muda de cor.
Ordenar dentro do limite de jogadas vence a
rodada; estourar o limite custa uma das 3 vidas.
O nível manda no limite e no embaralhamento:
fácil 15 jogadas (como o original), normal 12,
difícil 10; na metade da cota o limite cai 2.
Ordenar vale 150 mais 20 por jogada restante,
acerto novo vale 5, e ao cumprir a cota há bônus
de 100 por vida restante e 10 por jogada
restante.

- Cota de 3 ou 5 rodadas ordenadas.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (3/5), **H** mostra
  a ajuda.
- Teclado: **O/P** move o cursor, **M** inverte
  o bloco. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move o cursor,
  fogo inverte o bloco.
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
| CG6 colorida (peças amarelas, certas vermelhas, fundo verde) | `reversal.wav/.cas` | `reversal-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `reversal-mono.wav/.cas` | `reversal-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte, dígito vazado) | `reversal-sg6.wav/.cas` | `reversal-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $27BB, CG6-BASIC
$2999, RG6 $27DE, RG6-BASIC $29BC, SG6 $2814,
SG6-BASIC $29F2.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos, o dígito da peça é vazado (a cor é por
byte e tingiria a peça toda) e a cor de uma
célula pode tingir a vizinha do mesmo byte.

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
inerte no teclado, cursor para os dois lados e
travando no mínimo, M invertendo o bloco de 2
(conferido peça a peça) e gastando a jogada,
piloto que ordena pelo método do panqueca
(traz o maior para a frente e inverte até a
posição dele) até cumprir a cota de 3, metade
da cota, estourar as jogadas no difícil custando
vidas até zerar, pausa/recomeçar/título, cota 5
e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 70/70,
RG6 71/71 (checagem extra de preto sobre
branco), SG6 70/70. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/reversal.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
