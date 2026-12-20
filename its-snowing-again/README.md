# It's Snowing Again — ZX 81 para MC-1000 (sequência 201)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Snowdrop**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, e o jogo
conhecido com esse nome é um adventure de ZX
Spectrum 48K, sem edição ZX81 localizada.

Substituto: **It's Snowing Again**, de John West,
type-in para o ZX81 em *Sinclair Programs*, janeiro
de 1984, p. 63 (The Type Fantastic registra autor,
edição e página na lista ZX80/81 da revista). O
slug `its-snowing-again` estava livre no catálogo,
no repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `snowdrop/` foi renomeada para
`its-snowing-again/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(nevando de novo), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Está nevando de novo no quintal: flocos caem do céu
e a sombra no chão marca a célula onde cada um vai
pousar. Fique na célula certa quando o floco pousar
para apanhá-lo no balde (+10; o floco dourado vale
+50 e conta na cota). Pedaço de gelo na cabeça tira
uma vida — desvie dele (evitar vale +5) ou abra o
guarda-chuva para ele desviar (+5), mas floco que
bate no guarda-chuva aberto se perde. Três flocos
perdidos seguidos tiram uma vida (3 no total).

- Cota de 12 ou 20 flocos; bônus de 100 por vida
  restante e 10 por perdido que ainda faltava para
  perder vida.
- Título: **A** muda o nível (ritmo da neve:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce entre as fileiras do quintal, **M** abre e
  fecha o guarda-chuva. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo abre e fecha o
  guarda-chuva.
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
| CG6 colorida (céu azul, quintal verde, flocos amarelos, gelo vermelho) | `its-snowing-again.wav/.cas` | `its-snowing-again-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `its-snowing-again-mono.wav/.cas` | `its-snowing-again-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `its-snowing-again-sg6.wav/.cas` | `its-snowing-again-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F2F, CG6-BASIC $310D, RG6
$2F4C, RG6-BASIC $312A, SG6 $2EEA, SG6-BASIC $30C8.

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
teclado, jogador nas quatro direções,
guarda-chuva abre/fecha, piloto que apanha os
flocos até fechar a cota de 12, derrota parado
perdendo flocos até zerar as vidas no difícil,
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q movendo o jogador e o
fogo abrindo o guarda-chuva). Tudo verde: CG6
66/66, RG6 67/67 (checagem extra de preto sobre
branco), SG6 66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/its-snowing-again.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
