# Rebound — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 39 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Arkanoid → Rebound

O título pedido para esta sequência era **Arkanoid**, mas **não se confirmou edição ZX81 dele** em descrições públicas: Arkanoid (Imagine, 1987) é do **ZX Spectrum 48K**, e as listas/catálogos do ZX81 não o trazem. Por isso entrou o equivalente confirmado do ZX81: **Rebound** (Bob's Stuff, 16K ZX81, 2014), descrito pelo autor como sua interpretação de Breakout/Arkanoid para o ZX81, com 32 fases, 16 direções de bola, bolas múltiplas e power-ups. As regras recriadas vêm dessa descrição pública e do gênero. Nenhuma ROM foi baixada e nenhum código, fase, texto, desenho ou som de edição alguma foi copiado — implementação original, com fases desenhadas por padrões próprios.

## Como jogar

- **Raquete e bola**: a bola começa grudada na raquete; lance e rebata contra a parede de tijolos (10×8). O ponto de contato na raquete escolhe o ângulo de saída (7 ângulos, do reto ao bem inclinado).
- **Tijolos**: normal quebra num golpe e pontua pela fileira (fileira de cima vale mais); **duro** (faixa central) aguenta dois golpes; **dourado** (miolo vazado) não quebra e não conta para limpar a fase; **bônus** (ponto central) solta uma cápsula ao quebrar.
- **Cápsulas** que caem — pegue com a raquete (+100 pontos): **E** alarga a raquete, **S** deixa a bola lenta por um tempo, **M** multiplica a bola (até 3 em jogo), **L** arma canhões laser nas pontas da raquete (atire com o mesmo botão de lançar), **V** dá vida extra.
- **Vidas**: 3. Perder a bola pelo fundo custa uma vida — só quando era a última bola em jogo; raquete larga, laser e lentidão se perdem junto.
- **Fases**: 16 fases de padrões próprios (parede, pirâmide, colunas, xadrez, losango, pilares dourados, fileiras com vão, fortaleza, e a volta espelhada); limpar os tijolos quebráveis vale +500 e avança. No título, **D** escolhe a fase inicial de 1 a 8. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **O/P** (ou **5/8**) move a raquete, **M**/espaço lança a bola e atira o laser. **H** ajuda no título, **D** fase inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Esquerda/direita move, fogo lança e atira. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/rebound-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental redesenhando só bola, raquete, cápsula, tiros e o tijolo atingido, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `rebound-zx81.wav/.cas`, `rebound-zx81-basic.wav/.cas` | 14021 / 13774 | $37C5 / $39A3 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `rebound-zx81-mono.wav/.cas`, `rebound-zx81-mono-basic.wav/.cas` | 14060 / 13813 | $37EC / $39CA |
| Blocos SG6 64×48 ($80=$60) | `rebound-zx81-sg6.wav/.cas`, `rebound-zx81-sg6-basic.wav/.cas` | 14217 / 13970 | $3889 / $3A67 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, cada tijolo vira uma faixa de blocos e a letra da cápsula não aparece (só a cor). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- São **16 fases** de padrões próprios, não as 32 do Rebound do ZX81; os ângulos de saída são 7 (pelo ponto de contato), não as 16 direções descritas no original.
- Cápsulas em ciclo fixo E→S→M→L→V a cada tijolo bônus quebrado (uma caindo por vez); sem inimigos voadores, sem cápsula de pegar/grudar a bola, sem saída lateral de fase.
- A velocidade da bola é fixa (a cápsula S a reduz por ~20 s); não acelera com o tempo nem com a fase. Depois da fase 16 volta à fase 1, mantendo placar e vidas.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (30 verificações cada, verde): título, ajuda, D girando a fase inicial, início pelo teclado, raquete O/P, lançamento, bola quebrando tijolo e pontuando, cápsulas E/M/L forçadas (alarga, multibola, laser), tiro laser quebrando tijolo, fase limpa forçada avançando de fase, pausa pelo ENTER, perda de vida, fim de jogo forçado, recomeço, X e início/mover/lançar pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
