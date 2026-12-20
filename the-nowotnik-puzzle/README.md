# The Nowotnik Puzzle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 68 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Cyberpunk 2077**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Cyberpunk 2077 é o RPG da CD Projekt Red (2020, PlayStation 4, Windows, Xbox One e sucessores), sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido: **The Nowotnik Puzzle** (Phipps Associates, ZX81 16K, 1982; resenhas em *ZX Computing*, fev/1984, e *Personal Computer News*, mai/1983, e ficha na Sinclair Library). As descrições públicas detalham o núcleo recriado aqui: puzzle de blocos deslizantes, "um Rubik em duas dimensões" — o começo e o fim são quatro grandes quadrados coloridos; o computador embaralha com uma seleção aleatória dos oito movimentos possíveis e o jogador usa os mesmos oito movimentos (teclas 1 a 8, com números e indicações na tela) para recompor os quatro quadrados no arranjo original; cada movimento desliza uma metade do tabuleiro ao longo do seu lado maior, e a peça que sai por um lado reaparece no lado oposto; quatro níveis de dificuldade, do mais simples (cada quadrado dividido em 4, 16 peças) ao mais difícil (cada quadrado dividido em 144, 576 peças). Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessas descrições.

## Como jogar

- O tabuleiro começa resolvido — verde em cima à esquerda, amarelo em cima à direita, azul embaixo à esquerda, vermelho embaixo à direita — e o computador o **embaralha** com movimentos aleatórios (nunca nasce resolvido).
- **Teclas 1 a 8** deslizam uma metade do tabuleiro: **1/3** metade esquerda sobe/desce, **2/4** metade direita sobe/desce, **5/7** metade de cima para a esquerda/direita, **6/8** metade de baixo para a esquerda/direita. O que sai por um lado volta pelo outro. Pares inversos: 1↔3, 2↔4, 5↔7, 6↔8.
- **Objetivo:** recompor os quatro grandes quadrados no arranjo original, no menor número de movimentos. O HUD mostra nível, movimentos, tempo e o movimento selecionado.
- **Níveis** (tecla **D** no título): 1 = 4×4 (16 peças), 2 = 8×8 (64), 3 = 16×16 (256), 4 = 24×24 (576). No título, **H** abre a ajuda.
- **U** desfaz o último movimento, **R** reembaralha no mesmo nível, **X** volta ao título.
- Adaptações declaradas: os tamanhos intermediários dos níveis (8×8 e 16×16 entre o 4×4 e o 24×24 das descrições), a quantidade de movimentos do embaralhamento (6/10/16/24 por nível), a atribuição exata das teclas 1–8 às metades e sentidos, o desfazer, o reembaralhar, o cronômetro, o placar (nível×1000 − movimentos×10 − segundos) e os controles de joystick são desta conversão; o núcleo confirmado é o dos quatro quadrados, oito movimentos de metade com volta pela borda, teclas 1–8 e quatro níveis de 16 a 576 peças.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **1** a **8** executam os movimentos, **U** desfaz, **R** reembaralha, **X** volta ao título.
- **Joystick 1**: comece com o **fogo**; esquerda/direita escolhem o movimento anterior/seguinte (1–8), cima/baixo saltam dois movimentos e o **fogo** executa o movimento escolhido, mostrado no HUD. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/the-nowotnik-puzzle.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só a metade movida e o HUD são redesenhados —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `the-nowotnik-puzzle.wav/.cas`, `the-nowotnik-puzzle-basic.wav/.cas` | 10405 / 10158 | $29A5 / $2B83 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `the-nowotnik-puzzle-mono.wav/.cas`, `the-nowotnik-puzzle-mono-basic.wav/.cas` | 10687 / 10440 | $2ABF / $2C9D |
| Blocos SG6 64×48 ($80=$60) | `the-nowotnik-puzzle-sg6.wav/.cas`, `the-nowotnik-puzzle-sg6-basic.wav/.cas` | 10698 / 10451 | $2ACA / $2CA8 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na CG6 a peça azul leva um ponto amarelo no centro para não sumir no fundo azul. Na monocromática os quatro quadrados viram quatro padrões (preto, listras verticais, listras horizontais, branco com moldura). Na SG6 o A/S é global, sem mistura de texto com blocos: o tabuleiro fica à esquerda com o placar em letras de bloco na lateral; nos níveis 1–3 a célula alinha com o byte de cor SG6 (2×3 elementos) e a cor é exata, e no nível 4 (24×24) cada célula 2×2 vira um padrão amarelo distinto (cheio, topo, esquerda, ponto), pois não cabe cor por célula. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (quatro quadrados, oito movimentos de metade com volta pela borda, teclas 1–8, quatro níveis de 16 a 576 peças, embaralhamento aleatório); tamanhos intermediários, quantidade do embaralhamento, atribuição das teclas, desfazer/reembaralhar, cronômetro, placar e joystick são desta conversão, declarados como adaptação.
- O desfazer guarda até 256 movimentos; o placar espelhado é o placar do HUD.
- Som apenas efeitos curtos pelo AY-3-8910.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título com os quatro quadrados, ajuda, D girando o nível de 1 a 4, começo pelo teclado no nível 2 embaralhado e não resolvido com as contagens de cor certas, movimento 1 e seu inverso 3 recompondo o quadro, desfazer duas vezes até o início e desfazer sem histórico, pares 5/7, 6/8 e 2/4 deslizando e voltando, reembaralhar com R, X ao título — tudo sem pokes —, vitória recompondo os quadrados com o movimento inverso (quadro resolvido posto por poke de cenário, como posicionar um inimigo nos outros smokes do conjunto), jogar de novo, X e começo/seleção nas quatro direções/fogo executando movimento e inverso pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
