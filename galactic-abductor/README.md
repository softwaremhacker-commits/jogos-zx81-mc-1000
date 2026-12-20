# Galactic Abductor — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 45 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Gravitar → Galactic Abductor

O título pedido para esta posição da sequência 45 era **Gravitar**, mas não se confirmou edição ZX81 dele em descrições públicas: Gravitar (Atari, 1982) consta como arcade vetorial e conversão para Atari 2600, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra a lista do repositório do conjunto, sem repetir nenhum dos 176 anteriores nem os outros da sequência 45 — Asteroids Deluxe, Battlezone e Black Widow): **Galactic Abductor**.

**Galactic Abductor** consta como edição ZX81 16K em descrição pública da época (anúncio em revista, 1984): jogo em código de máquina em que se defendem os satélites dos ferozes falcões espaciais; nem o laser os mata de imediato; os pássaros gigantes tecem voo, põem ovos no planeta e capturam humanoides, e o que sai dos ovos também ameaça o jogador. A descrição pública detalhada da edição Anirog (1983) completa as regras: tanque com canhão laser que atira para cima e para os lados, satélite com humanoides, falcões que atiram, largam cápsulas que viram sondas terrestres que perseguem o tanque e tentam raptar os humanoides; perde-se uma vida se o tanque for atingido ou se todos os humanoides forem raptados; falcão cai com dois tiros, sonda com um, e tiro certeiro no humanoide raptado o liberta de volta ao satélite. As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Tanque e satélite**: o tanque fica no solo e o satélite, à direita, guarda **5 humanoides**. Falcões espaciais tecem voo sobre o planeta, atiram no tanque, põem **ovos** e mergulham para **raptar** um humanoide e fugir com ele.
- **Tiros**: falcão cai com **2 tiros** (100 pontos; o primeiro só fere), ovo com 1 (50) e sonda com 1 (75). Tiro certeiro no **humanoide raptado** o liberta de volta ao satélite (50 pontos); derrubar o falcão que carrega também salva o humanoide.
- **Ovos e sondas**: ovo que chega ao solo choca uma **sonda terrestre** que persegue o tanque — encostar nela custa uma vida, como ser atingido por tiro de falcão.
- **Vidas e níveis**: **3 vidas**; perder uma repõe o satélite com 5 humanoides. Se **todos os humanoides forem levados**, perde-se uma vida. Derrubar a **cota de falcões** do nível (8 no nível 1) sobe de nível com bônus de 100 por humanoide salvo; níveis seguintes têm mais falcões simultâneos, ações mais frequentes e, do nível 4, voo mais rápido. Tanque extra aos 5000 pontos. No título, **D** escolhe o nível inicial de 1 a 8. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**O** esquerda, **8**/**P** direita; **7** mira reto, **6** mira diagonal para o lado virado; **M** ou espaço = atirar. **H** ajuda no título, **D** nível inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; esquerda/direita move o tanque, cima mira reto, baixo mira diagonal, fogo atira. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/galactic-abductor.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental apagando só as posições antigas das entidades, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `galactic-abductor.wav/.cas`, `galactic-abductor-basic.wav/.cas` | 14580 / 14333 | $39F4 / $3BD2 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `galactic-abductor-mono.wav/.cas`, `galactic-abductor-mono-basic.wav/.cas` | 14624 / 14377 | $3A20 / $3BFE |
| Blocos SG6 64×48 ($80=$60) | `galactic-abductor-sg6.wav/.cas`, `galactic-abductor-sg6-basic.wav/.cas` | 14616 / 14369 | $3A18 / $3BF6 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos (os humanoides do satélite, por exemplo, fundem-se à plataforma). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (tanque, satélite com humanoides, falcões que tecem voo, atiram, põem ovos que viram sondas perseguidoras e raptam humanoides; falcão com dois tiros, sonda com um, tiro no raptado liberta; vida perdida por tanque atingido ou todos raptados); os 5 humanoides, a cota de falcões por nível, os pontos, as 3 vidas, o tanque extra, a mira reta/diagonal por tecla e a reposição do satélite ao perder vida são desta conversão, declarados como adaptação.
- Até 4 falcões, 3 tiros do tanque, 3 tiros inimigos e 3 ovos/sondas simultâneos. Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (36 verificações cada, verde): título, ajuda, D girando o nível inicial, início pelo teclado com satélite e falcões, mover nas duas direções, mirar reto/diagonal, atirar, falcão ferido no primeiro tiro e derrubado no segundo, libertar humanoide raptado, ovo chocando sonda que persegue e é destruída, tiro inimigo custando vida com satélite reposto, todos raptados custando vida, cota subindo o nível, pausa pelo ENTER, fim sem vidas, recomeço, X e início/movimento/mira/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
