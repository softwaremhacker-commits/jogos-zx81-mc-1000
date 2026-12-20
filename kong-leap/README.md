# Kong Leap — ZX 81 para MC-1000 (sequência 203)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Iron
John**. Não foi confirmada edição ZX81/TS1000 desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Um primeiro substituto cogitado, Ape Hunter, já
estava sendo convertido por outra frente da mesma
sequência 203; para não repetir título, entrou o
seguinte. Substituto: **Kong Leap**, type-in para o
ZX81 em *Sinclair Programs*, outubro de 1983, p. 19
(seção ZX-81 da revista; autor não localizado no
índice/OCR consultado). O slug `kong-leap` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`iron-john/` foi renomeada para `kong-leap/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

O Kong, no topo do andaime, joga barris que rolam
pelas duas fileiras do chão, da direita para a
esquerda. Corra entre as fileiras e salte por cima
dos barris: salto certo vale +100; barril no corpo
perde uma vida (3 no total). Sem tempo, também perde
uma vida e ganha 30 segundos.

- Cota de 6 ou 10 saltos dentro do tempo; bônus de
  100 por vida restante e 5 por segundo que sobrar.
- Título: **A** muda o nível (velocidade dos barris
  e tempo: fácil/normal/difícil), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce entre as fileiras, **M** salta. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo salta.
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
| CG6 colorida (andaime verde/azul, Kong e barris vermelhos, herói azul de chapéu amarelo) | `kong-leap.wav/.cas` | `kong-leap-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `kong-leap-mono.wav/.cas` | `kong-leap-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `kong-leap-sg6.wav/.cas` | `kong-leap-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2CB1, CG6-BASIC $2E8F, RG6
$2CD8, RG6-BASIC $2EB6, SG6 $2BE7, SG6-BASIC $2DC5.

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
teclado, herói nas quatro direções, salto com M,
piloto que salta os barris até fechar a cota de 6,
barrilada perdendo vida e derrota parado no difícil
até zerar as vidas, pausa/recomeçar/título, cota 10
com tempo maior e joystick (inclusive o "baixo" em Q
descendo de fileira e o fogo saltando). Tudo verde:
CG6 69/69, RG6 70/70 (checagem extra de preto sobre
branco), SG6 69/69. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/kong-leap.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
