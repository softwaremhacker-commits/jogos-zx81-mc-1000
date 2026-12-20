# Civilization — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 59 do conjunto **ZX 81 - MC 1000**.

**Civilization** consta como edição ZX81 em descrições públicas: versão de **1K** do Civilization da MicroProse, programa para digitar (*type-in*) do TS 1000/ZX81 publicado na *ZXir QLive Alive!* v7 n2 (verão de 1997, p. 15), também catalogada como entrada ZX81 de 4K. A descrição pública é curta (só o título e o tamanho); o núcleo reproduzido é o do jogo de estratégia por turnos: um **colono funda a primeira cidade**, a cidade **cresce com comida**, **produz colonos e guerreiros**, a **ciência faz avançar as eras** e é preciso expandir-se e defender-se de **bárbaros** e da **cidade rival**. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Você começa com um **colono** num mapa 16×12 de planície, floresta, colina e água (água é intransponível). Cada unidade anda **uma casa por turno**; ao agir, a vez passa à próxima unidade, e sem unidades por agir o turno fecha sozinho. **M**/fogo com o colono **funda a cidade** (100 × habilidade pontos); com o guerreiro, fica de guarda.
- A cidade colhe **comida** do terreno (planície rende mais) e **cresce** de população; produz **guerreiro** (custo 6) ou **colono** (custo 10) — **B** alterna a produção, que também alterna sozinha a cada unidade pronta — e gera **ciência** (igual à população total) e **ouro** por turno. Floresta e colina dão bônus de produção.
- A ciência avança as **sete eras**: Pedra, Bronze, Ferro, Clássica, Medieval, Industrial e **Espacial** (200 × habilidade por era). **Vence** quem alcança a era espacial ou **captura a capital rival** (canto superior direito, defesa 2: dois ataques de guerreiro). **Perde** quem fica sem cidade e sem colono.
- **Bárbaros** marcham sobre a cidade mais próxima: se entram nela, tiram 1 de população (população zero destrói a cidade) e morrem; se alcançam uma unidade, matam-na. Guerreiro que anda sobre o bárbaro o derrota (50 × habilidade) mas perde 1 de vida (tem 3, e recupera 1 por turno dentro de cidade). Novos bárbaros surgem periodicamente, mais frequentes nas habilidades maiores. No título, **D** escolhe a habilidade de 1 a 5 (mais pontos, bárbaros mais frequentes).
- Adaptações declaradas (a descrição pública é curta): mapa 16×12 e terrenos, economia de comida/produção/ciência/ouro, sete eras com limiares de ciência, bárbaro que marcha e ataca, capital rival capturável com defesa 2, vidas do guerreiro, habilidade 1–5 e as duas condições de vitória. **E** fecha o turno na mão (sem unidades, fogo também fecha), **ENTER** pausa, **X** volta ao título, **M**/fogo joga de novo no fim.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8**/**7**/**6** movem a unidade ativa, **M** ou espaço **funda/espera**, **E** fecha o turno, **B** alterna a produção. **H** ajuda no título, **D** habilidade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem a unidade (baixo é o Q da matriz), **fogo funda/espera** e, sem unidades por agir, fecha o turno. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/civilization.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só a casa do mapa que muda é redesenhada, mais o HUD quando muda —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `civilization.wav/.cas`, `civilization-basic.wav/.cas` | 15369 / 15122 | $3D09 / $3EE7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `civilization-mono.wav/.cas`, `civilization-mono-basic.wav/.cas` | 15401 / 15154 | $3D29 / $3F07 |
| Blocos SG6 64×48 ($80=$60) | `civilization-sg6.wav/.cas`, `civilization-sg6-basic.wav/.cas` | 15375 / 15128 | $3D0F / $3EED |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa só o núcleo (versão de 1K do jogo de fundar cidades, crescer, produzir, pesquisar eras e enfrentar rivais); mapa, terrenos, economia, limiares de era, bárbaros, capital capturável, vidas do guerreiro e habilidade 1–5 são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000. Até 6 cidades e 8 unidades.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com colono/rival/bárbaro, mover nos quatro sentidos fechando turno, água bloqueando, M fundando a cidade e pontuando, B alternando a produção, cidade produzindo guerreiro, ciência avançando a era, guerreiro derrotando o bárbaro, bárbaro atacando a cidade e tirando população, pausa pelo ENTER, captura da capital rival vencendo, X e começo/movimento/fundação pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
