# Championship Golf — ZX 81 para MC-1000 (sequência 184)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The True
Bride**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, The Type Fantastic):
é conto dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Championship Golf**, de Stephen Charnock,
type-in ZX81 em *Sinclair Programs*, julho de 1985, p. 36
(índice The Type Fantastic, lista de type-ins ZX80/81 da
revista). O slug `championship-golf` estava livre no
catálogo, no repositório e na sequência 184 (conferido
antes de fixar e de novo antes de escrever; `black-max`,
cogitado antes, já estava tomado por outro conversor da
sequência); a pasta reservada `the-true-bride/` foi
renomeada para `championship-golf/`.

Nenhuma ROM, código, arte ou listagem original foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. O golfista larga junto ao buraco (coluna 2,
fileira 1), busca a bola dourada que aparece no campo
(fileiras 3 a 8, +50 ao pegar) e a leva de volta ao buraco
(+100 por bola). Três fiscais patrulham as fileiras 3, 5 e
7: tocar num fiscal custa uma vida (3 no total) e a bola
carregada renasce no campo. O fôlego drena enquanto o
golfista está longe do buraco; junto ao buraco ele se
repõe, e acabar o fôlego também custa vida. A tacada
espanta por alguns segundos o fiscal que estiver na mesma
fileira, a até 4 colunas, mas gasta fôlego. As árvores no
canto superior direito bloqueiam a passagem.

- Cota de 6 ou 10 bolas entregues; bônus de 100 por vida
  restante.
- Título: **A** muda o nível (ritmo dos fiscais:
  fácil/normal/difícil), **B** muda a cota (6/10), **H**
  mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** dá tacada. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo dá tacada.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick). Não
  misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta
  ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (grama verde, bola amarela, fiscais vermelhos) | `championship-golf.wav/.cas` | `championship-golf-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `championship-golf-mono.wav/.cas` | `championship-golf-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `championship-golf-sg6.wav/.cas` | `championship-golf-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`): CG6
$2F48, CG6-BASIC $3126, RG6 $2F73, RG6-BASIC $3151, SG6
$2D66, SG6-BASIC $2F44.

Na SG6, o modo semigráfico do MC-1000 é global (porta $80):
a tela toda é de blocos, sem mistura de texto com blocos
célula a célula — por isso o placar e as mensagens também
são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de
`mc1000.zip`, inicie a máquina até o prompt BASIC, monte e
rebobine a fita no Gerenciador de Arquivos > Cassette,
digite `TLOAD`, aperte Play no Controle da Fita e aguarde.
Na reserva BASIC, monte a fita `-basic`, digite `LOAD`,
aperte Play e depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, Q inerte no teclado,
movimento nas quatro direções, tacada, piloto que busca a
bola e entrega até fechar a cota de 6, derrota nos fiscais,
pausa/recomeçar/título, cota 10 e joystick (inclusive o
"baixo" em Q). Tudo verde: CG6 65/65, RG6 66/66 (checagem
extra de preto sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três de
título) saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita, cores
exatas, ritmo e leitura do teclado/joystick no MAME4droid
real são teste de Marcelo. A versão SG6 não tem teste em
hardware e o EMU1000 não renderiza SG6.

## Arquivos

- `src/championship-golf.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental sem
  flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END <
  $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três
  versões).
