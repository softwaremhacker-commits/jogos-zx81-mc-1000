# Double Breakout — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 71 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **NieR: Automata**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: NieR: Automata é o RPG de ação da PlatinumGames/Square Enix (2017, PlayStation 4, Windows e depois outras plataformas modernas), sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido: **Double Breakout** (Beam Software, 1981, ZX80/ZX81 de 1K; descrição pública: Breakout **horizontal**, com a **raquete manobrável na vertical** à esquerda, **duas paredes de tijolos** à direita para derrubar progressivamente, **nove bolas** por partida, **sete níveis de habilidade** — 1 o mais rápido, 7 o mais lento, 4 para o jogador médio —, bola rebatendo em **ângulos variados** e **efeito (spin)** ao rebater com a raquete em movimento). Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessas descrições.

## Como jogar

- A raquete fica à **esquerda** e se move na vertical; à direita há **duas paredes de tijolos** (4 colunas × 16 fileiras cada, 128 tijolos). Rebata a bola contra as paredes para derrubar os tijolos um a um — atravessando a primeira parede, a bola alcança a segunda.
- Você tem **9 bolas** por partida, como no original. Bola que passa pela raquete e sai à esquerda está perdida; o saque seguinte é **automático** após breve espera (o fogo/M antecipa o saque).
- O **ângulo** de saída depende de onde a bola bate na raquete (curva): centro rebate reto, pontas rebatem inclinado. Rebater com a raquete **em movimento põe efeito** na bola, mudando ainda mais o ângulo.
- No título, **A** gira o nível de habilidade (**1–7**, como na descrição: 1 mais rápido, 7 mais lento; o padrão é o **4**, o nível médio) e **H** abre a ajuda. **T** volta ao título durante o jogo.
- Adaptações declaradas: a descrição pública fixa o núcleo (horizontal, duas paredes, 9 bolas, 7 níveis, ângulos e efeito); o original não tinha placar — aqui tijolo da parede 1 vale **+10** e da parede 2 **+20**, limpar as duas paredes vale **+500** e recomeça a rodada um pouco mais rápida mantendo as bolas restantes. Controles e desenho são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K** sobe a raquete, **S** desce, **M** antecipa o saque.
- **Joystick 1**: comece com o **fogo**; cima/baixo movem a raquete e o **fogo** antecipa o saque. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/double-breakout.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — só raquete, bola e o tijolo atingido são redesenhados por quadro; o campo inteiro só ao começar a partida/rodada —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `dbreak.wav/.cas`, `dbreak-basic.wav/.cas` | 9572 / 9325 | $2664 / $2842 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `dbreak-mono.wav/.cas`, `dbreak-mono-basic.wav/.cas` | 9611 / 9364 | $268B / $2869 |
| Blocos SG6 64×48 ($80=$60) | `dbreak-sg6.wav/.cas`, `dbreak-sg6-basic.wav/.cas` | 9473 / 9226 | $2601 / $27DF |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e mensagens vão em letras de bloco. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (20 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, nível padrão 4 e A girando 4–5–6–7–1–…–4, ajuda, começo pelo teclado com 9 bolas e 128 tijolos, raquete sobe/desce, um **piloto automático em malha fechada** (segue a bola com a raquete, sem pokes) que quebra **8+ tijolos** pelo teclado e depois **desvia de propósito para perder uma bola**; pelo joystick (incluindo Q como baixo) quebra 4+ tijolos. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
