# Zombies — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 54 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Target Renegade → Zombies

O título pedido para esta posição da sequência 54 era **Target Renegade**, mas não se confirmou edição ZX81 dele em descrições públicas: Target: Renegade (Imagine/Ocean, 1988) consta para ZX Spectrum, Commodore 64, Amstrad CPC e NES, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 54, sem repetir os 212 anteriores nem os outros pedidos da sequência 54 — Renegade, Double Dragon e Final Fight): **Zombies**.

**Zombies** consta como edição ZX81 em descrições públicas: jogo ZX81 16K da Artic Computing (1981) nas listas públicas de software ZX81, e o anúncio da Silversoft descreve a regra central — escapar dos zumbis comedores de gente levando-os aos poços ("leading them into the pits"). As regras recriadas vêm dessa descrição. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- Arena de cemitério de **16×22 células** com **poços** e **lápides** sorteados a cada onda. Os **zumbis perseguem o jogador** em linha quase reta (desviam das lápides, mas não dos poços): atraia-os para cima de um poço e eles caem — **100 pontos** cada.
- Cuidado: **pisar num poço também mata**, e um zumbi que alcança o jogador custa uma vida. São **3 vidas**, com breve invulnerabilidade ao renascer no centro da arena.
- Derrubar todos os zumbis **limpa a onda** (bônus de 200 + 50×onda) e traz a próxima, com mais zumbis (5 na onda 1, até 12), mais poços e zumbis mais rápidos. Vida extra a cada 5000 pontos. No título, **D** escolhe o nível de 0 a 2 (mais zumbis e mais rápidos — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8**/**7**/**6** movem nos quatro sentidos, **M** ou espaço **cava um poço** à frente do jogador (3 pás por onda — adaptação declarada). **H** ajuda no título, **D** nível, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem (baixo é o Q da matriz), **fogo cava** o poço. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/zombies.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — jogador, zumbis e HUD só redesenham quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `zombies.wav/.cas`, `zombies-basic.wav/.cas` | 14310 / 14063 | $38E6 / $3AC4 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `zombies-mono.wav/.cas`, `zombies-mono-basic.wav/.cas` | 14337 / 14090 | $3901 / $3ADF |
| Blocos SG6 64×48 ($80=$60) | `zombies-sg6.wav/.cas`, `zombies-sg6-basic.wav/.cas` | 14274 / 14027 | $38C2 / $3AA0 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa o núcleo (fugir dos zumbis levando-os aos poços); a arena de cemitério com lápides-obstáculo, a pá com 3 cavadas por onda, as ondas crescentes, as 3 vidas, a vida extra, os níveis e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (30 verificações cada, verde): título, ajuda, D girando o nível, começo pelo teclado, mover nos quatro sentidos, zumbi caindo no poço e pontuando, jogador morrendo no poço, cavar poço com M, limpar a onda e avançar, zumbi alcançando o jogador, pausa pelo ENTER, fim de jogo na última vida, X e começo/movimento/cavada pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
