# Matches — ZX 81 para MC-1000 (sequência 191)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Two
King's Children**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Matches**, de Mike Hsieh, type-in
para o ZX81 em *Sinclair Programs*, abril de 1984,
p. 46 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `matches` estava livre no catálogo, no
repositório e na sequência 191 (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-two-kings-children/` foi renomeada
para `matches/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(fósforos/pares), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Jogo da memória: primeiro você espia o tabuleiro
aberto e memoriza onde está cada letra; depois as
cartas viram para baixo, uma por uma, e você vira
duas de cada vez procurando os pares iguais. Par
certo vale +50 e devolve o fósforo da tentativa;
par errado mostra as cartas por um instante,
desvira e gasta um fósforo. Sem fósforos, perde
uma vida (3 no total) e ganha 6 fósforos novos.

- Cota de 6 ou 10 pares (tabuleiro 4×3 ou 5×4);
  bônus de 100 por vida restante e 10 por fósforo
  que sobrar.
- Título: **A** muda o nível (tempo de espiar e
  fósforos iniciais: fácil/normal/difícil), **B**
  muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** vira a carta. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo vira a
  carta.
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
| CG6 colorida (mesa verde, cartas azuis com fósforo de cabeça vermelha, letras em amarelo) | `matches.wav/.cas` | `matches-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `matches-mono.wav/.cas` | `matches-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letra em interior preto) | `matches-sg6.wav/.cas` | `matches-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C95, CG6-BASIC $2E73, RG6
$2D03, RG6-BASIC $2EE1, SG6 $2D5F, SG6-BASIC $2F3D.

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
versões: opções de nível/cota, ajuda, espiada do
tabuleiro, Q inerte no teclado, cursor nas quatro
direções, primeira carta, par certo com fósforo
devolvido, piloto que acha os pares até fechar a
cota de 6, par errado gastando fósforo, derrota
gastando fósforos até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 com tabuleiro 5×4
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

- `src/matches.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
