# Tron — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 43 do conjunto **ZX 81 - MC 1000**.

## Confirmação da edição ZX81

**Tron** tem edição ZX81 confirmada em descrições públicas: **Tron Trails**, de Andy Rea, consta da página de software ZX81 da RWAP como jogo baseado no filme Tron — pilotar a moto de luz deixando um rastro de luz atrás de si; o primeiro jogador que bate no rastro morre; encurralar o computador antes que ele encurrale você. Também consta **Game of Tron** (2020, ZX81 1K) nas listas públicas de jogos do ZX81. As regras recriadas vêm dessas descrições: arena fechada, moto do jogador contra motos do computador, rastro sólido permanente, bater em parede, rastro ou outra moto mata, e o rastro da moto destruída desaparece. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Arena**: grade fechada de 28×36 células. Sua moto (amarela) avança sem parar deixando um **rastro sólido**; as motos do computador fazem o mesmo.
- **Bater mata**: parede, qualquer rastro (o seu inclusive) ou outra moto. Não dá para inverter a direção de uma vez. Bater de frente com uma moto do computador mata os dois.
- **Encurrale o computador**: quando uma moto do computador bate, ela some **e o rastro dela desaparece** (200 pontos). Derrubar todas vence a rodada: **500 pontos** e o próximo nível começa.
- **Níveis**: cada vitória sobe o nível — motos mais rápidas, computador mais esperto (erra menos) e mais motos: 1 no nível 1, 2 a partir do nível 3, 3 a partir do nível 5. Sobreviver também pontua (2 pontos por passo).
- **Vidas**: bater tira uma das **3 vidas** e a rodada recomeça no mesmo nível; vida extra aos 5000 pontos. No título, **D** escolhe o nível inicial de 1 a 8. **M**/fogo joga de novo no fim, **X** volta ao título.
- **Turbo** (adaptação declarada): segurar o fogo acelera sua moto — útil para fechar o cerco, arriscado perto dos rastros.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**O** esquerda, **8**/**P** direita, **7** cima, **6** baixo; **M** ou espaço segurado = turbo. **H** ajuda no título, **D** nível inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções viram a moto, fogo segurado = turbo. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/tron-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental redesenhando só as cabeças novas, os rastros que somem e o placar, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `tron-zx81.wav/.cas`, `tron-zx81-basic.wav/.cas` | 12939 / 12692 | $338B / $3569 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `tron-zx81-mono.wav/.cas`, `tron-zx81-mono-basic.wav/.cas` | 13003 / 12756 | $33CB / $35A9 |
| Blocos SG6 64×48 ($80=$60) | `tron-zx81-sg6.wav/.cas`, `tron-zx81-sg6-basic.wav/.cas` | 12915 / 12668 | $3373 / $3551 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, cada célula vira um bloco 2×1 e a cor é por byte de 2×3 elementos, então um rastro vizinho pode ficar tingido por um instante (clash de cor do MC6847). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (moto de luz, rastro, primeiro a bater morre, encurralar o computador); a arena 28×36, os pontos, as 3 vidas, a vida extra, a progressão de níveis com até 3 motos, a contagem "PREPARE/VAI" e o turbo são desta conversão, declarados como adaptação.
- O computador escolhe a direção pelo espaço livre à frente e dos lados, com erro ocasional nos níveis baixos — sem busca de caminho completa, pode se encurralar sozinho às vezes (faz parte do jogo).
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (32 verificações cada, verde): título, ajuda, D girando o nível inicial, início pelo teclado, moto avançando e deixando rastro, virar nas quatro direções, não inverter, turbo, bater na parede tirando vida, moto do computador batendo com o rastro desaparecendo, vencer a rodada subindo de nível e pontuando, pausa pelo ENTER, fim de jogo sem vidas, recomeço, X e início/viradas nas direções/turbo pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
