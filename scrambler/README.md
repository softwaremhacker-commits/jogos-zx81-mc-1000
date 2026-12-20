# Scrambler — ZX 81 para MC-1000 (sequência 189)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Long Nose**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Scrambler**, type-in ZX81 na seção
Beginners de *Sinclair Programs*, dezembro de 1983,
p. 21, conforme o sumário da edição. O slug
`scrambler` estava livre no catálogo, no repositório
e na sequência 189 (conferido antes de fixar e de
novo antes de escrever); a pasta reservada
`the-long-nose/` foi renomeada para `scrambler/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada: a mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em
pt-BR sem acentos.

## Como jogar

Labirinto próprio de 16x11. A palavra da vez aparece
embaralhada no rodapé (ex.: `PALAVRA OGARAD`); o
leitor recolhe letras (+10) fugindo de 3
embaralhadores que o perseguem — tocar num deles
custa uma vida (3 no total). Cada 6 letras
desembaralha a palavra (+100) e mostra a próxima
embaralhada. As vogais douradas nos cantos valem
+50 e invertem a caça por alguns segundos — nesse
tempo, capturar um embaralhador vale +200. O grito
congela os embaralhadores por alguns segundos, com
espera entre usos.

- Cota de 18 ou 30 letras (3 ou 5 palavras); bônus
  de 100 por vida restante.
- Título: **A** muda o nível (ritmo dos
  embaralhadores: fácil/normal/difícil), **B** muda
  a cota (18/30), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** dá o grito. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo dá o grito.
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
| CG6 colorida (fundo azul, paredes verdes, embaralhadores vermelhos) | `scrambler.wav/.cas` | `scrambler-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `scrambler-mono.wav/.cas` | `scrambler-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `scrambler-sg6.wav/.cas` | `scrambler-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2EDC, CG6-BASIC $30BA, RG6
$2F01, RG6-BASIC $30DF, SG6 $2ED5, SG6-BASIC $30B3.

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
teclado, movimento nas quatro direções, grito,
piloto que recolhe letras até fechar a cota de 18,
derrota para os embaralhadores, pausa/recomeçar/
título, cota 30 e joystick (inclusive o "baixo" em
Q). Tudo verde: CG6 67/67, RG6 68/68 (checagem extra
de preto sobre branco), SG6 67/67. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; o preview mono foi
conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/scrambler.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
