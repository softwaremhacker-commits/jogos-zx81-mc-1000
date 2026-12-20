# Encounter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 62 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **StarCraft**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: StarCraft é o jogo de estratégia em tempo real da Blizzard (1998, PC), e o "Star Craft" catalogado nas bases Sinclair é um jogo de ZX Spectrum 48K de 2002 — nenhum dos dois é ZX81. Escolheu-se outro clássico ZX81 confirmado, também de contato alienígena e ainda não convertido: **Encounter** (Pixel Productions, vendido pela Quicksilva, 1982, ZX81 16K, na fita Starquest/Encounter). A imprensa da época o descreve como um "IQ Game": o terráqueo é raptado por alienígenas que querem sondar a sua inteligência e o seu desenvolvimento cultural, numa simulação de primeiro contato; respondendo às perguntas do alienígena, pode ser aceito na união galáctica. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- São **12 provas** aplicadas pelo alienígena, em ciclo de quatro tipos: **sequência numérica** (que número vem a seguir), **padrão de símbolos** (que símbolo completa o padrão), **memória** (observe os painéis acendendo e repita a sequência) e **cultura geral** (pergunta com quatro opções).
- Mova o **cursor** entre as quatro opções e confirme com **M/fogo**. Cada prova tem **tempo** (barra vermelha); esgotar o tempo conta como erro.
- Você começa com **QI 80**: acerto sobe o QI (e dá pontos, mais bônus por tempo restante e por sequência de acertos), erro desce. **4 erros** e você é expulso; terminando as 12 provas com **QI 100 ou mais**, é aceito na união galáctica.
- No título, **D** escolhe a habilidade de 1 a 5 (tempo por prova menor, sequências com passos maiores e memória mais longa), **H** abre a ajuda, **X** volta ao título e **M**/fogo joga de novo no fim.
- Adaptações declaradas: a descrição pública fixa só o núcleo (rapto, sondagem de inteligência/cultura, perguntas do alienígena, aceitação na união galáctica); as 12 provas, os quatro tipos, perguntas, sequências, QI, tempo, pontos e limiares são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8**/**6**/**7** movem o cursor entre as opções, **M** ou espaço confirma, **H** ajuda no título, **D** habilidade, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem o cursor, **fogo** confirma a opção ou o painel da memória. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/encounter.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só a opção que muda é redesenhada, mais HUD e barra de tempo quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `encounter.wav/.cas`, `encounter-basic.wav/.cas` | 12430 / 12183 | $318E / $336C |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `encounter-mono.wav/.cas`, `encounter-mono-basic.wav/.cas` | 12429 / 12182 | $318D / $336B |
| Blocos SG6 64×48 ($80=$60) | `encounter-sg6.wav/.cas`, `encounter-sg6-basic.wav/.cas` | 12668 / 12421 | $327C / $345A |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa só o núcleo (sondagem de inteligência e cultura por alienígenas); provas, perguntas, QI, tempo, pontos e limiares são desta conversão, declarados como adaptação.
- Banco de 8 perguntas de cultura geral, sorteadas sem repetir a anterior; sequências e memória são geradas a cada partida. Som apenas efeitos curtos pelo AY-3-8910. O placar espelhado é a pontuação.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (29 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com prova 1 de sequência e QI 80, cursor nas quatro direções, acerto da sequência subindo QI e pontos, erro proposital no padrão de símbolos descendo o QI, prova de memória mostrada e repetida painel a painel, acerto de cultura geral, vitória aceito na união, jogar de novo, X e começo/cursor nas quatro direções/confirmação pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
