# Deflexx — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 41 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Galaga → Deflexx

O título pedido para esta vaga era **Galaga**, mas não se confirmou edição ZX81 de Galaga em descrições públicas: as buscas só encontram o arcade de 1981, edições de outras máquinas e, no ZX81, **Galaxians** (Artic Computing, 1982) — que já foi convertido neste conjunto, assim como QS Invaders. Sem edição ZX81 distinta confirmada, a vaga foi trocada por outro clássico ZX81 confirmado e ainda não convertido: **Deflexx** (DK'Tronics, 1981; consta da lista pública de jogos do ZX81), a versão ZX81 do Deflex de Jeff Minter (Llamasoft), também lançado para PET/VIC-20/ZX Spectrum. As regras recriadas vêm das descrições públicas: bola ricocheteando só em direções cardinais, rebatendo a 180 graus nas bordas; botão faz surgir um defletor (`/` ou `\`) na posição da bola, desviando-a de 90 graus; o defletor fica na tela e inverte toda vez que a bola bate nele; o objetivo é guiar a bola até o alvo colocado ao acaso, marcando pontos e surgindo um novo alvo com os defletores permanecendo; perde-se se um alvo não for tocado dentro do limite de tempo. A versão original (PET/VIC-20/ZX81) tem um alvo de cada vez e uma fase única sem fim. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Bola**: anda sozinha pelo campo de 28×36 células, só na horizontal ou na vertical, rebatendo a 180 graus nas bordas.
- **Defletores**: apertar um botão põe um defletor na célula atual da bola e a desvia de 90 graus na hora. `/` manda: direita→cima, cima→direita, esquerda→baixo, baixo→esquerda. `\` manda: direita→baixo, baixo→direita, esquerda→cima, cima→esquerda.
- **Permanência e inversão**: o defletor fica na tela para sempre (até o fim da partida), forçando trajetórias cada vez mais complexas — e **inverte** (`/` vira `\` e vice-versa) toda vez que a bola bate nele, inclusive na batida da colocação (o defletor que você vê já é o invertido). Não dá para pôr defletor numa célula que já tem um.
- **Alvo e tempo**: toque o alvo antes de a barra de tempo acabar: **100 pontos + 5 por segundo restante**, surge outro alvo ao acaso e o tempo renova, com os defletores permanecendo. Se o tempo estourar, fim de jogo.
- **Nível**: a cada 5 alvos a bola acelera e o tempo por alvo encolhe (de 32 s no nível 1 até o mínimo de 18 s). No título, **D** escolhe o nível inicial de 1 a 8. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **O** ou **7** (ou **5**) põe `/`; **P** ou **6** (ou **8**) põe `\`. **H** ajuda no título, **D** nível inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Esquerda/cima/fogo põem `/`; direita/baixo põem `\`. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/deflexx-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental redesenhando só bola, defletor alterado, alvo e barra de tempo, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `deflexx-zx81.wav/.cas`, `deflexx-zx81-basic.wav/.cas` | 10399 / 10152 | $299F / $2B7D |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `deflexx-zx81-mono.wav/.cas`, `deflexx-zx81-mono-basic.wav/.cas` | 10439 / 10192 | $29C7 / $2BA5 |
| Blocos SG6 64×48 ($80=$60) | `deflexx-zx81-sg6.wav/.cas`, `deflexx-zx81-sg6-basic.wav/.cas` | 10310 / 10063 | $2946 / $2B24 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, cada célula vira um bloco 2×1 e `/` × `\` se distinguem pela cor (amarelo × vermelho). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- Campo em grade de células (28×36); a bola anda célula a célula, sem movimento livre pixel a pixel.
- Pontuação (100 + bônus de tempo), tempos por alvo e aceleração a cada 5 alvos são desta conversão — as descrições públicas não fixam esses números; a estrutura (um alvo, fase única sem fim, defletores permanentes que invertem) é a do original.
- Sem paredes pré-colocadas nem alvos múltiplos das versões posteriores do Deflex; só a mecânica da edição ZX81.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (25 verificações cada, verde): título, ajuda, D girando o nível inicial, início pelo teclado, bola andando sozinha na horizontal, O pondo `/` e desviando para cima, P pondo `\` e desviando para a esquerda, alvo tocado pontuando e renovando, defletor existente invertendo na batida, borda rebatendo a 180 graus, pausa pelo ENTER, tempo esgotado encerrando o jogo, recomeço, X e início/defletores pelo joystick (esquerda e direita). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
