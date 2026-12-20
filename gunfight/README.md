# Gunfight — ZX 81 para MC-1000 (sequência 193)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **King
Thrushbeard**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Gunfight**, type-in para o ZX81 em
*Sinclair Programs*, setembro de 1983, p. 41 (seção
ZX-81 da revista). O slug `gunfight` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar); a pasta reservada
`king-thrushbeard/` foi renomeada para `gunfight/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(duelo de vaqueiros), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Duelo na rua do saloon: você é o vaqueiro da
esquerda e o rival anda pelo lado direito. Alinhe-se
na mesma fileira dele e atire; acerto vale +100,
devolve uma bala e o rival reaparece em outro ponto.
O rival revida quando está na sua fileira — desvie
mudando de fileira. Cactos no meio da rua e barris
param as balas dos dois. Ser atingido, ou ficar sem
balas, custa uma vida (3 no total).

- Cota de 6 ou 10 acertos; bônus de 100 por vida
  restante e 10 por bala que sobrar.
- Título: **A** muda o nível (velocidade e tiro do
  rival e balas iniciais: fácil/normal/difícil),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** atira. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo atira.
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
| CG6 colorida (rua verde, saloon e barris vermelhos, cactos azuis, vaqueiros de chapéu) | `gunfight.wav/.cas` | `gunfight-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `gunfight-mono.wav/.cas` | `gunfight-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `gunfight-sg6.wav/.cas` | `gunfight-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2DAE, CG6-BASIC $2F8C, RG6
$2DF7, RG6-BASIC $2FD5, SG6 $2DE8, SG6-BASIC $2FC6.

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
versões: opções de nível/cota, ajuda, saque, Q inerte
no teclado, vaqueiro nas quatro direções, piloto que
alinha, atira e desvia até fechar a cota de 6,
acerto +100 com bala devolvida, tiro errado gastando
bala, derrota sendo atingido até zerar as vidas no
difícil, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q movendo o vaqueiro). Tudo
verde: CG6 69/69, RG6 70/70 (checagem extra de preto
sobre branco), SG6 69/69. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/gunfight.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
