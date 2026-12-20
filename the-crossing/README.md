# The Crossing — ZX 81 para MC-1000 (sequência 180)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Dog and the
Sparrow**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, The Type Fantastic): é o
conto dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **The Crossing**, de Kieran Mayo, type-in ZX81 em
*Sinclair Programs*, janeiro de 1985, p. 29 (índice The Type
Fantastic, lista de type-ins ZX80/81 da revista). O slug
`the-crossing` estava livre no catálogo, no repositório e na
sequência 180 (conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-dog-and-the-sparrow/` foi
renomeada para `the-crossing/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. O pedestre larga na calçada de baixo (coluna 7,
fileira 9) e atravessa 6 faixas de carros (fileiras 2 a 7,
sentidos alternados, o carro que sai por um lado volta pelo
outro) até a calçada de cima (fileira 1, +100 por travessia).
Tocar num carro custa uma vida (3 no total). A moeda que
aparece nas faixas vale +50. Cones na fileira 8 bloqueiam a
passagem. O tempo drena sempre e se repõe a cada travessia
ou vida perdida; acabar o tempo também custa vida. O
semáforo congela os carros por alguns instantes, com tempo
de recarga entre usos.

- Cota de 6 ou 10 travessias; bônus de 100 por vida
  restante.
- Título: **A** muda o nível (ritmo dos carros:
  fácil/normal/difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P/A/Z** move, **M** aciona o semáforo. A tecla
  **Q** é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo aciona o semáforo.
- Quem começa a partida escolhe o controle (ENTER/M = teclado;
  fogo ou direção do joystick = joystick). Não misture os dois
  no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao
  título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (calçada verde, asfalto azul, carros vermelhos) | `the-crossing.wav/.cas` | `the-crossing-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-crossing-mono.wav/.cas` | `the-crossing-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `the-crossing-sg6.wav/.cas` | `the-crossing-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`): CG6
$2BD2, CG6-BASIC $2DB0, RG6 $2BF9, RG6-BASIC $2DD7, SG6
$2B41, SG6-BASIC $2D1F.

Na SG6, o modo semigráfico do MC-1000 é global (porta $80): a
tela toda é de blocos, sem mistura de texto com blocos célula
a célula — por isso o placar e as mensagens também são
desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de
`mc1000.zip`, inicie a máquina até o prompt BASIC, monte e
rebobine a fita no Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e aguarde. Na reserva
BASIC, monte a fita `-basic`, digite `LOAD`, aperte Play e
depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões:
opções de nível/cota, ajuda, Q inerte no teclado, movimento
nas quatro direções, semáforo, moeda, piloto que atravessa
até fechar a cota de 6, derrota nos carros, pausa/recomeçar/
título, cota 10 e joystick (inclusive o "baixo" em Q). Tudo
verde: CG6 66/66, RG6 67/67 (checagem extra de preto sobre
branco), SG6 66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título) saem desse
smoke; o preview mono foi conferido visualmente (preto sobre
branco).

O que o smoke **não** prova: carregamento da fita, cores
exatas, ritmo e leitura do teclado/joystick no MAME4droid real
são teste de Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/the-crossing.c` — fonte C original (z88dk +mc1000), modo
  de jogo, IRQ própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END <
  $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três
  versões).
