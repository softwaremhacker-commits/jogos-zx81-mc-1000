# Free Range — ZX 81 para MC-1000 (sequência 187)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Glass Coffin**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Free Range**, type-in ZX81 em
*Sinclair Programs*, junho de 1984, p. 17 (sumário
da edição, seção ZX-81). O slug `free-range` estava
livre no catálogo, no repositório e na sequência 187
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-glass-coffin/` foi
renomeada para `free-range/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada: a mecânica foi recriada a partir do título
(galinhas soltas no quintal), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. O fazendeiro larga junto ao galinheiro
(coluna 2, fileira 1), recolhe o ovo que aparece no
quintal (fileiras 3 a 8, +50 ao pegar) e o entrega
no galinheiro (+100 por ovo). Três raposas patrulham
as fileiras 3, 5 e 7 e andam mais depressa quando o
ovo está sendo carregado: tocar numa raposa custa
uma vida (3 no total) e o ovo carregado renasce no
quintal. O fôlego drena enquanto o fazendeiro está
longe do galinheiro; junto a ele se repõe, e acabar
o fôlego também custa vida. Os montes de milho na
fileira 9 repõem fôlego (+10 pontos, uma vez cada).
Jogar milho para por alguns segundos a raposa que
estiver na mesma fileira, a até 4 colunas, mas gasta
fôlego. O monte de feno no canto superior direito
bloqueia a passagem.

- Cota de 6 ou 10 ovos entregues; bônus de 100 por
  vida restante.
- Título: **A** muda o nível (ritmo das raposas:
  fácil/normal/difícil), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** joga milho. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo joga milho.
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
| CG6 colorida (quintal verde, ovo amarelo, raposas vermelhas) | `free-range.wav/.cas` | `free-range-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `free-range-mono.wav/.cas` | `free-range-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `free-range-sg6.wav/.cas` | `free-range-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FD8, CG6-BASIC $31B6, RG6
$3003, RG6-BASIC $31E1, SG6 $2DF6, SG6-BASIC $2FD4.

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
teclado, movimento nas quatro direções, milho,
piloto que recolhe o ovo e entrega até fechar a cota
de 6, derrota para a raposa, pausa/recomeçar/título,
cota 10 e joystick (inclusive o "baixo" em Q). Tudo
verde: CG6 65/65, RG6 66/66 (checagem extra de preto
sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; o preview mono foi
conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/free-range.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
