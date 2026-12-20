# Fisherman — ZX 81 para MC-1000 (sequência 197)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Dog
and the Sparrow**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome (o mesmo cogitado já fora trocado antes por
The Crossing, em sequência anterior).

Substituto: **Fisherman**, de EJ Matthews, type-in
para o ZX81 em *Sinclair Programs*, agosto de 1984,
p. 30 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `fisherman` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-dog-and-the-sparrow/` foi renomeada
para `fisherman/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pescador), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

O pescador anda pelo píer e lança o anzol no rio,
onde 5 peixes nadam de um lado para o outro (um
deles dourado, mais rápido) e uma bota velha
arrasta-se pelo fundo. Com o anzol na água, andar
para os lados balança a linha junto — é assim que
se acerta o peixe. Peixe vale +50 e não gasta a
isca; o dourado vale +100 e devolve uma isca.
Lançamento que chega ao fundo sem peixe, ou que
fisga a bota, gasta uma isca. Sem iscas, perde uma
vida (3 no total) e ganha 6 iscas novas.

- Cota de 8 ou 14 peixes; bônus de 100 por vida
  restante e 10 por isca que sobrar.
- Título: **A** muda o nível (velocidade dos peixes
  e iscas iniciais: fácil/normal/difícil), **B**
  muda a cota (8/14), **H** mostra a ajuda.
- Teclado: **O/P** move o pescador e balança o
  anzol, **A** recolhe a linha, **Z** solta a linha
  mais rápido, **M** lança o anzol. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move e balança, cima
  recolhe, baixo solta a linha, fogo lança.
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
| CG6 colorida (rio azul, céu e areia amarelos, píer e peixes vermelhos, dourado amarelo) | `fisherman.wav/.cas` | `fisherman-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fisherman-mono.wav/.cas` | `fisherman-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `fisherman-sg6.wav/.cas` | `fisherman-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $30FD, CG6-BASIC $32DB, RG6
$3126, RG6-BASIC $3304, SG6 $300F, SG6-BASIC $31ED.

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
versões: opções de nível/cota, ajuda, intro, Q
inerte no teclado, pescador para os lados, lançar,
soltar a linha com Z, recolher com A, piloto que
balança o anzol e pesca até fechar a cota de 8,
bota gastando isca, derrota gastando iscas até
zerar as vidas no difícil, pausa/recomeçar/título,
cota 14 e joystick (inclusive o "baixo" em Q).
Tudo verde: CG6 74/74, RG6 75/75 (checagem extra de
preto sobre branco), SG6 74/74. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/fisherman.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
