# Honey Man — ZX 81 para MC-1000 (sequência 190)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Poor
Boy in the Grave**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, The Type Fantastic): é conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Honey Man**, de Simon Huggins,
type-in para o ZX81 em *Sinclair Programs*,
novembro de 1984, p. 45 (índice The Type
Fantastic). O slug `honey-man` estava livre no
catálogo, no repositório e na sequência 190
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada
`the-poor-boy-in-the-grave/` foi renomeada para
`honey-man/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em
pt-BR sem acentos.

## Como jogar

O apicultor colhe os potes de mel espalhados pelo
campo (+30 cada) fugindo de 3 abelhas que o
perseguem. Picada custa uma vida (3 no total). A
fumaça atordoa as abelhas próximas por alguns
segundos: são 3 cargas, e a cada 3 potes vem +1.
De tempos em tempos aparece uma flor dourada:
apanhá-la vale +50 e +1 fumaça.

- Cota de 6 ou 10 potes; bônus de 100 por vida
  restante e 20 por carga de fumaça que sobrar.
  Na cota 10, os potes são repovoados ao chegar
  a 8.
- Título: **A** muda o nível (ritmo das abelhas:
  fácil/normal/difícil), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A** sobe,
  **Z** desce, **M** solta a fumaça. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo solta a fumaça.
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
| CG6 colorida (campo verde, mel amarelo/vermelho, abelhas vermelhas) | `honey-man.wav/.cas` | `honey-man-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `honey-man-mono.wav/.cas` | `honey-man-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `honey-man-sg6.wav/.cas` | `honey-man-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C81, CG6-BASIC $2E5F, RG6 $2CAA,
RG6-BASIC $2E88, SG6 $2C9F, SG6-BASIC $2E7D.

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
teclado, movimento nas 4 direções, fumaça, piloto
que colhe os potes fugindo das abelhas até fechar a
cota de 6, derrota parado diante das abelhas no
nível difícil, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q). Tudo verde:
CG6 67/67, RG6 68/68 (checagem extra de preto sobre
branco), SG6 67/67. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/honey-man.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
