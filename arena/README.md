# Arena — ZX 81 para MC-1000 (sequência 200)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Faithful
John**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Arena**, de David Ryan, type-in para
o ZX81 em *Home Computing Weekly*, 10 de maio de
1983, p. 34 (The Type Fantastic também o registra
com autor, edição e página). O slug `arena` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `faithful-john/` foi
renomeada para `arena/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(arena), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Você é o gladiador no centro da arena cercada.
Rivais entram pelos quatro portões e perseguem
você pela areia. Gire a espada quando um rival
estiver colado: o giro derruba todos os rivais
nas casas vizinhas, vale +100 por rival e tem
recarga breve (segurar o botão não repete o giro).
Rival que encosta tira uma vida (3 no total) e
some, com invencibilidade breve para você sair do
cerco.

- Cota de 12 ou 20 rivais derrubados; bônus de
  100 por vida restante e 10 por vida não perdida.
- Título: **A** muda o nível (velocidade dos
  rivais e quantos entram por vez:
  fácil/normal/difícil), **B** muda a cota
  (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z**
  sobe e desce, **M** gira a espada. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo gira a espada.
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
| CG6 colorida (areia amarela, muro azul, gladiador verde, rivais vermelhos) | `arena.wav/.cas` | `arena-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arena-mono.wav/.cas` | `arena-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, gladiador azul) | `arena-sg6.wav/.cas` | `arena-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F01, CG6-BASIC $30DF, RG6
$2F23, RG6-BASIC $3101, SG6 $2F3D, SG6-BASIC
$311B.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos.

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
inerte no teclado, movimento nas quatro direções,
partida limpa via pausa/R, piloto que gira a
espada quando um rival cola e derruba a cota de
12 sem perder vida, bônus da cota, derrota parado
no difícil até zerar as 3 vidas, pausa/recomeçar/
título, cota 20 e joystick (inclusive o "baixo"
em Q movendo o gladiador e o fogo derrubando
rival). Tudo verde: CG6 63/63, RG6 64/64
(checagem extra de preto sobre branco), SG6
63/63. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick
no MAME4droid real são teste de Marcelo. A versão
SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.

## Arquivos

- `src/arena.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
