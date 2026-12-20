# Treasure Quest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 53 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: The Way of the Exploding Fist → Treasure Quest

O título pedido para esta posição da sequência 53 era **The Way of the Exploding Fist**, mas não se confirmou edição ZX81 dele em descrições públicas: The Way of the Exploding Fist (Beam Software / Melbourne House, 1985) consta para Commodore 64, ZX Spectrum, Amstrad CPC, BBC Micro, Acorn Electron e Commodore 16, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 53, sem repetir os 208 anteriores nem os outros pedidos da sequência 53 — International Karate, Barbarian e IK+): **Treasure Quest**.

**Treasure Quest** consta como edição ZX81 em descrições públicas: jogo brasileiro de Tadeu Curinga da Silva, originalmente "Em busca dos tesouros", lançado em 1986 para o Sinclair ZX81 (e clones brasileiros como TK-82C/TK-85), aventura de selva inspirada em Pitfall com 313 telas desenhadas à mão — pular pedras rolantes, fogueiras e cobras, balançar em cipós sobre abismos e rios e pular nas cabeças dos crocodilos, em busca dos tesouros, com morte a cada passo em falso. As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- Selva de **32 telas em anel** (adaptação: o original tinha 313), uma tela por vez, saindo pelas bordas — direita avança (+10 pontos), esquerda volta. Em sete telas há um **saco de tesouro** sobre um tronco: coletar os **7 tesouros** (500 pontos cada) vence, com bônus de tempo e vidas.
- Perigos por tela: **pedra rolante**, **cobra** que desliza, **fogueira**, **escorpião** que persegue, **rio** atravessado pulando nas cabeças dos dois crocodilos (com a **boca aberta**, eles matam) e **abismo** atravessado agarrado ao **cipó** que balança — pule para agarrar, pule de novo para soltar com impulso.
- **3 vidas** e **tempo correndo** (240 s no nível 0; estourar o tempo custa uma vida). Morrer respawna no começo da tela, com breve invulnerabilidade. No título, **D** escolhe o nível de 0 a 2 (perigos mais rápidos e menos tempo — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** correm, **7** ou **M**/espaço pula (e solta do cipó), **6** abaixa. **H** ajuda no título, **D** nível, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; esquerda/direita correm, cima ou fogo pula/solta do cipó, baixo (Q) abaixa. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/treasure-quest.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — herói, perigo e HUD só redesenham quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `treasure-quest.wav/.cas`, `treasure-quest-basic.wav/.cas` | 14431 / 14184 | $395F / $3B3D |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `treasure-quest-mono.wav/.cas`, `treasure-quest-mono-basic.wav/.cas` | 14470 / 14223 | $3986 / $3B64 |
| Blocos SG6 64×48 ($80=$60) | `treasure-quest-sg6.wav/.cas`, `treasure-quest-sg6-basic.wav/.cas` | 14378 / 14131 | $392A / $3B08 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (selva de telas laterais, pedras/fogueiras/cobras, cipós, crocodilos, tesouros, morte a cada erro); as 32 telas em anel (contra 313 no original), os 7 tesouros como meta, as 3 vidas, o tempo, os níveis e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde): título, ajuda, D girando o nível, começo pelo teclado, correr nos dois sentidos, pular e pousar, abaixar, troca de tela na borda, coleta de tesouro, mortes por pedra, fogo e rio, agarrar e soltar do cipó, pausa pelo ENTER, vitória no sétimo tesouro, fim de jogo na última vida, X e começo/corrida/pulo pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
