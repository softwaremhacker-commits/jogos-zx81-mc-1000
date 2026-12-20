# Cavern of Time — ZX 81 para MC-1000 (sequência 191)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Nail**. Não foi confirmada edição ZX81/TS1000
distinta desse título: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Cavern of Time**, de Jason Perry,
type-in para o ZX81 em *Sinclair Programs*, março
de 1985, p. 22 (lista The Type Fantastic). O slug
`cavern-of-time` estava livre no catálogo, no
repositório e na sequência 191 (conferido antes de
fixar); a pasta reservada `the-nail/` foi renomeada
para `cavern-of-time/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(caverna do tempo), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o explorador no chão da caverna, sob as
estalactites. Ampulhetas caem do teto: apanhar uma
vale +10 e repõe 6 de areia; o cristal do tempo
vale +30 e repõe 10. A areia do tempo drena sem
parar — se zerar, perde uma vida. Ampulheta que
bate no chão quebra: −8 de areia, e com 5 quebradas
perde uma vida (3 no total). De vez em quando cai
uma pedra: apanhá-la custa uma vida, mas com o
escudo erguido ela rebate (+5) e a ampulheta
escorrega sem quebrar (também sem pontuar). Você
tem 3 poções do tempo: usar uma recolhe todas as
ampulhetas que estão no ar (+5 e +2 de areia cada,
sem contar na cota).

- Cota de 12 ou 20 ampulhetas; bônus de 100 por
  vida restante, 20 por poção que sobrar e a areia
  restante.
- Título: **A** muda o nível (ritmo da queda:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move, **A** ou **M** usa uma
  poção, **Z** ergue o escudo (segurar). A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move, cima ou fogo
  usa uma poção, baixo ergue o escudo.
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
| CG6 colorida (caverna azul, ampulhetas amarelas, cristal e escudo vermelhos, rocha verde) | `cavern-of-time.wav/.cas` | `cavern-of-time-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cavern-of-time-mono.wav/.cas` | `cavern-of-time-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `cavern-of-time-sg6.wav/.cas` | `cavern-of-time-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C4D, CG6-BASIC $2E2B, RG6
$2C71, RG6-BASIC $2E4F, SG6 $2B24, SG6-BASIC $2D02.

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
teclado, movimento, uso de poção, escudo erguido e
baixado, areia inicial e reposta ao apanhar, piloto
que se posiciona sob a ampulheta e desvia de pedra
até fechar a cota de 12, derrota parado no nível
difícil, pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q erguendo o escudo). Tudo
verde: CG6 66/66, RG6 67/67 (checagem extra de
preto sobre branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; o preview mono foi
conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/cavern-of-time.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
