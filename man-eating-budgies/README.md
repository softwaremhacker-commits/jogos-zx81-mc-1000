# Man-Eating Budgies — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 50 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: California Games → Man-Eating Budgies

O título pedido para esta posição da sequência 50 era **California Games**, mas não se confirmou edição ZX81 dele em descrições públicas: California Games (Epyx, 1987) consta para Commodore 64, Apple II, ZX Spectrum, Amstrad CPC, MSX, Atari 2600, Amiga, NES, Master System e outros, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 50, sem repetir nenhum dos 196 anteriores nem os outros pedidos da sequência 50 — Summer Games, Winter Games e World Games): **Man-Eating Budgies**.

**Man-Eating Budgies** consta como edição ZX81 em descrições públicas: um dos 11 jogos do pacote **1K Games** da Artic Computing para o ZX81 sem expansão (resenha na *Sinclair User* de junho de 1982): você fica no topo da tela, os periquitos sobem a tela e é preciso desviá-los enquanto coleta os ovos deles. As regras recriadas vêm dessa descrição. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **A gaiola**: você (o tratador) começa no **topo** e anda pela gaiola inteira; os **periquitos** nascem embaixo e **sobem a tela** batendo as asas, às vezes derivando para a sua coluna. Encostar num periquito custa uma vida (3 vidas).
- **Ovos**: 3 ovos piscando nos galhos por vez; coletar vale **50 pontos** e outro ovo aparece. Junte **8 ovos** para fechar o nível (+200). Ovo esquecido por muito tempo **choca** e vira outro periquito na gaiola.
- **Semente**: o fogo joga uma semente no periquito mais próximo (a até 4 casas), que fica **atordoado** embaixo por um tempo (+25). Você começa com 3 sementes, ganha 1 a cada 4 ovos e +2 por nível.
- **Níveis**: são **5 níveis**; a cada um os periquitos ficam mais numerosos e rápidos. Vencer os 5 limpa a gaiola, com bônus de 100 por vida restante. No título, **D** escolhe a dificuldade de 0 a 20, de 5 em 5 (periquitos mais rápidos e numerosos — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** esquerda/direita, **7**/**6** cima/baixo, **M** ou espaço joga a semente. **H** ajuda no título, **D** dificuldade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem o tratador, fogo joga a semente. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/man-eating-budgies.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — células do tratador, dos periquitos e dos ovos piscando —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `man-eating-budgies.wav/.cas`, `man-eating-budgies-basic.wav/.cas` | 12569 / 12322 | $3219 / $33F7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `man-eating-budgies-mono.wav/.cas`, `man-eating-budgies-mono-basic.wav/.cas` | 12601 / 12354 | $3239 / $3417 |
| Blocos SG6 64×48 ($80=$60) | `man-eating-budgies-sg6.wav/.cas`, `man-eating-budgies-sg6-basic.wav/.cas` | 12892 / 12645 | $335C / $353A |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (você no topo da tela, periquitos subindo, desviar enquanto coleta os ovos); a gaiola com galhos, 3 ovos por vez, cota de 8 por nível, ovo que choca, a semente que atordoa, 3 vidas, os 5 níveis, a dificuldade de 0 a 20 de 5 em 5 e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (34 verificações cada, verde): título, ajuda, D girando a dificuldade, começo pelo teclado no topo da gaiola, andar nas quatro direções, grade bloqueando, periquito subindo a tela sozinho, coletar ovo, ovo esquecido chocando, semente atordoando e gastando, pausa pelo ENTER, contato tirando uma vida, cota de ovos avançando de nível, vencer os 5 níveis, recomeço, morte na última vida, X e começo/andar nas quatro direções/fogo pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
