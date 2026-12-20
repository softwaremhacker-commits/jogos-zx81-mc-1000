# Black Holes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 73 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Cuphead**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Cuphead é o run-and-gun da Studio MDHR (2017), para computadores e consoles modernos, sem edição para o ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido neste conjunto: **Black Holes** (JRS Software, ZX81 16K), descrito publicamente como navegar com a nave pelos campos gravitacionais de quatro buracos negros até alcançar o planeta natal em segurança. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

Você parte da esquerda e precisa atravessar a tela até o **planeta natal**, à direita. No caminho, **quatro buracos negros** puxam a nave: a gravidade é mais forte quanto mais perto do núcleo, e tocar o núcleo **mata** (perde uma das **3 vidas** e renasce à esquerda). As bordas fazem a nave rebater.

- **Direções** = propulsores: aceleram a nave naquela direção e gastam **combustível** (começa com 900). Sem combustível, a nave só deriva sob a gravidade.
- **Fogo/M** = freio: corta a velocidade, gastando um pouco de combustível.
- Chegar ao planeta rende **500 pontos + o combustível restante** e avança de nível: os quatro buracos mudam de disposição (4 arranjos que giram) e a gravidade aumenta um pouco.
- **A** no título gira a força da gravidade **1–3** (padrão 1). **H**: ajuda. **T**: volta ao título.

Adaptações declaradas: a descrição pública da edição ZX81 fixa o tema (quatro buracos negros, gravidade, planeta natal); propulsores/freio, combustível, pontuação, vidas, arranjos por nível, estrelas e desenho são desta conversão. A inércia é parte do jogo: acelere com moderação e freie antes de passar perto de um núcleo.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K** sobe, **S** desce, **O** esquerda, **P** direita (propulsores); **M** = freio.
- **Joystick 1**: comece com o **fogo**; direções = propulsores e **fogo** = freio. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/black-holes.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — só a nave se move, redesenhando o que ela cobria —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `black-holes.wav/.cas`, `black-holes-basic.wav/.cas` | 8937 / 8690 | $23E9 / $25C7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `black-holes-mono.wav/.cas`, `black-holes-mono-basic.wav/.cas` | 8974 / 8727 | $240E / $25EC |
| Blocos SG6 64×48 ($80=$60) | `black-holes-sg6.wav/.cas`, `black-holes-sg6-basic.wav/.cas` | 8846 / 8599 | $238E / $256C |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: placar e mensagens vão em letras de bloco. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (26 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, gravidade girando 1–2–3–1, ajuda, começo pelo teclado (nível 1, 3 vidas, combustível 900), propulsores nas quatro direções gastando combustível, freio reduzindo a velocidade, **morte no núcleo** de um buraco em malha fechada (perde vida e renasce à esquerda com combustível cheio) e **travessia até o planeta** em malha fechada (nível 2 com bônus de pontos); pelo joystick (incluindo Q como baixo) propulsores nas quatro direções, freio pelo fogo e travessia até o planeta. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
