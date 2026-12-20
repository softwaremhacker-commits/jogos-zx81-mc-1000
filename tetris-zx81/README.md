# Tetris — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 38 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: 2048 → Tetris

O título pedido para esta sequência era **2048**, mas **não se confirmou edição ZX81 dele** em descrições públicas: as buscas só acharam 2048 para ZX Spectrum/ATM (2014) e ZX Spectrum Next, e o "2048" ligado ao ZX81 é o clone Timex TC2048, outra máquina. Por isso entrou outro clássico com edição ZX81 confirmada, **Tetris**: presente no ZX81 em edições como *Tetris1k* (2002, Russell Marks, ZX81 16K, catalogado na Sinclair Library/ZXDB), *ZX81 Tetris* e *81-tris* (16K). As regras são as públicas do gênero: peças de quatro blocos (tetrominós) caem num poço de 10×20; mover, girar e acelerar a queda para completar linhas horizontais, que somem e pontuam; o jogo acaba quando a pilha alcança o topo. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessas descrições.

## Como jogar

- **Peças**: os 7 tetrominós (I, O, T, S, Z, J, L) saem de um saco embaralhado de 7 — cada peça uma vez por saco. A próxima aparece no painel **PROX**.
- **Linhas**: linha horizontal completa some e a pilha desce. Pontos por linhas de uma vez: **1 = 100, 2 = 300, 3 = 500, 4 = 800**, multiplicados pelo nível.
- **Queda**: suave vale **1 ponto por casa**, dura vale **2 pontos por casa**. Ao encostar, a peça tem uma pequena folga para deslizar/girar antes de travar.
- **Nível**: sobe a cada **10 linhas** e acelera a queda (teto no nível 15). No título, **D** escolhe o nível inicial de 1 a 9.
- **Fim**: quando a pilha chega ao topo e a peça nova não nasce. **M**/fogo joga de novo, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **O/P** (ou **5/8**) move, **I** (ou **7**) gira, **Q** (ou **6**) queda suave, **M**/espaço queda dura. **H** ajuda no título, **D** nível inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Esquerda/direita move, cima gira, baixo queda suave, fogo queda dura. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/tetris-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental apagando e redesenhando só a peça que cai e as linhas que mudam, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `tetris-zx81.wav/.cas`, `tetris-zx81-basic.wav/.cas` | 10372 / 10125 | $2984 / $2B62 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `tetris-zx81-mono.wav/.cas`, `tetris-zx81-mono-basic.wav/.cas` | 10416 / 10169 | $29B0 / $2B8E |
| Blocos SG6 64×48 ($80=$60) | `tetris-zx81-sg6.wav/.cas`, `tetris-zx81-sg6-basic.wav/.cas` | 10633 / 10386 | $2A89 / $2C67 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e cada casa do poço vira um bloco de 3×2 elementos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- Pontuação (100/300/500/800 × nível), saco de 7 peças, prévia da próxima, queda dura, folga ao encostar e nível a cada 10 linhas são a adaptação desta conversão a partir das regras públicas do gênero; as descrições das edições ZX81 não detalham a tabela de pontos original.
- Sem peça fantasma (sombra da queda), sem guardar peça (hold) e sem giro anti-horário; o giro é horário, com empurrões laterais simples junto às paredes.
- Na CG6 há só 4 cores: as 7 peças repetem verde/amarelo/vermelho sobre fundo azul, distinguidas também pela posição do furo no bloco; na monocromática, só pelo furo.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (28 verificações cada, verde): título, ajuda, D girando o nível inicial, início pelo teclado, mover esquerda/direita, girar, queda suave pontuando, queda dura travando e montando a pilha, linha completa forçada somando pontos e subindo de nível, pausa pelo ENTER, fim de jogo com a pilha no topo, recomeço, X e início/mover/girar/queda suave/dura pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
