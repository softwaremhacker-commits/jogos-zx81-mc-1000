# Pin the Donkey — ZX 81 para MC-1000 (sequência 188)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Donkey**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The
Type Fantastic): é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Pin the Donkey**, de Jason Williams,
type-in ZX81 em *Sinclair Programs*, junho de 1984,
p. 41 (índice The Type Fantastic: ZX81, jogo,
BASIC). Não confundir com "Pinning the Tail on the
Donkey", do *ZX81 Pocket Book* (1981), já convertido
neste conjunto como Pin the Tail. O slug
`pin-the-donkey` estava livre no catálogo, no
repositório e na sequência 188 (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-donkey/` foi renomeada para
`pin-the-donkey/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada: a mecânica foi recriada a partir do título
e da brincadeira de festa de pregar o rabo no burro
de olhos vendados, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Em cada rodada o burro aparece numa posição nova do
pasto e a estrela marca a garupa: memorize. Depois
a venda é posta e o rabo na sua mão some da tela —
mova-se contando os passos e pregue onde acha que
está a garupa. A venda escorrega por um instante de
tempos em tempos (mais seguido no fácil) e, fora do
fácil, gira o seu passo de tempos em tempos, em
direção que muda a cada giro.

- Pregada exata na garupa: +100. Perto dela: +70,
  +45, +25 ou +10 conforme a distância. Pregada no
  corpo do burro: coice, sem pontos e perde 1 de
  calma (3 no total; sem calma, acaba).
- São 6 pregadas, com tempo e teto de passos por
  rodada; estourar qualquer um perde a rodada.
  Bônus de 50 por calma restante no fim.
- Título: **A** muda o nível (fácil sem giro e venda
  escorregando mais seguido; normal e difícil giram
  o passo e escorregam menos), **B** muda a cota
  (300 ou 500 pontos), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** prega o rabo. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo prega.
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
| CG6 colorida (pasto verde, burro azul, rabo vermelho) | `pin-the-donkey.wav/.cas` | `pin-the-donkey-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pin-the-donkey-mono.wav/.cas` | `pin-the-donkey-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `pin-the-donkey-sg6.wav/.cas` | `pin-the-donkey-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B46, CG6-BASIC $2D24, RG6 $2B6B,
RG6-BASIC $2D49, SG6 $2BA5, SG6-BASIC $2D83.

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
teclado, movimento nas quatro direções, venda que
escorrega, piloto que prega exato nas 6 rodadas e
fecha a cota com bônus, derrota por três coices,
pausa/recomeçar/título, cota 500 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 72/72,
RG6 73/73 (checagem extra de preto sobre branco),
SG6 72/72. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; o preview mono foi conferido
visualmente (preto sobre branco, burro legível).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/pin-the-donkey.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
