# Star Wars (ZX81) — CCE MC-1000

**Edição ZX81 confirmada.** As descrições públicas
registram *Star Wars* para **ZX81 16K** (catálogo
Sinclair Library, editora não registrada) e um anúncio
de 1981 na *Practical Computing* (K. J. Gouldstone)
descreve, em tradução: "ZX81 STAR WARS, 16K, gráficos
em movimento em tempo real, placar na tela, atire a
arma de fótons e exploda a nave do Império, escrito em
BASIC". É essa a base desta conversão — não o
*Star Wars* de arcade convertido para ZX Spectrum
(Domark, 1987), nem o *Star Trek* nem o
*Galactic Patrol*, já convertidos neste conjunto.
Fontes públicas consultadas:
<https://www.zx-spectrum-archive.uk/titles?genre=arcade-game&page=205>
(registro "Star Wars — publisher not recorded ZX81
16K") e
<https://worldradiohistory.com/hd2/IDX-UK/Technology/Technology-Modern/Practical-Computing-IDX/IDX/Practical-Computing-1981-11-S-OCR-OCR-Page-0180.pdf>
(anúncio de 1981 com a descrição acima).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a tela, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 43 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você é o piloto rebelde: mire nas **naves do Império**
que cruzam a tela e dispare a **arma de fótons** para
explodi-las, com o **placar na tela** o tempo todo.
São **20 cargas de fóton** por partida e **escudo de
3 pontos**: as naves atiram na sua mira, e o tiro que
acerta com o canhão livre tira 1 ponto de escudo.
Levante o **escudo defletor** para ficar protegido —
mas com o escudo ligado **não dá para atirar**. São
**quatro tipos de nave**: caça de painéis (100 pontos,
1 acerto), cruzador em cunha (200, 2 acertos), dardo
rápido (300, 1 acerto, veloz) e nave capital (500,
3 acertos, lenta); cada acerto vale 50 pontos extras.
A cada **4 abates** o nível sobe e chegam **+4 fótons**;
a cada **8 abates**, um ponto de escudo é reparado.
Nave que cruza a tela inteira escapa sem punição.
Acabar os fótons ou zerar o escudo encerra a partida.
O recorde fica guardado só na sessão.

Adaptações declaradas: a descrição pública confirma os
gráficos em tempo real, o placar na tela, a arma de
fótons e explodir a nave do Império, sem detalhar
pontos, vidas, tipos de nave nem controles. A mira
livre com o caça rebelde embaixo seguindo a mira, os
quatro tipos, as 20 cargas, o escudo de 3 pontos, o
escudo defletor que impede atirar, o nível com recarga
e o reparo são escolhas desta conversão. O ZX81 não
tinha som; os efeitos pelo AY-3-8910 são acréscimo
desta versão. Na SG6 o placar vai em letras de bloco,
a mensagem cobre temporariamente a fileira do caça e
o desenho é bem mais grosseiro.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **5/8/7/6** (joystick: esquerda/direita/cima/baixo)
  movem a **mira**.
- **S** **liga/desliga o escudo defletor**;
  **direção + fogo** também.
- **M**/espaço/**F** (joystick: **fogo** sozinho)
  disparam um **fóton** — só com o canhão livre.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **A** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte
(`src/star-wars-zx81.c`), cada uma com fita principal
**gaming** (`TLOAD`) e alternativa **BASIC**
(`LOAD` + `RUN`), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `star-wars-zx81.wav/.cas`, `star-wars-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `star-wars-zx81-mono.wav/.cas`, `star-wars-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `star-wars-zx81-sg6.wav/.cas`, `star-wars-zx81-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e os desenhos em blocos
coloridos, bem mais grosseiro que nas outras versões.
O **EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 13084 B / $341C (BASIC 12837 B / $35FA);
mono 12970 B / $33AA (BASIC 12723 B / $3588);
SG6 13534 B / $35DE (BASIC 13287 B / $37BC).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só os sprites que mudaram de posição ou
de estado são apagados e redesenhados a cada quadro).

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
roteiro nas três versões: título, ajuda, partida pelo
teclado (20 fótons, escudo 3, canhão livre), mira nas
quatro direções, escudo com S e tiro com escudo
recusado, baixar o escudo, mirar com realimentação da
RAM e explodir a primeira nave pontuando, próxima nave
entrando, levantar o escudo para escapar do fogo
inimigo sem perder ponto, ficar exposto e levar o tiro
no escudo, pausa com ENTER congelando o quadro, fim de
jogo ao acabar os fótons (estoque ajustado por poke só
para encurtar o roteiro), recomeço limpo, abandono com
A e, em máquina fresca, joystick (fogo começa,
I/Q/Y/1 miram, direção+fogo alterna o escudo, fogo
sozinho atira, ENTER pausa).
Resultado: **36/36 verificações em cada versão** (CG6,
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
