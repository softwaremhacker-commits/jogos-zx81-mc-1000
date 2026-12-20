# Red Alert — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 65 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **GoldenEye 007**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: GoldenEye 007 é o jogo da Rare para Nintendo 64 (1997), sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido, de ação aérea: **Red Alert** (Softsync, 1982, ZX81/Timex 16K; na Inglaterra vendido pela Quicksilva como Scramble). As descrições públicas (resenha contemporânea) o descrevem como jogo no estilo Defender: paisagem aleatória de montanhas e vales rolando na base da tela, bandos de naves alienígenas vindo de frente, que tentam destruir você com mísseis, ataques kamikaze e forçando desvio até bater numa montanha ou no topo da tela. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Você voa de perfil sobre **montanhas que rolam** (paisagem gerada a cada onda). **Esquerda/direita** viram a nave e aceleram — encostando na borda, a paisagem rola; **cima/baixo** mudam a altitude.
- **Alienígenas** vêm de frente em bando, ondulando; ao aproximar, **mergulham kamikaze** na sua direção e **disparam mísseis**. **M/fogo** atira (100 pontos por abate).
- Bater numa **montanha**, no **topo da tela**, num kamikaze ou num míssil custa uma das **3 vidas** (com breve invulnerabilidade piscante ao voltar).
- Abater a **cota da onda** (8 na primeira, +2 por onda) fecha a onda com bônus e abre outra, com alienígenas mais rápidos e frequentes.
- No título, **D** escolhe a habilidade de 1 a 5 (alienígenas mais rápidos, mísseis mais frequentes), **H** abre a ajuda, **X** volta ao título e **M**/fogo joga de novo no fim.
- Adaptações declaradas: as descrições públicas fixam o núcleo (voo estilo Defender, montanhas rolando, alienígenas de frente com mísseis/kamikaze, morte por montanha/topo); cota de abates por onda, pontos, vidas, habilidade, ritmo dos alienígenas/mísseis, mergulho ao aproximar e bônus são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** viram e voam para esquerda/direita, **7** sobe, **6** desce, **M** ou espaço atira, **H** ajuda no título, **D** habilidade, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; esquerda/direita viram e voam, cima/baixo mudam a altitude, **fogo** atira. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/red-alert.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — sprites redesenhados ao mudar de posição e terreno só nas colunas que mudam com a rolagem —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `red-alert.wav/.cas`, `red-alert-basic.wav/.cas` | 13245 / 12998 | $34BD / $369B |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `red-alert-mono.wav/.cas`, `red-alert-mono-basic.wav/.cas` | 13289 / 13042 | $34E9 / $36C7 |
| Blocos SG6 64×48 ($80=$60) | `red-alert-sg6.wav/.cas`, `red-alert-sg6-basic.wav/.cas` | 13891 / 13644 | $3743 / $3921 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos no terreno. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam só o núcleo (Defender, montanhas rolando, mísseis/kamikaze, montanha/topo mortais); cota, pontos, vidas, habilidade, ritmos e bônus são desta conversão, declarados como adaptação.
- Paisagem sorteada a cada onda, com rolagem circular. Som apenas efeitos curtos pelo AY-3-8910. O placar espelhado é a pontuação.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (30 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com onda 1/vidas 3/cota 8, voar para direita/esquerda e subir/descer, tiro abatendo alienígena com pontos, mergulho kamikaze ao aproximar, míssil alienígena, bater na montanha e no topo custando vida, cota abrindo a onda 2 com bônus, sem vidas encerrando, jogar de novo, X e começo/voo nas quatro direções/tiro pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
