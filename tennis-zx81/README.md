# Tennis (ZX81) — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga
era *Ms. Pac-Man*, mas as descrições públicas **não
confirmam edição ZX81**: o catálogo Sinclair Library
registra "Ms. Pac-Man 1984 Atarisoft **ZX-Spectrum
48K**" e a lista de plataformas do jogo traz o ZX
Spectrum (Reino Unido, 1985), sem ZX81 — a categoria
"Sinclair ZX81/Spectrum" de alguns sites junta as duas
máquinas. Como *Pac-Man*, *Byte-Man*, *Puckman* e
*Gobbleman* já foram convertidos neste conjunto, entra
em seu lugar **Tennis**, clássico ZX81 confirmado e
ainda não convertido: o Sinclair Library registra
"Tennis 1984 Loriciels **ZX81 16K**" e a descrição
pública diz que é um clone de Pong com o sistema de
pontos do tênis, para **dois jogadores no mesmo
teclado** (sem computador), quadra vista de cima, cada
jogador rebatendo a bola com a raquete para fazê-la
passar pelo adversário, com opções de velocidade das
raquetes/bola e partida em **3 ou 5 sets**. Fontes
públicas consultadas:
<https://www.zx-spectrum-archive.uk/titles?year=1984&letter=M&page=6>
(registro do Ms. Pac-Man no ZX Spectrum),
<https://en.wikipedia.org/wiki/Ms._Pac-Man>
(plataformas, sem ZX81),
<https://www.zx-spectrum-archive.uk/titles?availability=available&page=526>
(registro "Tennis 1984 Loriciels ZX81 16K") e
<https://techplay.gg/games/tennis-66512>
(descrição das regras acima).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a quadra, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 44 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Quadra vista de cima, você embaixo (raquete vermelha)
e o rival em cima (azul). Rebata a bola com a raquete
e faça-a **passar pelo adversário** para marcar o
ponto. A pontuação é a do tênis: **0, 15, 30, 40**,
com **deuce** e **vantagem**; o game fecha com dois
pontos de diferença, **6 games** fecham o set (7–6
também fecha) e a partida é **melhor de 3 ou 5 sets**,
à escolha no título. O saque alterna a cada game, a
direção segurada no saque dá o ângulo, o ponto da
raquete onde a bola bate define o ângulo da devolução
e a bola acelera um pouco a cada 6 rebatidas do rally.
No título, **T** alterna **1 jogador contra o
computador / 2 jogadores no mesmo teclado**, **B**
alterna melhor de 3/5 sets e **V** a velocidade da
bola (1 a 3). O placar fica na tela o tempo todo, com
`*` marcando quem saca.

Adaptações declaradas: a descrição pública confirma o
Pong com pontos do tênis, os dois jogadores no teclado
sem computador, a quadra de cima, a velocidade e os
3/5 sets. São escolhas desta conversão: o modo de
**1 jogador contra o computador** (o original não
tinha, e é o padrão aqui para jogar sozinho; o modo
2P fiel continua no **T**), a quadra vertical
aproveitando a tela do MC-1000, poder subir à rede com
cima/baixo, **sem falta nem bola fora** (as laterais
rebatem a bola, como no Pong), o tie-break
simplificado (7–6 fecha o set, sem game de desempate
ponto a ponto) e o saque manual com direção. O ZX81
não tinha som; os efeitos pelo AY-3-8910 são acréscimo
desta versão. Na SG6 o placar vai em letras de bloco
no formato pontos-games-sets (ex.: `40-15 G3-2 S1-0`)
e o desenho é bem mais grosseiro.

## Controles

Quem começa escolhe o modo do jogador 1: no título,
**M**/espaço/ENTER começam pelo **teclado** e o
**fogo** do joystick começa no modo **joystick** (não
misture os dois no meio da partida; **Q** é o baixo do
joystick 1).

- **5/8** (joystick: esquerda/direita) movem a raquete
  do P1; **7/6** (joystick: cima/baixo) sobem à rede e
  voltam ao fundo.
- **M**/espaço/**F** (joystick: **fogo**) sacam quando
  é a vez do P1; segure uma direção para dar ângulo ao
  saque. Contra o computador, ele saca sozinho.
- No modo **2P**, o P2 move com **O/P** e saca com
  **.** (ponto) — ou com o M, se preferir.
- No título: **T** jogadores, **B** sets, **V**
  velocidade, **H** ajuda. Na partida: **ENTER**
  pausa/retoma, **A** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/tennis-zx81.c`),
cada uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `tennis-zx81.wav/.cas`, `tennis-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `tennis-zx81-mono.wav/.cas`, `tennis-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `tennis-zx81-sg6.wav/.cas`, `tennis-zx81-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e a quadra em blocos coloridos,
bem mais grosseiro que nas outras versões. O
**EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 12416 B / $3180 (BASIC 12169 B / $335E);
mono 12449 B / $31A1 (BASIC 12202 B / $337F);
SG6 11937 B / $2FA1 (BASIC 11690 B / $317F).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só a raquete que moveu e a bola são
apagadas e redesenhadas a cada quadro, repondo só os
trechos de linha cortados).

## Como carregar

Copie o WAV para a pasta `roms`, ao lado do
`mc1000.zip`. Inicie a máquina até o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa BASIC: monte o arquivo
`-basic`, digite `LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Testes

`tests/smoke_z80.py` roda o binário gaming num
emulador Z80 com AY, porta $80 e interrupt de 368 Hz
simulados, digitando de verdade na matriz, com o mesmo
roteiro nas três versões: título, opções T/B/V, ajuda,
partida pelo teclado, P1 nas quatro direções, saque,
computador rebatendo, P1 devolvendo seguindo a bola,
ponto (15), deuce → vantagem → game com o saque
trocando de lado (placar ajustado por poke só para
encurtar o roteiro), computador sacando sozinho, set
e partida, recomeço limpo, modo 2P com O/P, pausa com
ENTER congelando o quadro, abandono com A e, em
máquina fresca, joystick (fogo começa e saca, Y/1/I/Q
movem, ENTER pausa).
Resultado: **44/44 verificações em cada versão** (CG6,
RG6/HGR e SG6).

Isso não prova: carregamento real da fita, cores e
ritmo exatos, leitura do teclado/joystick no aparelho
nem a renderização SG6 fora do harness — falta o teste
no MAME4droid/hardware. As previews (`preview*.png`)
saíram do harness de teste e foram conferidas
visualmente.

## Reconstruir

`./build.sh` recompila as seis fitas com o z88dk
(`+mc1000`) e confere o BSS de cada uma.
