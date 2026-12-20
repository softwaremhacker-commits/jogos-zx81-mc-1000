# Creepy Creatures — ZX 81 para MC-1000 (sequência 176)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Golden Goose**. Não foi
confirmada edição ZX81/TS1000 distinta desse título nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers, zx81stuff,
The Type Fantastic): é o conto dos irmãos Grimm.

Substituto: **Creepy Creatures**, de James Forsyth, type-in ZX81 em
*Sinclair Programs*, maio de 1984, p. 19 (índice The Type Fantastic,
lista de type-ins ZX80/81 da revista). O slug `creepy-creatures`
estava livre no catálogo, no repositório e na sequência 176
(conferido antes de fixar e de novo antes de escrever); a pasta
reservada `the-golden-goose/` foi renomeada para
`creepy-creatures/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. O zelador larga junto à capela (coluna 2, fileira 1),
busca a vela acesa que aparece no cemitério (fileiras 3 a 8, +50) e a
leva de volta à capela (+100 por entrega). Três criaturas patrulham as
fileiras 3, 5 e 7: tocar numa criatura custa uma vida (3 no total) e a
vela carregada renasce no cemitério. A coragem gasta enquanto está
longe da capela e enche nela; acabar a coragem também custa vida.
Erguer a lanterna solta um clarão que espanta por alguns segundos a
criatura que estiver na mesma fileira, a até 4 colunas, mas gasta
coragem. O mausoléu no canto superior direito bloqueia a passagem.

- Cota de 6 ou 10 velas entregues; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo das criaturas:
  fácil/normal/difícil), **B** muda a cota (6/10), **H** mostra a
  ajuda.
- Teclado: **O/P/A/Z** move, **M** ergue a lanterna (clarão). A tecla
  **Q** é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo ergue a lanterna.
- Quem começa a partida escolhe o controle (ENTER/M = teclado; fogo ou
  direção do joystick = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao
  título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (noite azul, criaturas vermelhas) | `creepy-creatures.wav/.cas` | `creepy-creatures-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `creepy-creatures-mono.wav/.cas` | `creepy-creatures-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `creepy-creatures-sg6.wav/.cas` | `creepy-creatures-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`): CG6 $2E49,
CG6-BASIC $3027, RG6 $2E6C, RG6-BASIC $304A, SG6 $2D7A,
SG6-BASIC $2F58.

Na SG6, o modo semigráfico do MC-1000 é global (porta $80): a tela toda
é de blocos, sem mistura de texto com blocos célula a célula — por isso
o placar e as mensagens também são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de
`mc1000.zip`, inicie a máquina até o prompt BASIC, monte e rebobine a
fita no Gerenciador de Arquivos > Cassette, digite `TLOAD`, aperte Play
no Controle da Fita e aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões: opções de
nível/cota, ajuda, Q inerte no teclado, movimento nas quatro direções,
clarão, piloto que busca a vela e entrega até fechar a cota de 6,
derrota nas criaturas, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 65/65, RG6 66/66 (checagem
extra de preto sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três de título) saem
desse smoke; o preview mono foi conferido visualmente (preto sobre
branco).

O que o smoke **não** prova: carregamento da fita, cores exatas, ritmo
e leitura do teclado/joystick no MAME4droid real são teste de Marcelo.
A versão SG6 não tem teste em hardware e o EMU1000 não renderiza SG6.

## Arquivos

- `src/creepy-creatures.c` — fonte C original (z88dk +mc1000), modo de
  jogo, IRQ própria, teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
