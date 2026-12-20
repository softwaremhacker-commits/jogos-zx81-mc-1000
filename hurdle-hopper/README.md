# Hurdle Hopper — ZX 81 para MC-1000 (sequência 201)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Briar
Rose**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm (A Bela Adormecida), sem jogo ZX81
localizado com esse nome.

Substituto: **Hurdle Hopper**, de Michael
McRobens, type-in para o ZX81 16K em *Sinclair
Programs*, junho de 1984, p. 12. A descrição
pública da revista diz: cinco barreiras aparecem
e é preciso pulá-las movendo-se para trás e para
a frente e pulando; vencidas as cinco da fase 1,
a fase 2 traz mais cinco barreiras e cardos, que
se multiplicam conforme a fase; uma vida extra é
ganha por fase vencida. O slug `hurdle-hopper`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar); a pasta
reservada `briar-rose/` foi renomeada para
`hurdle-hopper/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública acima, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o corredor na pista: corra para a frente e
para trás e pule as 5 barreiras de cada fase,
depois cruze a linha de meta. Da fase 2 em diante
há cardos entre as barreiras, um a mais por fase
(até 4), que também precisam ser pulados. Bater
numa barreira ou num cardo é queda: perde uma
vida (3 no total) e volta ao início da fase, com
as barreiras já puladas mantidas. Vencer a fase
dá uma vida extra (até 6).

- Cota de 10 ou 20 barreiras (2 ou 4 fases) para
  vencer; barreira vale +50, cardo +25, fase
  +100 e bônus de 100 por vida restante.
- Título: **A** muda o nível (fácil/normal/difícil:
  altura do pulo, ritmo da corrida e cardos — no
  difícil já há cardo na fase 1), **B** muda a
  cota (10/20), **H** mostra a ajuda.
- Teclado: **O/P** corre para os lados, **M** ou
  **A** pula, **Z** desce rápido no ar. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções correm, cima ou fogo pula,
  baixo desce rápido.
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
| CG6 colorida (campo verde, pista vermelha, arquibancada azul, barreiras amarelas) | `hurdle-hopper.wav/.cas` | `hurdle-hopper-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hurdle-hopper-mono.wav/.cas` | `hurdle-hopper-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, corredor em silhueta amarela) | `hurdle-hopper-sg6.wav/.cas` | `hurdle-hopper-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FE8, CG6-BASIC $31C6, RG6
$3003, RG6-BASIC $31E1, SG6 $30E9, SG6-BASIC $32C7.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. A
cor na SG6 é por byte, então a torcida e a faixa da
pista são buracos e o corredor é uma silhueta de
uma cor só, para nada sumir nem trocar de cor.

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
teclado, corrida nos dois sentidos, pulo e pouso,
piloto que pula as barreiras e fecha a fase 1
(vida extra e cardos na fase 2), piloto que fecha
a fase 2 e completa a cota de 10 com bônus,
pausa/recomeçar/título, cota 20, derrota correndo
no chão contra as barreiras no difícil (com cardo
já na fase 1) e joystick (inclusive o "baixo" em Q
e o pulo com fogo). Tudo verde: CG6 74/74, RG6
75/75 (checagem extra de preto sobre branco), SG6
74/74. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/hurdle-hopper.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
