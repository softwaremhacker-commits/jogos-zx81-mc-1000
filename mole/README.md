# Mole — ZX 81 para MC-1000 (sequência 200)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Clever
Hans**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Mole**, de Nicholas Austin, type-in
para o ZX81 em *Sinclair Programs*, março de 1984,
p. 45 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `mole` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `clever-hans/` foi renomeada para
`mole/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(toupeira), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Jardim com 20 buracos (5×4): as toupeiras surgem
por tempo limitado e você move o martelo (moldura
vermelha) e martele antes que fujam. Toupeira vale
+50; a dourada, mais rápida, +100; marteelar a
pedra custa -50 e marteelar no vazio conta erro.
Cada fuga gasta uma das fugas toleradas; sem
tolerância, perde uma vida (3 no total) e a
tolerância volta cheia.

- Cota de 12 ou 20 toupeiras pegas; bônus de 100
  por vida restante e 10 por fuga tolerada que
  sobrar.
- Título: **A** muda o nível (ritmo de surgimento,
  permanência, máximo simultâneo e tolerância:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move o martelo para os lados,
  **A/Z** sobe e desce, **M** martele. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o martelo, fogo
  martele.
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
| CG6 colorida (jardim verde, toupeira azul, dourada amarela, pedra e moldura vermelhas) | `mole.wav/.cas` | `mole-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mole-mono.wav/.cas` | `mole-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, toupeira vermelha) | `mole-sg6.wav/.cas` | `mole-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FA8, CG6-BASIC $3186, RG6
$305F, RG6-BASIC $323D, SG6 $2FA1, SG6-BASIC $317F.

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
teclado, martelo nas quatro direções, erro no
vazio, martelada certa +50, piloto que martele
toupeiras até fechar a cota de 12 (pedra e dourada
surgem no caminho), fuga gastando tolerância,
derrota por fugas no difícil até zerar as vidas,
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q movendo o martelo). Tudo
verde: CG6 70/70, RG6 71/71 (checagem extra de
preto sobre branco), SG6 70/70. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente (moldura do martelo inteira, pedra
distinta da toupeira).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/mole.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
