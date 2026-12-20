# Planetoids — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 37 do conjunto **ZX 81 - MC 1000**.

## Edição ZX81 confirmada

*Planetoids* tem edição **ZX81** confirmada em descrições públicas: título da **Macronics Systems (1981)**, anunciado entre os jogos ZX81 da casa, e também presente na coletânea *Cassette Five* (ZX81 16K, 1983), descrito como clone do clássico *Asteroids* — nave no centro de um campo de planetoides, girar/propulsão/tiro/hiperespaço, destruir os planetoides (que se partem em fragmentos menores e mais rápidos) e a nave alienígena ocasional que atira, com a tela voltando pelas bordas. Não confundir com o *Planetoids* da Psion para o ZX Spectrum (1982), outro programa. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som do original foi copiado — implementação original a partir dessas descrições.

## Como jogar

Você comanda a nave no meio do campo de planetoides, em 16 rumos, com inércia: a propulsão acelera na direção da proa e a nave continua derivando. A tela volta pelas bordas (sair por um lado é entrar pelo outro).

- **Planetoides**: o grande vale **100** e parte em dois médios (**200**), que partem em dois pequenos (**300**); os fragmentos são mais rápidos. Limpar o campo abre a onda seguinte, com mais rochas (4 na onda 1, até 7) e mais velocidade.
- **Nave alienígena**: de tempos em tempos cruza a tela atirando na sua nave; destruí-la vale **500**.
- **Vidas**: 3, com vida extra a cada **10.000** pontos. Colidir com rocha, alienígena ou tiro dela custa uma vida; ao renascer (ou sair do hiperespaço) a nave pisca invulnerável por alguns segundos.
- **Hiperespaço**: teleporta para um ponto aleatório, zerando a velocidade, com recarga entre usos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **O/P** gira, **I** propulsão, **M**/espaço atira, **H** (ou **Q**) hiperespaço. **H** ajuda no título, **ENTER** pausa, **T** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Esquerda/direita gira, cima propulsão, fogo atira, baixo hiperespaço. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/planetoids.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental apagando e redesenhando só as entidades, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `planetoids.wav/.cas`, `planetoids-basic.wav/.cas` | 14724 / 14477 | $3A84 / $3C62 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `planetoids-mono.wav/.cas`, `planetoids-mono-basic.wav/.cas` | 14792 / 14545 | $3AC8 / $3CA6 |
| Blocos SG6 64×48 ($80=$60) | `planetoids-sg6.wav/.cas`, `planetoids-sg6-basic.wav/.cas` | 14845 / 14598 | $3AFD / $3CDB |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e as entidades viram blocos achatados (a geometria lógica é a mesma). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- Pontuação (100/200/300/500), vida extra a cada 10.000, 3 vidas e a progressão das ondas são a adaptação desta conversão a partir das regras descritas do gênero; as descrições públicas da edição ZX81 não detalham a tabela de pontos original.
- O hiperespaço aqui é seguro (sem risco de explosão ao reaparecer), mas tem recarga; a alienígena atira mirando na nave, sem as bombas de fragmentação de outras edições.
- No máximo 14 planetoides simultâneos; se o campo encher, um fragmento pode não nascer. Entidades encostadas na borda são recortadas (não desenhadas dos dois lados), embora a posição volte pela borda.
- Som apenas efeitos curtos pelo AY-3-8910. O ritmo de quadros cai um pouco nas ondas cheias de fragmentos, pelo desenho em C.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (30 verificações cada, verde): título, ajuda, início pelo teclado, girar nos dois sentidos, propulsão, tiro, hiperespaço, destruir um planetoides grande mirando pela memória (parte em dois médios), limpar a onda atirando no último pequeno (onda 2 com 5 rochas), nave alienígena forçada e destruída por 500, morte por colisão e renascimento, fim de jogo com 1 vida, pausa, abandono e início/giro/propulsão/tiro/hiperespaço pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
