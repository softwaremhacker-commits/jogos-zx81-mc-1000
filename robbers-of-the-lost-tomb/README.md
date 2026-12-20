# Robbers of the Lost Tomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 70 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Dark Souls**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Dark Souls é o RPG de ação da FromSoftware (2011, PlayStation 3, Xbox 360 e Windows), sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido: **Robbers of the Lost Tomb** (Timeworks, 1982, ZX81/Timex Sinclair 1000, 16K; descrição pública: como consultor arqueológico, recuperar **quatro tabuletas sagradas** de um túmulo egípcio perdido de **100 salas**, enfrentando **cobras, fantasmas, poços sem fundo e múmias**, com **dez níveis de habilidade**). Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Você explora o túmulo sala a sala: são **100 salas** (grade 10×10) ligadas por portas nos quatro lados — atravesse pelo vão no meio de cada parede. O placar mostra a sala atual (1–100).
- **Quatro tabuletas sagradas** estão escondidas em salas sorteadas a cada partida (**+250** cada; sala nova visitada vale **+10**). Com as quatro, **volte à sala de entrada** (canto superior esquerdo) e toque a escada de saída para vencer (**+500**).
- Perigos por sala: **cobra** patrulhando na horizontal, **múmia** na vertical, **fantasma** perseguindo devagar e **poço sem fundo**. Tocar um perigo custa **1 de 3 vidas** e você renasce na entrada, mantendo as tabuletas já recolhidas. Ao entrar numa sala há uma breve invulnerabilidade (o explorador pisca).
- O **chicote** (fogo/M) mata cobra e múmia logo à frente (**+50**), mas não afeta o fantasma nem o poço.
- No título, **A** gira o nível de habilidade (**1–10**, como na descrição: perigos mais rápidos e mais salas com perigo) e **H** abre a ajuda. **T** volta ao título durante o jogo.
- Adaptações declaradas: a descrição pública fixa o núcleo (4 tabuletas, 100 salas, cobras/fantasmas/poços/múmias, 10 níveis); grade de salas com portas, chicote, vidas, placar, invulnerabilidade breve e controles são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K** sobe, **S** desce, **A/O** esquerda, **L/P** direita, **M** chicote.
- **Joystick 1**: comece com o **fogo**; direções andam e o **fogo** é o chicote. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/robbers.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — só explorador, perigo e HUD são redesenhados por quadro; a sala inteira só ao trocar de sala —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `robbers.wav/.cas`, `robbers-basic.wav/.cas` | 11408 / 11161 | $2D90 / $2F6E |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `robbers-mono.wav/.cas`, `robbers-mono-basic.wav/.cas` | 11447 / 11200 | $2DB7 / $2F95 |
| Blocos SG6 64×48 ($80=$60) | `robbers-sg6.wav/.cas`, `robbers-sg6-basic.wav/.cas` | 11232 / 10985 | $2CE0 / $2EBE |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e mensagens vão em letras de bloco. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (22 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, nível A girando 1–2–3 e voltando ao 1 após o 10, ajuda, começo pelo teclado, as quatro direções, e um **piloto automático em malha fechada** (BFS na grade de 100 salas, lê posição/salas das tabuletas e aperta as teclas, sem pokes, desviando de poços e chicoteando perigos) que recolhe as **4 tabuletas e sai pela entrada vencendo a partida**, pelo teclado; pelo joystick (incluindo Q como baixo) recolhe a primeira tabuleta. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
