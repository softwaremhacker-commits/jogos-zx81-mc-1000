# Take Note — ZX 81 para MC-1000 (sequência 204)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Maid
Maleen**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Take Note**, de Paul Wakefield,
type-in para o ZX81 16K em *Sinclair Programs*,
setembro de 1983, p. 52 (seção ZX-81 da revista).
Antes dele, Applejack foi descartado porque Apple
Jack já foi convertido (`apple-jack/`) e Number
Blast por colisão com outro conversor trabalhando
na mesma sequência 204. O slug `take-note` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta do jogo é `take-note/` na
sequência 204 (a reservada `maid-maleen/` foi
renomeada na tentativa anterior e ficou com o
outro conversor).

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública (pauta musical na tela, nomear
cada nota que aparece, com clave de sol ou de
fá), com as adaptações declaradas abaixo. Textos
em pt-BR sem acentos.

## Como jogar

Uma nota aparece na pauta, com clave de sol (G)
ou de fá (F) à esquerda: nomeie a nota pela letra
da cifra (A a G) antes de a barra do metrônomo
acabar. Nota certa vale pontos pelo tempo que
sobrou e fica registrada na pauta (9 notas por
linha); letra errada tira tempo; tempo esgotado
perde uma vida (3 no total). A cada 5 notas vem
uma dourada, que vale o dobro.

- Cota de 8 ou 12 notas; bônus de 100 por vida
  restante e 25 por carga de ouvir que sobrar.
- Título: **A** muda o nível (tempo por nota,
  claves e faixa da pauta: fácil só clave de sol
  no meio da pauta; difícil, pauta inteira e pouco
  tempo), **B** muda a cota (8/12), **H** mostra a
  ajuda.
- Teclado: letras **A** a **G** nomeiam a nota,
  **O/P** move o seletor de letras, **M** ouve a
  nota no AY (3 cargas). A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o seletor, fogo
  confirma a letra selecionada, esquerda ouve a
  nota.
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
| CG6 colorida (céu azul, pauta verde, nota vermelha, dourada amarela) | `take-note.wav/.cas` | `take-note-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `take-note-mono.wav/.cas` | `take-note-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `take-note-sg6.wav/.cas` | `take-note-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BE4, CG6-BASIC $2DC2, RG6
$2C01, RG6-BASIC $2DDF, SG6 $2C80, SG6-BASIC $2E5E.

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
teclado, seletor O/P, letra errada tirando tempo,
ouvir a nota gastando carga, piloto nomeando as
notas até fechar a cota de 8 (com a dourada),
derrota pelo metrônomo no difícil, pausa/recomeçar/
título, cota 12 e joystick (inclusive o "baixo" em Q
movendo o seletor e o fogo confirmando a letra).
Tudo verde: CG6 66/66, RG6 67/67 (checagem extra de
preto sobre branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente (pauta, clave, seletor A–G e barra do
metrônomo legíveis; na SG6 a cor é por byte e a
cabeça da nota pode mudar de cor sobre a linha da
pauta).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/take-note.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
