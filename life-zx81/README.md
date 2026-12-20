# Life — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 72 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Celeste**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Celeste é o jogo de plataforma da série iniciada no Pico-8 (2018, depois computadores e consoles modernos); no ZX Spectrum há *Marie Celeste* (Atlantis, 1984), que é outro jogo. Escolheu-se outro título ZX81 confirmado e ainda não convertido neste conjunto (só havia `fastlife`): **Life**, o autômato celular de John Horton Conway (1970), cuja edição ZX81 consta da Cassette 4 de Michael Orwin (16K, código de máquina, anunciada como "versão ZX81 do jogo bem conhecido", ao lado de ZX-Scramble, Gunfight, Invaders, Galaxy Invaders e Snakebite). Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir das regras públicas.

## Como jogar

As regras são as clássicas **B3/S23**, aplicadas a todas as células ao mesmo tempo a cada geração:

- célula **morta** com exatamente **3** vizinhos vivos **nasce**;
- célula **viva** com **2 ou 3** vizinhos **sobrevive**;
- nos outros casos, a célula morre (solidão ou superpopulação) ou continua morta.

A grade tem **56×32** células e é **toroidal**: o que sai por uma borda entra pela oposta (um glider atravessa a tela e volta). Células recém-nascidas aparecem em cor de destaque; as que sobrevivem, na cor comum. O placar mostra geração, população, velocidade e padrão.

Você começa **em pausa**, no editor, com o padrão 1 (glider, blinker, bloco e nave leve). Mova o cursor piscante e desenhe à vontade — inclusive com o jogo rodando:

- **Toque curto** de fogo/**M**: liga/desliga a célula sob o cursor.
- **Segurar** fogo/**M** (ou tecla **G**): roda/pausa.
- **V**: avança uma geração na pausa. **C**: limpa a grade. **R**: sopa aleatória.
- **N**: gira os 4 padrões — 1 glider+blinker+bloco+nave leve, 2 R-pentomino, 3 acorn, 4 canhão de gliders de Gosper.
- **A**: gira a velocidade **1–4** (padrão 2; no título também). **H**: ajuda. **T**: volta ao título.

Adaptações declaradas: a descrição pública da edição ZX81 fixa o jogo (Life em código de máquina para 16K); grade toroidal de 56×32, editor com cursor, padrões, sopa aleatória, velocidades e desenho são desta conversão. Não há fim de jogo: Life roda até você pausar, limpar ou trocar o padrão. O cálculo de cada geração em C limita o ritmo a cerca de uma geração por segundo nas velocidades altas — é o preço da grade grande em 16 KB.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K** sobe, **S** desce, **O** esquerda, **P** direita; **M** toque curto = célula, segurar = roda/pausa. As teclas G/V/C/R/N/A/T funcionam nos dois modos.
- **Joystick 1**: comece com o **fogo**; direções movem o cursor e o **fogo** toque curto = célula, segurar = roda/pausa. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/life.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — numa geração só as células que mudaram são redesenhadas, mais o cursor —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `life.wav/.cas`, `life-basic.wav/.cas` | 12914 / 12667 | $3372 / $3550 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `life-mono.wav/.cas`, `life-mono-basic.wav/.cas` | 12987 / 12740 | $33BB / $3599 |
| Blocos SG6 64×48 ($80=$60) | `life-sg6.wav/.cas`, `life-sg6-basic.wav/.cas` | 12844 / 12597 | $332C / $350A |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e mensagens vão em letras de bloco. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (31 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, velocidade girando 2–3–4–1–2, ajuda, começo pelo teclado em pausa com população 21, cursor nas quatro direções, toque ligando e apagando célula, **G rodando** com gerações/nascimentos/mortes avançando e população na faixa esperada, pausa, **C limpando**, um **blinker montado à mão** célula a célula e girado com **V** (2 nascimentos e 2 mortes por passo, população 3), sopa aleatória com população > 40, padrão 2 (R-pentomino, população 5); pelo joystick (incluindo Q como baixo) cursor, toque de fogo ligando/apagando célula e **segurar o fogo para rodar e pausar**. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
