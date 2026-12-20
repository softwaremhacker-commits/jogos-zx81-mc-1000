# PAC-MAN — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 40 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho, som ou labirinto do original foi copiado — o
labirinto é próprio desta conversão.

## Edição ZX81 confirmada

*Pac-Man* teve edição ZX81 confirmada em descrições públicas:
**Pacman** (2014, Paul Farrow, ZX81 16K) consta do catálogo
público de software Sinclair, e a página do autor descreve a
versão de ROM de 8K — originalmente chamada "ZX81 Pacman" e que
roda no ZX81 — com as regras: labirinto de 24×31, comer todos
os **pontos (1 pt)**, **quatro fantasmas** perseguindo, **três
vidas**, quatro **pílulas de poder** nos cantos (**10 pts**) que
invertem a caça por um tempo (fantasma **100/200/400/800**, os
**olhos voltam à jaula**), **bônus em dinheiro** abaixo da jaula
por pouco tempo (**$ 30, libra 50, ? aleatório**), **túneis
laterais**, **vida extra a cada 10.000**, **vitória aos
100.000** e, limpo o labirinto, novo labirinto igual com a
pílula **mais curta**. É edição distinta de *Byte-Man*,
*Puckman*, *Gobbleman* e *Monster Muncher*, já convertidos
neste conjunto — sem troca de título.

## O jogo

Labirinto próprio de **19×17** com **141 pontos** (incluindo as
4 pílulas), jaula central com porta (fantasmas saem em tempos
escalonados), túnel na fileira do meio e bônus abaixo da jaula
após 60 pontos comidos. Cada fantasma tem alvo próprio: um vai
direto ao comilão, um mira à frente dele, um alterna canto e
caça e um é tímido e foge de perto. Com a pílula, os fantasmas
fogem, o comilão anda mais depressa e a cadeia vale
100/200/400/800; os olhos voltam à jaula e renascem. Movimento
casa a casa com **direção enfileirada** (aperte antes da
esquina). Placar, vidas, nível, recorde e pontos restantes no
cabeçalho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `M`, espaço ou ENTER começa pelo **teclado**; o
  **fogo do joystick** começa pelo joystick; `H` ajuda.
- **Teclado:** `I`/`A` e `O`/`P` (ou `7`/`6` e `5`/`8`) enfileiram
  a direção do comilão.
- **Joystick 1:** direções enfileiram a direção.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `pac-man.wav/.cas`, `pac-man-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `pac-man-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `pac-man-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): painel e cabeçalho
são desenhados em letras de bloco e cada casa tem 2×2 elementos
alinhados à largura do byte semigráfico (o byte cobre 2×3, por
isso ponto e parede dividem o azul e os vizinhos verticais são
redesenhados para restaurar a cor). **O EMU1000 não renderiza
SG6**; essa versão foi conferida no harness próprio do smoke
test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `pac-man.bin` | 15102 | $3BFE |
| `pac-man-basic.bin` | 14855 | $3DDC |
| `pac-man-mono.bin` | 15396 | $3D24 |
| `pac-man-mono-basic.bin` | 15149 | $3F02 |
| `pac-man-sg6.bin` | 14486 | $3996 |
| `pac-man-sg6-basic.bin` | 14239 | $3B74 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`
(a margem mais apertada é a do mono-BASIC: 254 bytes).

## Adaptações e limites

- **Labirinto próprio 19×17** em vez do 24×31 da edição ZX81:
  a tela do MC-1000 não comporta 24×31 legível nos três modos
  de vídeo. Regras e pontuação são as das descrições públicas.
- Movimento **casa a casa** com direção enfileirada, em vez de
  movimento contínuo por pixel; fantasmas com alvos próprios
  por personalidade e um toque de aleatoriedade.
- O bônus aparece **após 60 pontos comidos** (na descrição é
  "ao acaso"), dura ~15 s e a libra é desenhada como `#`.
- Placar em `long` para caber a vitória aos 100.000; vida extra
  a cada 10.000 e pílula mais curta a cada labirinto limpo.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só as casas que mudam, vizinhos verticais no SG6 e o
  cabeçalho).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, ajuda, início pelo
teclado com 3 vidas e 141 pontos, comilão andando e comendo
pontos, subida e viradas com `I`/`O`/`A`, pílula do canto
ligando o poder, um piloto BFS (só observa variáveis e aperta
teclas na matriz) comendo até o bônus aparecer abaixo da jaula
e coletando o bônus, abandono com `T` e, em máquina fresca,
início pelo fogo do joystick com `Q` como baixo, `Y`/`1`
andando e `I` como cima — **21/21 verificações em cada versão**
(CG6, RG6 e SG6), com previews de título e de jogo gerados do
próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Limpeza do labirinto, fim de jogo, vida extra e vitória
aos 100.000 estão implementados mas não foram exercitados pelo
roteiro. Isso só o teste na máquina/emulador do usuário
confirma.
