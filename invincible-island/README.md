# Invincible Island — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 32 do conjunto **ZX 81 - MC 1000**.

## Confirmação da edição ZX81

*Invincible Island*, de Peter Cooke (Richard Shepherd Software, 1983), nasceu no **ZX Spectrum 48K**: aventura de texto ilustrada em que um explorador naufragado na ilha dos Xaro procura os **Sete Pergaminhos de Xaro**, o tesouro escondido, e a fuga vivo da ilha, com pontuação até 100, movimento norte/sul/leste/oeste entre locais e comandos verbo+substantivo (ex.: `TAKE AXE`); stockade e pagoda são locais-chave.

A **edição ZX81 existe**: é o porte não oficial de 2022 da Mancave Software para **ZX81 16K** (motor MATE), com parser de duas palavras, sem gráficos, todos os locais e quase todos os itens (cerca de 95% do original). As diferenças documentadas dessa edição incluem: não se pode comer a comida (ela é necessária para terminar), o bote (dinghy) não vem em pacote, sem limite de oxigênio nas cavernas e sem limite de peso na ponte frágil. Esta conversão segue a edição ZX81 e essas regras confirmadas em descrições públicas; nenhuma ROM foi baixada e nenhum código, texto, desenho ou som do original foi copiado — implementação original a partir das descrições.

## Como jogar

Mapa único da ilha (16×11): praia, selva, rio com ponte, stockade (cerca com portão), pagoda e o bote na praia onde você começa.

- Recolha os **7 pergaminhos** espalhados pela ilha. Sem o **fraseário** eles não são decifrados; com ele, cada um vale **10 pontos** (inclusive os já recolhidos).
- O **machado** corta as árvores que fecham caminho (ande contra a árvore).
- A **comida** abre o portão do stockade (oferta ao guarda; não se come a comida, como na edição ZX81). Dentro há dois pergaminhos.
- A **pagoda** só abre com os 7 pergaminhos decifrados. Dentro está o **tesouro** (+20).
- Volte ao **bote** com o tesouro para escapar (+10; total **100**). Sem o tesouro, o bote não sai.
- **Cobras** ferem −15 de vida ao pisar. Vida inicial 100; sem vida, a expedição acaba.
- Água e cercas/paredes bloqueiam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). Mover: **O** esquerda, **P** direita, **I** norte, **Q** sul (ou **5/8/7/6**). **M**/espaço interage com a casa atual. **H** ajuda no título, **ENTER** pausa, **T** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Direções movem; fogo interage. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/invincible-island.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `invincible-island.wav/.cas`, `invincible-island-basic.wav/.cas` | 10524 / 10277 | $2A1C / $2BFA |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `invincible-island-mono.wav/.cas`, `invincible-island-mono-basic.wav/.cas` | 10629 / 10382 | $2A85 / $2C63 |
| Blocos SG6 64×48 ($80=$60) | `invincible-island-sg6.wav/.cas`, `invincible-island-sg6-basic.wav/.cas` | 11104 / 10857 | $2C60 / $2E3E |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e o mapa é grosseiro (uma casa = 4×3 elementos). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A aventura de texto vira **aventura gráfica de exploração** em mapa único: sem parser verbo+substantivo, sem descrições de locais, sem salvar partida. Itens e pergaminhos são recolhidos ao entrar na casa.
- O mapa é um desenho próprio e compacto que reúne praia, selva, ponte, stockade, pagoda e bote; não reproduz o mapa original local a local.
- As regras de itens seguem as descrições públicas (machado, fraseário para decifrar, comida necessária e não comestível na edição ZX81, bote para escapar, 7 pergaminhos, tesouro, fuga, 100 pontos); os papéis exatos de machado/comida como chaves do stockade e das árvores são a simplificação adotada para caber em 16 KB e no controle por direção+fogo.
- Cobras e vida são o perigo simplificado; não há oxigênio nas cavernas nem limite de peso na ponte, como na edição ZX81.
- Som apenas efeitos curtos pelo AY-3-8910.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (34 verificações cada, verde): título, ajuda, início pelo teclado, bote sem tesouro, água, árvore com e sem machado, pergaminho com e sem fraseário, portão com e sem comida, cobra, pagoda fechada e aberta com os 7 decifrados, tesouro, fuga com 100 pontos, morte, pausa, abandono e início/movimento pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
