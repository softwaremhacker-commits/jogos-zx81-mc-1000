# 3-In-A-Row — ZX 81 para MC-1000 (sequência 205)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Golden
Children**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **3-In-A-Row**, de Glenn Jones e Paul
Jones, type-in para o ZX81 em *Sinclair Programs*,
maio de 1985, p. 25 (a lista ZX80/81 de The Type
Fantastic registra autores, edição e página). O slug
`3-in-a-row` estava livre no catálogo, no repositório
e nas sequências (conferido antes de fixar e de novo
antes de escrever); a pasta reservada
`the-golden-children/` foi renomeada para
`3-in-a-row/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(três em linha), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Tabuleiro 5×4: você coloca **X** e o computador
bloqueia com **O** na última casa livre do
tabuleiro. Três ou mais X seguidos em linha —
horizontal, vertical ou diagonal — valem +100 (linha
de 4 vale +150) e as casas da linha ficam gastas
(marcadas com `-`) até a rodada fechar: a cada 3
linhas o tabuleiro limpa para uma nova rodada.
Tentar casa ocupada custa −10. No fácil o O entra a
cada dois X; no normal, a cada X; no difícil, a cada
X e também depois de cada linha. O tempo é de
90/60/10 segundos por nível (fácil/normal/difícil);
tempo esgotado ou tabuleiro cheio custa uma vida (3
no total) e limpa o tabuleiro com o tempo cheio.

- Cota de 3 ou 5 linhas; bônus de 100 por vida
  restante e 1 ponto por cada 3 quadros de tempo que
  sobrar ao fechar a cota.
- Título: **A** muda o nível (fácil/normal/difícil),
  **B** muda a cota (3/5), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** coloca o X. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo coloca
  o X.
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
| CG6 colorida (mesa verde, casas azuis de contorno amarelo, X em amarelo, O e cursor vermelhos) | `3-in-a-row.wav/.cas` | `3-in-a-row-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `3-in-a-row-mono.wav/.cas` | `3-in-a-row-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letra em interior preto) | `3-in-a-row-sg6.wav/.cas` | `3-in-a-row-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2E5B, CG6-BASIC $3039, RG6
$2E6F, RG6-BASIC $304D, SG6 $2F2D, SG6-BASIC $310B.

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
teclado, cursor nas quatro direções, X posto com
bloqueio O na última casa, casa ocupada com erro,
linha de 3 valendo +100 com casas gastas, piloto
fechando as fileiras até a cota de 3, derrota pelo
tempo no difícil (3 vidas), pausa/recomeçar/título,
cota 5 com nova rodada após a 3ª linha e joystick
(inclusive o "baixo" em Q movendo o cursor e linha
fechada no fogo). Tudo verde: CG6 83/83, RG6 84/84
(checagem extra de preto sobre branco), SG6 83/83. Os
6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 a
letra fica em interior preto e o contorno da casa
vazia é verde para não virar barra amarela na cor
por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/3-in-a-row.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
