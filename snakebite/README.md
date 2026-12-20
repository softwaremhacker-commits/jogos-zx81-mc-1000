# SNAKEBITE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 46 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Chuckie Egg → Snakebite

A sequência 46 pedia *Chuckie Egg*, mas **nenhuma edição ZX81
dele se confirmou** nas descrições públicas consultadas: as
plataformas confirmadas são ZX Spectrum, BBC Micro, Dragon,
Acorn Electron, Commodore 64, MSX, Einstein, Amstrad CPC,
Atari 8-bit, Amiga, Atari ST e IBM PC (o autor aprendeu a
programar no ZX81, mas o jogo nasceu no Spectrum). No lugar
entra **Snakebite**, clássico com edição ZX81 confirmada e
ainda não convertido (conferido na lista do repositório e sem
repetir os demais da sequência 46 — Lunar Jetman, Atic Atac e
Bruce Lee): jogo em código de máquina da **Cassette Four de
Michael Orwin** (1982, 16K), descrito nos anúncios da
*Sinclair User* como *"Eat the snake before it eats you.
Variable speed (very fast at top speed)"* — coma a cobra antes
que ela coma você, com velocidade variável — e na resenha da
mesma revista como um jogo de perseguição original, ajustável
pelo jogador.

## O jogo

Regras próprias a partir dessa descrição. Arena de **20×16
casas**; a **cabeça da cobra persegue você** (e desvia para um
ovo se ele estiver mais perto dela). **Pisar no corpo morde um
pedaco**: a cobra encurta um segmento, **+50 pontos**, com uma
pausa curta entre mordidas. Reduzir a cobra a **9 pedacos**
limpa a rodada, com bônus de **200 + 50 por rodada**. **Ovos**
surgem na arena de tempos em tempos: você comendo vale
**+100**; a cabeça comendo faz a cobra **crescer**, e ela
também cresce devagar com o tempo — demorar demais enche a
arena. A cobra começa com **16 pedacos** na rodada 1 e **2 a
mais por rodada** (teto 28), andando mais rápido a cada duas
rodadas; **pedras** que bloqueiam você e a cobra aparecem a
partir da rodada 2. São **3 vidas**, vida extra a cada **5000**
pontos; se a cabeça encostar em você, perde uma vida e a
rodada recomeça. Placar, vidas, recorde, rodada e tamanho da
cobra no cabeçalho, com barra do tamanho da cobra sob a arena.

A **velocidade é ajustável no título** (tecla `A`, 1 a 3),
como o "variable speed" do anúncio: ela acelera você e a
cobra juntos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a velocidade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `O`/`P` esquerda/direita, `I` cima, `A` baixo
  (também `5`/`8`/`7`/`6`); `M` ou espaço segurado **corre**
  (dash).
- **Joystick 1:** direções andam (baixo é a linha do `Q`),
  fogo segurado corre.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `snakebite.wav/.cas`, `snakebite-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `snakebite-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `snakebite-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): placar e rodapé
são desenhados em letras de bloco e cada casa tem 2×2
elementos amostrados do desenho 6×6. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio
do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `snakebite.bin` | 10975 | $2BDF |
| `snakebite-basic.bin` | 10728 | $2DBD |
| `snakebite-mono.bin` | 11027 | $2C13 |
| `snakebite-mono-basic.bin` | 10780 | $2DF1 |
| `snakebite-sg6.bin` | 10734 | $2AEE |
| `snakebite-sg6-basic.bin` | 10487 | $2CCC |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas do original são curtas (o anúncio e
  uma linha de resenha); arena, tamanhos, pontuações, ovos,
  pedras, dash e ritmos são valores próprios desta conversão,
  fiéis à ideia confirmada — perseguição mútua e velocidade
  ajustável pelo jogador.
- A cabeça persegue por caminho guloso (menor distância,
  desviando de pedras e do próprio corpo); não é busca de
  caminho completa, então às vezes ela se enrola no próprio
  corpo — parte do jogo.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só as casas que mudam; o desenho inicial da
  rodada redesenha a grade).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
velocidade 2→3→1→2, ajuda, início pelo teclado com 3 vidas,
rodada 1 e cobra de 16, cabeça perseguindo, andar `O`/`P`/
`I`/`A`, correr com `M`, um piloto BFS (só observa variáveis
e aperta teclas na matriz; mira a cauda, foge da cabeça e
recua após cada mordida) mordendo o corpo até limpar a
rodada 1 e chegar à rodada 2 (cobra de 18, pedras), em
máquina fresca um piloto suicida perseguindo a cabeça até
acabarem as 3 vidas (fim de jogo), volta ao título e, em
outra máquina fresca, início pelo fogo do joystick, andar
pelas direções do joystick com `Q` como baixo descendo e
fogo correndo — **29/29 verificações em cada versão** (CG6,
RG6 e SG6), com previews de título e de jogo gerados do
próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
