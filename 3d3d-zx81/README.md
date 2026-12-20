# 3D 3D! (ZX81) — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga
era *Black Widow*, mas as descrições públicas **não
confirmam edição ZX81**: *Black Widow* é o twin-stick
vetorial da Atari para fliperama (copyright de 1982,
lançado em fevereiro de 1983), em que uma aranha
defende a teia de insetos com dois joysticks de oito
direções, um para mover e outro para atirar; as
listas de plataformas trazem só Arcade, sem
conversões domésticas da época (depois só coletâneas
e o remake *Recharged*), nenhum ZX81. Como os outros
títulos da sequência 45 (Asteroids Deluxe, Battlezone
e Gravitar) já estavam ocupados, entra em seu lugar
**3D 3D!**, clássico ZX81 confirmado e ainda não
convertido: a lista de jogos do ZX81 registra
"3D 3D! 1981 DK'Tronics" e as descrições públicas
dizem que é o labirinto em primeira pessoa de Jeff
Minter dentro de um **cubo**, com **coordenadas e
mapa na tela**, **poços para subir e descer** entre
os níveis e o objetivo de achar a **saída no décimo
nível** do cubo. Fontes públicas consultadas:
<https://en.wikipedia.org/wiki/Black_Widow_(video_game)>
(plataforma Arcade, sem ZX81),
<https://retroexplore.com/game/471-black-widow>
(aranha, teia e dois joysticks no fliperama),
<https://en.wikipedia.org/wiki/List_of_ZX81_games>
(registro "3D 3D! 1981 DK'Tronics"),
<https://backloggd.com/u/Dubsy3D/review/5685385/>
(labirinto em primeira pessoa num cubo, poços para
cima/baixo, saída no décimo nível) e
<https://www.gamesasylum.com/2024/03/19/llamasoft-the-jeff-minter-story-review/>
(coordenadas e mapa na tela).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
o cubo, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 45 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você está dentro de um cubo-labirinto de **8×8 células
em 10 níveis**, visto em primeira pessoa: corredor com
parede de frente, aberturas laterais, teto e chão, e
buraco com escada no teto e/ou no chão quando a célula
tem **poço** para subir ou descer. O HUD mostra
**nível (1 a 10), coordenadas X/Y, direção** (norte,
leste, sul, oeste), passos, tempo e o número do
labirinto; o **mapa** do nível atual fica na tela o
tempo todo, com você em vermelho, poços marcados e a
saída assinalada no nível 10. Ache a **porta de saída
no canto do décimo nível** para sair do cubo: quanto
menos passos, tempo e batidas na parede, mais pontos
(recorde guardado na sessão). No título, **V** escolhe
o labirinto de **1 a 9** (cada um é gerado por semente
e sempre tem solução: o cubo inteiro é uma árvore de
passagens, sem célula isolada — ao contrário de
algumas partidas do original, que podiam nascer sem
saída). A mensagem na tela avisa quando há poço para
subir e/ou descer na célula atual.

Adaptações declaradas: as descrições públicas confirmam
o labirinto em primeira pessoa no cubo, as coordenadas,
o mapa, os poços entre níveis e a saída no décimo
nível. São escolhas desta conversão: o tamanho
**8×8×10**, os 9 labirintos por semente sempre
solúveis, a saída na célula do canto do nível 10, o
mapa mostrando **só o já explorado** (o resto fica em
branco até você passar), a pontuação por
passos/tempo/paredes, o relógio e os controles abaixo.
O ZX81 não tinha som; os efeitos pelo AY-3-8910 são
acréscimo desta versão. Na SG6 o placar vai em letras
de bloco, o mapa vira um elemento por célula e o
desenho é bem mais grosseiro. A vista redesenha a cada
passo ou virada (o mapa só nas células que mudaram e o
relógio só no HUD), então segure a tecla um instante
para o passo registrar.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **7** (joystick: cima) avança; **6** (joystick:
  baixo/Q) volta de costas; **5/8** (joystick:
  esquerda/direita) viram para a esquerda/direita.
- **M**/espaço/**F** (joystick: **fogo**) sobem pelo
  poço; **N** (joystick: **fogo+baixo**) desce.
- No título: **V** labirinto 1–9, **H** ajuda. Na
  partida: **ENTER** pausa/retoma, **A** abandona para
  o título.

## Versões e fitas

Três versões do mesmo fonte (`src/3d3d-zx81.c`), cada
uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `3d3d-zx81.wav/.cas`, `3d3d-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `3d3d-zx81-mono.wav/.cas`, `3d3d-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `3d3d-zx81-sg6.wav/.cas`, `3d3d-zx81-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e o corredor em blocos
coloridos, bem mais grosseiro que nas outras versões.
O **EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 15069 B / $3BDD (BASIC 14822 B / $3DBB);
mono 15107 B / $3C03 (BASIC 14860 B / $3DE1);
SG6 14618 B / $3A1A (BASIC 14371 B / $3BF8).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (vista só quando o jogador vira ou anda,
mapa só nas células que mudaram, relógio só no HUD).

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
roteiro nas três versões (na SG6 a tecla é segurada um
pouco mais, pois ela desenha mais devagar): título,
opção V de labirinto, ajuda, partida pelo teclado,
virar para os dois lados, bater na parede, avançar e
voltar seguindo as passagens reais lidas da RAM, poço
sobe com M e desce com N (posição ajustada por poke só
para encurtar o roteiro), pausa com ENTER congelando o
quadro, saída entrando pela passagem real do vizinho
da célula final, recomeço limpo, abandono com A e, em
máquina fresca, joystick (fogo começa e sobe o poço,
Y/1 viram, I avança, Q volta, fogo+Q desce o poço,
ENTER pausa).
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
