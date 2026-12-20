# Barrel Jump — ZX 81 para MC-1000 (sequência 192)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Peasant's Wise Daughter**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Barrel Jump**, de Jeff Tuppholme, type-in
para o ZX81 em *Sinclair User*, março de 1984, p. 104
(lista da seção ZX80/81 de The Type Fantastic; a
Sinclair Library também registra Barrel Jump para
ZX81 1K). O slug `barrel-jump` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar e de novo antes de escrever); a pasta
reservada `the-peasants-wise-daughter/` foi renomeada
para `barrel-jump/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pular barris), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Três pistas e os barris rolando da direita para a
esquerda. Troque de pista, avance ou recue e pule por
cima dos barris: barril comum pulado vale +10 e o
dourado +30, contando para a cota. Barril comum que
acerta o atleta no chão custa uma vida (3 no total).

O barril de pólvora (vermelho) não se pula: deixar
ele passar com o atleta no chão na mesma pista vale
+5; pular por cima dele explode e custa uma vida —
desvie de pista ou fique no chão.

No ar, apertar o pulo de novo gasta 1 das 3 botas de
impulso e prolonga o salto. Cota de 12 ou 20 barris
pulados; bônus de 100 por vida restante e 20 por bota
que sobrar.

- Título: **A** muda o nível (ritmo dos barris:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **A/Z** muda de pista, **O/P** avança e
  recua, **M** pula (e, no ar, gasta a bota). A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: cima/baixo muda de pista,
  esquerda/direita dá o passo, fogo pula.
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
| CG6 colorida (campo verde, barris azuis, dourado amarelo, pólvora vermelha) | `barrel-jump.wav/.cas` | `barrel-jump-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `barrel-jump-mono.wav/.cas` | `barrel-jump-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `barrel-jump-sg6.wav/.cas` | `barrel-jump-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D79, CG6-BASIC $2F57, RG6
$2DA0, RG6-BASIC $2F7E, SG6 $2D34, SG6-BASIC $2F12.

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
teclado, passo para os lados, troca de pista, pulo,
bota de impulso no ar, piloto que troca de pista e
pula os barris (desviando da pólvora) até fechar a
cota de 12, derrota alinhando na pista do barril no
difícil até zerar as vidas, pausa/recomeçar/título,
cota 20 e joystick (inclusive o "baixo" em Q mudando
de pista). Tudo verde: CG6 65/65, RG6 66/66 (checagem
extra de preto sobre branco), SG6 65/65. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke e
foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/barrel-jump.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
