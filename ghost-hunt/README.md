# Ghost Hunt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 74 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **RimWorld**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: RimWorld é o simulador de colônia da Ludeon Studios (acesso antecipado em 2013, lançamento em 2018), para computadores e consoles modernos, sem edição para o ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido neste conjunto: **Ghost Hunt** (Personal Software Services, ZX81 16K, 1982), descrito publicamente como um labirinto de pontos perseguido por quatro fantasmas de comportamentos distintos, no espírito do Pac-Man. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

Coma **todos os 102 pontos** do labirinto (16×12, desenho próprio) fugindo dos **quatro fantasmas**: o vermelho persegue você, o rosa tenta emboscar à sua frente, o azul persegue mais devagar e o quarto é imprevisível e recua quando chega perto. Encostar num fantasma custa uma das **3 vidas** (os pontos já comidos ficam).

- Ponto = **10**, pastilha de poder (nos quatro cantos) = **50**.
- A pastilha deixa os fantasmas **assustados** por cerca de 10 segundos: comê-los nesse estado vale **200/400/800/1600** em cadeia, e o fantasma comido volta ao centro do labirinto.
- Limpar o labirinto rende **bônus de 500** e avança de nível, com os fantasmas um pouco mais rápidos. **Vida extra aos 2000 pontos.**
- **A** no título gira a velocidade dos fantasmas **1–3** (padrão 1). **H**: ajuda. **T**: volta ao título. **M/fogo** durante o jogo: pausa e retoma.

Adaptações declaradas: a descrição pública fixa o tema (labirinto, pontos, quatro fantasmas com comportamentos distintos); o labirinto, a pontuação, as pastilhas nos cantos, a cadeia de bônus, vidas, níveis, pausa e desenho são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K** sobe, **S** desce, **O** esquerda, **P** direita; **M** = pausa.
- **Joystick 1**: comece com o **fogo**; direções movem e **fogo** = pausa. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

A direção pedida fica guardada: aperte a próxima direção antes da esquina que o personagem vira assim que puder.

## Versões

Mesmo fonte (`src/ghost-hunt.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — só as peças que mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `ghost-hunt.wav/.cas`, `ghost-hunt-basic.wav/.cas` | 11488 / 11241 | $2DE0 / $2FBE |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `ghost-hunt-mono.wav/.cas`, `ghost-hunt-mono-basic.wav/.cas` | 11553 / 11306 | $2E21 / $2FFF |
| Blocos SG6 64×48 ($80=$60) | `ghost-hunt-sg6.wav/.cas`, `ghost-hunt-sg6-basic.wav/.cas` | 11372 / 11125 | $2D6C / $2F4A |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e mensagens vão em letras de bloco, e cada célula de bloco tem uma só cor. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (28 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, velocidade girando 1–2–3–1, ajuda, começo pelo teclado (nível 1, 3 vidas, 102 pontos), pausa e retomada, movimento nas quatro direções comendo ponto, **pastilha assustando os fantasmas**, **comer um fantasma assustado**, **morte por fantasma** perdendo vida e **limpeza completa do labirinto** em malha fechada (busca de caminho desviando dos fantasmas, sem pokes) avançando ao nível 2 com bônus e vida extra; pelo joystick (incluindo Q como baixo) movimento nas quatro direções, pausa pelo fogo e chegada à pastilha. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
