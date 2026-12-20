# Customs Officer — ZX 81 para MC-1000 (sequência 197)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Miser
in the Bush**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Customs Officer**, de Stephen
Kecskemety, type-in para o ZX81 em *Sinclair
Programs*, junho de 1984, p. 20 (seção ZX-81 da
revista; The Type Fantastic também o registra com
autor, edição e página). O slug `customs-officer`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar e de novo antes
de escrever); a pasta reservada
`the-miser-in-the-bush/` foi renomeada para
`customs-officer/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(fiscal da alfândega), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o fiscal da alfândega. Cada esteira traz 12
malas fechadas, 2 delas com ouro escondido. Abra as
malas: ouro apreendido vale +50; mala de roupa gasta
uma ficha de inspeção e o número que aparece nela é
a distância (em malas) até o ouro mais perto — use
as dicas para triangular o contrabando. Limpar a
esteira dá +2 fichas e traz a próxima. Sem fichas,
perde uma vida (3 no total) e ganha fichas novas.

- Cota de 6 ou 10 ouros apreendidos; bônus de 100
  por vida restante e 10 por ficha que sobrar.
- Título: **A** muda o nível (fichas iniciais
  7/5/3: fácil/normal/difícil), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** abre a mala. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo abre a
  mala.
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
| CG6 colorida (balcão verde, malas azuis e vermelhas, ouro em amarelo) | `customs-officer.wav/.cas` | `customs-officer-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `customs-officer-mono.wav/.cas` | `customs-officer-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, número em interior preto) | `customs-officer-sg6.wav/.cas` | `customs-officer-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D47, CG6-BASIC $2F25, RG6
$2D69, RG6-BASIC $2F47, SG6 $2CC6, SG6-BASIC $2EA4.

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
versões: opções de nível/cota, ajuda, esteira
chegando, Q inerte no teclado, cursor nas quatro
direções, roupa gastando ficha, primeiro ouro +50
sem gastar ficha, segundo ouro limpando a esteira
com bônus de fichas e nova esteira, piloto que
apreende até fechar a cota de 6, derrota gastando
fichas até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q movendo o cursor). Tudo
verde: CG6 74/74, RG6 75/75 (checagem extra de
preto sobre branco), SG6 74/74. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente (na SG6 o número da dica fica em
interior preto para não sumir na cor por byte dos
blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/customs-officer.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
