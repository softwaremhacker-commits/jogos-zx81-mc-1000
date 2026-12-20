# Brick-Stop — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 56 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Robocop → Brick-Stop

O título pedido para esta posição da sequência 56 era **Robocop**, mas não se confirmou edição ZX81 dele em descrições públicas: RoboCop (Ocean, 1988) consta para ZX Spectrum 48K/128K e outras máquinas (Amiga, Amstrad CPC, Atari ST, C64, Game Boy, MSX, NES, PC), sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os 220 slugs do repositório do conjunto e as pastas já criadas da sequência 56): **Brick-Stop**.

**Brick-Stop** consta como edição ZX81 em descrições públicas: jogo da CDS Microsystems (1982) para ZX81 16K, em que é preciso **parar com a raquete (bat) os tijolos que caem do céu**. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Tijolos caem do céu em colunas aleatórias; mova a **raquete** na base para **parar (apanhar) cada tijolo** antes que bata no chão. Tijolo parado: **10 × habilidade** pontos. Tijolo no chão: **custa uma vida** (são **5 vidas**), com breve invulnerabilidade depois da perda.
- Parar a meta de tijolos do nível (12 no nível 1, +2 por nível) sobe de nível: queda mais rápida, tijolos mais frequentes e mais tijolos ao mesmo tempo, com bônus de 100 × habilidade. No título, **D** escolhe a habilidade de 1 a 5 (queda mais rápida e mais pontos).
- Adaptações declaradas (a descrição pública é curta): o **tijolo dourado** raro vale cinco tijolos (50 × habilidade); a **bomba** (a partir do nível 2) não deve ser apanhada — apanhar custa uma vida, deixar cair no chão é seguro e vale 5 × habilidade; o **salto** da raquete (fogo/M, com recarga breve) ajuda a parar tijolo alto; a raquete também sobe e desce um pouco. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** movem a raquete para os lados, **7**/**6** sobem e descem, **M** ou espaço **salta**. **H** ajuda no título, **D** habilidade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem (baixo é o Q da matriz), **fogo salta**. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/brick-stop.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — raquete, tijolos e HUD só redesenham quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `brick-stop.wav/.cas`, `brick-stop-basic.wav/.cas` | 11237 / 10990 | $2CE5 / $2EC3 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `brick-stop-mono.wav/.cas`, `brick-stop-mono-basic.wav/.cas` | 11257 / 11010 | $2CF9 / $2ED7 |
| Blocos SG6 64×48 ($80=$60) | `brick-stop-sg6.wav/.cas`, `brick-stop-sg6-basic.wav/.cas` | 10960 / 10713 | $2BD0 / $2DAE |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa o núcleo (parar com a raquete os tijolos que caem do céu); pontuação, cinco vidas, habilidade 1–5, metas e velocidades por nível, tijolo dourado, bomba, salto e invulnerabilidade breve são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado, mover nos quatro sentidos, salto com M, tijolos nascendo, raquete parando tijolo e pontuando, tijolo dourado valendo 50, tijolo no chão custando vida, bomba apanhada custando vida e evitada pontuando, meta cumprida subindo de nível, pausa pelo ENTER, fim de jogo na última vida, X e começo/movimento/salto pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
