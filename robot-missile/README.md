# Robot Missile — ZX 81 para MC-1000 (sequência 193)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Little
Brother and Little Sister**. Não foi confirmada
edição ZX81/TS1000 distinta desse título nas
buscas: é conto dos Grimm, sem jogo ZX81 localizado
com esse nome.

Substituto: **Robot Missile**, type-in para o ZX81
em *Computer Battlegames* (Usborne, 1982, de Daniel
Isaaman e Jenny Tyler), pp. 4–5; o livro traz
versões para o ZX81 e outros micros da época. O
slug `robot-missile` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `little-brother-and-little-sister/` foi
renomeada para `robot-missile/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública (um míssil robô pousou e é
preciso achar a letra secreta do código de
desarme, com a dica de se ela vem antes ou depois
no alfabeto; no original, 4 chances), com as
adaptações declaradas abaixo. Textos em pt-BR sem
acentos.

## Como jogar

Cada míssil guarda uma letra secreta de A a Z.
Mova o cursor pelo alfabeto em duas fileiras e dê
o palpite: a dica diz se o código vem **antes** ou
**depois** da letra escolhida, as letras fora do
intervalo possível apagam e a faixa vermelha mostra
o intervalo que resta. Acertar desarma o míssil
(+100 e bônus de 50 por chance que sobrar);
errar gasta uma chance. Sem chances — ou se o
estopim acabar — o míssil explode e você perde uma
vida (3 no total).

- Cota de 6 ou 10 mísseis desarmados; bônus de 100
  por vida restante e 10 por chance que sobrar no
  último desarme.
- Título: **A** muda o nível (chances 6/5/4 e
  estopim de 120/90/60 segundos — fácil/normal/
  difícil; as 4 chances do original ficam no
  difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce de fileira, **M** dá o
  palpite. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem o cursor, fogo dá o
  palpite.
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
| CG6 colorida (campo verde, míssil amarelo de ponta vermelha, letras azuis com cursor vermelho) | `robot-missile.wav/.cas` | `robot-missile-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `robot-missile-mono.wav/.cas` | `robot-missile-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letras em interior preto) | `robot-missile-sg6.wav/.cas` | `robot-missile-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2ECB, CG6-BASIC $30A9, RG6
$2ECE, RG6-BASIC $30AC, SG6 $2F19, SG6-BASIC $30F7.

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
versões: opções de nível/cota, ajuda, pouso do
míssil, estopim queimando, Q inerte no teclado,
cursor nas quatro direções, palpite errado gastando
chance com dica e intervalo estreitando, repetir
letra sem gastar, piloto desarmando por busca
binária usando só a dica até fechar a cota de 6,
derrota explodindo sem chances no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q movendo o cursor). Tudo
verde: CG6 75/75, RG6 76/76 (checagem extra de
preto sobre branco), SG6 75/75. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (na SG6 as letras ficam em
interior preto, com respiro entre as fileiras, para
não sumirem na cor por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/robot-missile.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
