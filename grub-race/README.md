# Grub Race — ZX 81 para MC-1000 (sequência 206)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Cat
Skin**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Grub Race**, de Roy Kay, type-in
para o ZX81 em *Sinclair Programs*, julho/agosto
de 1982, p. 48 (The Type Fantastic também o
registra com autor, edição e página). O slug
`grub-race` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `cat-skin/` foi renomeada para
`grub-race/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(corrida de larvas), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Corrida em 5 raias: a sua larva larga na raia do
meio contra 4 rivais que rastejam sozinhos. Quem
chega primeiro à linha xadrez vence a corrida —
se for um rival, você perde uma vida (3 no total)
e a corrida recomeça. Folha vale +50, devolve
energia e dá impulso; pedra trava a larva por um
instante; lagoa deixa lenta; trombar num rival
também trava. A arrancada gasta 3 de energia
(começa com 24, folha devolve 6, teto 30).

- Cota de 3 ou 5 corridas vencidas; corrida
  vencida vale 200 + 5 por energia restante;
  bônus de 100 por vida restante e 10 por
  energia ao fechar a cota.
- Título: **A** muda o nível (ritmo dos rivais e
  pedras: fácil/normal/difícil), **B** muda a
  cota (3/5), **H** mostra a ajuda.
- Teclado: **O/P** rasteja para trás/frente,
  **A/Z** muda de raia, **M** arranca. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem a larva, fogo
  arranca.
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
| CG6 colorida (grama verde, pista azul, larva amarela de cabeça vermelha, folhas amarelas) | `grub-race.wav/.cas` | `grub-race-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `grub-race-mono.wav/.cas` | `grub-race-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, pista verde) | `grub-race-sg6.wav/.cas` | `grub-race-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2FAA, CG6-BASIC $3188, RG6
$2FC8, RG6-BASIC $31A6, SG6 $2ED6, SG6-BASIC $30B4.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. A
cor na SG6 é por byte, então larvas e itens aparecem
como blocos de cor sobre a pista verde.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, contagem,
Q inerte no teclado, rastejo nas duas direções,
troca de raia, arrancada gastando 3 de energia,
piloto que come folha e vence as 3 corridas da
cota no fácil, derrota parado no difícil até
zerar as vidas, pausa/recomeçar/título, cota 5
e joystick (inclusive o "baixo" em Q mudando de
raia e o fogo arrancando). Tudo verde: CG6 71/71,
RG6 72/72 (checagem extra de preto sobre branco),
SG6 71/71. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/grub-race.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
