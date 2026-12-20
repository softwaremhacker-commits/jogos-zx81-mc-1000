# Exam Room — ZX 81 para MC-1000 (sequência 194)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Jorinda
and Joringel**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Exam Room**, de William Buckingham,
type-in para o ZX81 em *Sinclair Programs*, janeiro
de 1984, p. 12 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `exam-room` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada
`jorinda-and-joringel/` foi renomeada para
`exam-room/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(sala de prova), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Sala de prova: primeiro você memoriza o gabarito
aberto nas carteiras (uma letra única em cada
prova); depois as provas viram para baixo, uma por
uma, e cada questão pede uma letra ("QUESTAO: K",
também no placar como "?K"). Mova o cursor até a
carteira certa e responda: acerto vale +50 e a
prova fica aberta; erro mostra a letra por um
instante, desvira e gasta uma folha de rascunho.
Sem rascunho, perde uma vida (3 no total) e ganha
6 folhas novas.

- Cota de 6 ou 10 acertos (12 ou 20 carteiras,
  4×3 ou 5×4); bônus de 100 por vida restante e
  10 por folha de rascunho que sobrar.
- Título: **A** muda o nível (tempo de memorizar e
  folhas iniciais: fácil/normal/difícil), **B**
  muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** responde. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo
  responde.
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
| CG6 colorida (quadro verde, provas azuis com lápis de ponta vermelha, letras em amarelo) | `exam-room.wav/.cas` | `exam-room-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `exam-room-mono.wav/.cas` | `exam-room-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letra em interior preto) | `exam-room-sg6.wav/.cas` | `exam-room-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2DCB, CG6-BASIC $2FA9, RG6
$2E39, RG6-BASIC $3017, SG6 $2E95, SG6-BASIC $3073.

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
versões: opções de nível/cota, ajuda, memorização do
gabarito, Q inerte no teclado, cursor nas quatro
direções, questão pedida, acerto +50 com rascunho
intacto, piloto que acha as letras até fechar a
cota de 6, erro gastando rascunho, derrota
gastando rascunho até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 com 20 carteiras
e joystick (inclusive o "baixo" em Q movendo o
cursor). Tudo verde: CG6 70/70, RG6 71/71 (checagem
extra de preto sobre branco), SG6 70/70. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 a
letra fica em interior preto para não sumir na cor
por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/exam-room.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
