# 3D Skeleton Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 64 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Resident Evil**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Resident Evil é o survival horror da Capcom (1996, PlayStation) e as ligações com o ZX81 são históricas — o 3D Monster Maze do ZX81 é citado como ancestral do gênero — sem edição ZX81 do jogo. Escolheu-se outro título ZX81 confirmado e ainda não convertido, no mesmo clima de horror: **3D Skeleton Maze** (Bukster Games, 2020, fita Cronosoft; catalogado como ZX81 16K, 2021). As descrições públicas o listam entre os programas ZX81 compatíveis com a interface de cor Chroma 81 e nas bases de jogos ZX81 da Cronosoft; pelo título e pelo gênero consagrado no ZX81, é um labirinto 3D em primeira pessoa perseguido por um esqueleto, à procura da saída. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Você está num **labirinto 15×15 em primeira pessoa** (vista pseudo-3D de até 5 casas, com bússola no HUD). Ache a **saída** no canto oposto antes que o **esqueleto** pegue você.
- A cada ação sua (andar ou virar), o esqueleto dá um passo pelo **caminho mais curto** até você — nos níveis/habilidades altos, às vezes dois. A mensagem no rodapé avisa a proximidade ("ESQUELETO LONGE" … "ELE ESTA AO SEU LADO") e o HUD mostra a distância em casas.
- **M/fogo** dispara o **clarão da lanterna** (cargas limitadas): se o esqueleto estiver à vista no corredor, ele fica **atordoado** por algumas ações e você ganha 50 pontos. Passo com ele perto (distância ≤ 4) vale 5 pontos.
- Alcançar a saída fecha o nível com bônus (500 + lanterna e vidas restantes), repõe uma carga e abre **outro labirinto**, com o esqueleto mais rápido. Ser pego custa uma das **3 vidas** e volta à entrada; sem vidas, o jogo acaba.
- No título, **D** escolhe a habilidade de 1 a 5 (menos cargas de lanterna, esqueleto mais rápido), **H** abre a ajuda, **X** volta ao título e **M**/fogo joga de novo no fim.
- Adaptações declaradas: as descrições públicas fixam o núcleo (labirinto 3D ZX81, esqueleto perseguidor, procura da saída); o labirinto 15×15 gerado, a vista de 5 casas, a caça por caminho mais curto a cada ação, as mensagens de proximidade, os pontos por passo com ele perto, a lanterna de clarão que atordoa, vidas, bônus e níveis sucessivos são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **7** anda para a frente, **6** para trás, **5**/**8** viram à esquerda/direita, **M** ou espaço dispara o clarão, **H** ajuda no título, **D** habilidade, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; cima/baixo andam para a frente/trás, esquerda/direita viram, **fogo** dispara o clarão. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/3d-skeleton-maze.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — a vista só é redesenhada quando posição/direção/esqueleto mudam, mais o HUD quando muda —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `3d-skeleton-maze.wav/.cas`, `3d-skeleton-maze-basic.wav/.cas` | 14469 / 14222 | $3985 / $3B63 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `3d-skeleton-maze-mono.wav/.cas`, `3d-skeleton-maze-mono-basic.wav/.cas` | 14520 / 14273 | $39B8 / $3B96 |
| Blocos SG6 64×48 ($80=$60) | `3d-skeleton-maze-sg6.wav/.cas`, `3d-skeleton-maze-sg6-basic.wav/.cas` | 14522 / 14275 | $39BA / $3B98 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos nas paredes. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam só o núcleo (labirinto 3D, esqueleto, saída); geração do labirinto, ritmo da caça, mensagens, lanterna, pontos, vidas e níveis são desta conversão, declarados como adaptação.
- Labirinto sorteado a cada nível, com corredor inicial e do topo garantidos para a saída ser sempre alcançável. Som apenas efeitos curtos pelo AY-3-8910. O placar espelhado é a pontuação.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (27 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com nível 1/vidas 3/entrada/lanterna 5, andar para a frente/trás e virar nos dois sentidos, clarão atordoando o esqueleto à vista com pontos, ser pego custando vida e voltando à entrada, alcançar a saída abrindo o nível 2 com bônus, sem vidas encerrando, jogar de novo, X e começo/frente/trás/viradas/clarão pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente; na prévia de jogo o esqueleto é posto à vista no corredor para mostrar a vista 3D.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
