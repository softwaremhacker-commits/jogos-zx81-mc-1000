# Beat the Bug Eyes — ZX 81 para MC-1000 (sequência 192)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Water
of Life**. Não foi confirmada edição ZX81/TS1000 desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Beat the Bug Eyes**, programa de Bob
Merry, type-in para o ZX81 em *Computer Spacegames*
(Usborne, 1982), pp. 10–11; a listagem principal do
livro é a do ZX81. O slug `beat-the-bug-eyes` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`the-water-of-life/` foi renomeada para
`beat-the-bug-eyes/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da descrição
pública do livro: cercado pelos insetos espaciais, os
olhos de um deles surgem atrás de uma de quatro pedras
(teclas 1 a 4) e somem de novo; aperte a tecla certa
enquanto os olhos estão na tela para acertá-lo com o
blaster de prótons. No original são 10 insetos.
Adaptações declaradas: cota de 10 ou 20 insetos, 3
vidas (atirar na pedra errada ou deixar os olhos
sumirem perde uma vida e a teia pega o astronauta),
cargas do blaster (cada tiro gasta uma, o acerto
devolve uma; sem cargas perde uma vida e recarrega
6), acerto vale +50 mais bônus de rapidez, a janela
dos olhos encolhe a cada acerto e o nível muda a
janela e as cargas iniciais. Textos em pt-BR sem
acentos.

## Como jogar

Você está no centro, cercado por quatro pedras
numeradas (1 esquerda, 2 cima, 3 direita, 4 baixo).
Os olhos do inseto aparecem numa pedra por poucos
instantes: atire na pedra certa antes que sumam.

- Cota de 10 ou 20 insetos; bônus de 100 por vida
  restante e 10 por carga que sobrar.
- Título: **A** muda o nível (janela dos olhos e
  cargas iniciais: fácil/normal/difícil), **B** muda a
  cota (10/20), **H** mostra a ajuda.
- Teclado: **1/2/3/4** miram e atiram direto na pedra
  do número, ou **O/P/A/Z** miram (esquerda, direita,
  cima, baixo) e **M** atira. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções miram, fogo atira.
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
| CG6 colorida (planeta verde, pedras azuis numeradas, olhos amarelos de pupila vermelha, astronauta amarelo) | `beat-the-bug-eyes.wav/.cas` | `beat-the-bug-eyes-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `beat-the-bug-eyes-mono.wav/.cas` | `beat-the-bug-eyes-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, olhos e número em interior preto) | `beat-the-bug-eyes-sg6.wav/.cas` | `beat-the-bug-eyes-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2E23, CG6-BASIC $3001, RG6
$2E4E, RG6-BASIC $302C, SG6 $2DC2, SG6-BASIC $2FA0.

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
teclado, mira nas quatro pedras, olhos surgindo,
acerto pela tecla 1–4 com carga devolvida, piloto que
acerta os insetos até fechar a cota de 10, pedra
errada perdendo vida, derrota deixando os olhos
sumirem no difícil, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q mirando a pedra de
baixo). Tudo verde: CG6 72/72, RG6 73/73 (checagem
extra de preto sobre branco), SG6 72/72. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 os
olhos e o número ficam em interior preto para não
sumir na cor por byte dos blocos, e a mira marca só
a metade de baixo da pedra).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/beat-the-bug-eyes.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
