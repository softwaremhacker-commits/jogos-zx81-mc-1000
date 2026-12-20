# GOBBLEMAN — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 34 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: The Wizard's Warriors não é ZX81

O título pedido para esta vaga, *The Wizard's Warriors*, **não
teve edição ZX81** nas descrições públicas: é um jogo de **ZX
Spectrum 48K** (Abersoft, 1983; relançado pela Mastertronic como
*Wizard's Warrior*), clone de *Wizard of Wor* nas criptas do
mago Cinslair. Por isso foi substituído, conforme a regra do
conjunto, por outro clássico ZX81 confirmado e ainda não
convertido: **Gobbleman**.

## Edição ZX81 confirmada

*Gobbleman* teve edição ZX81 confirmada em descrições públicas:
**Artic Computing, 1982, ZX81** (lista de jogos ZX81; resenhas
da época da versão ZX81 ao lado de *Namtir Raiders*, £3.95; a
versão Spectrum veio depois, "a Artic produziu primeiro
Gobbleman para o ZX81"). Regras das descrições públicas: é a
versão da Artic do Pac-Man — percorrer o labirinto assombrado
**comendo os pontos de comida** até ser comido por um fantasma;
ao comer uma **estrela mágica** (*magic star* / power pill),
pode **vingar-se dos fantasmas por um tempo curto**. As resenhas
registram ainda: **sem fruta de bônus** e **sem jaula central**
dos fantasmas.

## O jogo

Labirinto de 20×14 casas com **119 pontos e 4 estrelas mágicas**
nos cantos, túnel lateral que atravessa para o outro lado e
**4 fantasmas** com alvos diferentes (persegue, embosca à
frente, flanqueia pelo lado oposto e patrulha), sem jaula: eles
partem do centro do labirinto. Você anda sem parar na direção
encarada; a direção pedida fica guardada e é tomada na primeira
abertura. Ponto vale **10**, estrela **50** e assusta os
fantasmas por cerca de 8 segundos (eles fogem e ficam verdes na
versão colorida); fantasma comido nesse tempo vale **200, 400,
800, 1600** em cadeia e renasce no centro. São **3 vidas**;
comer todos os pontos e estrelas sobe de nível, com fantasmas
mais rápidos a cada nível (e vida extra a cada 3 níveis, até 5).
Sem fruta, como no original descrito. O recorde guarda a melhor
pontuação da sessão.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `M`, espaço ou ENTER começa pelo **teclado**; o
  **fogo do joystick** começa pelo joystick; `H` ajuda.
- **Teclado:** `O`/`P` esquerda/direita (também `5`/`8`), `I`
  sobe (também `7`), `A` desce (também `6`). A direção pedida
  fica guardada até abrir caminho.
- **Joystick 1:** direções pedem a virada do mesmo jeito.
- **ENTER** pausa/retoma, **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `gobbleman.wav/.cas`, `gobbleman-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `gobbleman-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `gobbleman-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): o placar é desenhado
em letras de bloco e cada casa do labirinto vira um bloco de
3×2 elementos, então vizinhos podem compartilhar cor. **O
EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `gobbleman.bin` | 11442 | $2DB2 |
| `gobbleman-basic.bin` | 11195 | $2F90 |
| `gobbleman-mono.bin` | 11481 | $2DD9 |
| `gobbleman-mono-basic.bin` | 11234 | $2FB7 |
| `gobbleman-sg6.bin` | 11675 | $2E9B |
| `gobbleman-sg6-basic.bin` | 11428 | $3079 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- O desenho do labirinto (20×14, 119 pontos, 4 estrelas,
  túnel), os valores (ponto 10, estrela 50, fantasma
  200/400/800/1600 em cadeia, susto de ~8 s, 3 vidas, vida
  extra a cada 3 níveis) e a inteligência dos fantasmas
  (quatro alvos, sem inverter a marcha salvo beco, um toque
  de acaso) são a interpretação desta conversão onde as
  descrições públicas são omissas; o que elas afirmam — comer
  pontos fugindo dos fantasmas, estrela mágica que permite a
  vingança por tempo curto, sem fruta e sem jaula — foi
  seguido. O esquema de teclas do original (fileiras inteiras
  por direção) foi trocado pelo padrão do conjunto
  (`O`/`P`/`I`/`A` e joystick).
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só as casas que mudam são redesenhadas).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
dirigindo pelo labirinto e digitando as direções de verdade:
título, ajuda, início pelo teclado, movimento nas quatro
direções, pontos comidos, pausa, túnel atravessando para o
outro lado, estrela mágica assustando os fantasmas, fantasma
comido, último ponto subindo de nível, fantasma tirando vida,
fim de jogo sem vidas, nova partida e, em máquina fresca,
início e as quatro direções pelo joystick —
**31/31 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. Posições são forçadas por poke apenas
para encurtar o encontro com o fantasma, a morte e o fim de
nível (`dots_left`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
