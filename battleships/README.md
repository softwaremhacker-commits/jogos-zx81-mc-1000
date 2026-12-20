# Battleships — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 36 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Time Gate não é ZX81

O título pedido para esta vaga era *Time Gate*, mas as descrições públicas mostram que *Time-Gate* (Quicksilva, John Hollis, 1982) é jogo do **ZX Spectrum 48K**, sem edição ZX81 — por isso ele **não** foi convertido. O substituto é *Battleships*, com edição **ZX81 16K** confirmada em descrições públicas (Meow Micros, 1983; também houve edição da JRS Software, 1982): a batalha naval clássica de lápis e papel contra o computador — frotas escondidas em grades, tiros alternados por coordenada, acerto/água, o navio afunda quando todas as casas dele são atingidas e vence quem afundar a frota inteira do adversário. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som do original foi copiado — implementação original a partir dessas descrições.

## Como jogar

Grade **8×8**, frota de cinco navios (**4-3-3-2-2**, 14 casas). Em cima, a frota escondida do computador; embaixo, a sua.

- **Colocação**: o cursor mostra a prévia do próximo navio (vermelha). **M**/fogo coloca; os botões embaixo do tabuleiro **GIRA** (horizontal/vertical), **AUTO** (o computador coloca o resto da frota) e **LIMPA** (recomeça a colocação) são acionados levando o cursor até eles e apertando **M**/fogo. Encostar navios é permitido; sobrepor ou sair da grade, não.
- **Batalha**: leve o cursor à grade de cima e atire com **M**/fogo. Acerto marca a casa em vermelho, água marca um ponto; navio com todas as casas atingidas **afunda**. Casa já atirada não gasta o turno. Depois de cada tiro seu, o computador atira na sua frota (o último tiro dele fica marcado) — a IA caça em padrão xadrez e, ao acertar, persegue as casas vizinhas até afundar.
- **Pontos**: acerto 100, afundar +200 de bônus, vitória +500 (partida perfeita: 2.900). Vence quem afundar os cinco navios do outro primeiro.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). Cursor: **O** esquerda, **P** direita, **I** cima, **Q** baixo (ou **5/8/7/6**). **M**/espaço coloca navio, aciona botão e atira; **R** gira o navio na colocação. **H** ajuda no título, **ENTER** pausa, **T** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Direções movem o cursor (inclusive até os botões GIRA/AUTO/LIMPA); fogo coloca, aciona e atira. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/battleships.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `battleships.wav/.cas`, `battleships-basic.wav/.cas` | 12524 / 12277 | $31EC / $33CA |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `battleships-mono.wav/.cas`, `battleships-mono-basic.wav/.cas` | 12718 / 12471 | $32AE / $348C |
| Blocos SG6 64×48 ($80=$60) | `battleships-sg6.wav/.cas`, `battleships-sg6-basic.wav/.cas` | 13035 / 12788 | $33EB / $35C9 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, os botões viram GIR/AUT/LIM e a mensagem inferior mostra uma por vez (a do computador quando ele atira). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A grade clássica de 10×10 com frota 5-4-3-3-2 vira **8×8 com frota 4-3-3-2-2**, para os dois tabuleiros caberem na tela junto do painel; as regras (colocação, tiros alternados, afundar por casas, vitória pela frota inteira) são as clássicas. Encostar navios é permitido.
- Um jogador contra o computador (sem modo de dois jogadores nem salva de um tiro extra por acerto: os tiros alternam sempre, como no jogo de papel). A frota do computador é sorteada a cada partida; a sua pode ser colocada à mão, completada pelo AUTO ou refeita pelo LIMPA.
- Pontuação (100/200/500) é acréscimo desta conversão; som apenas efeitos curtos pelo AY-3-8910.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (44 verificações cada, verde): título, ajuda, início pelo teclado, frota inimiga escondida com 14 casas, botão GIRA nos dois sentidos, colocação manual da frota 4-3-3-2-2 com sobreposição recusada, batalha mirando pela memória (acerto pontuando e CPU respondendo, tiro repetido sem gastar turno, água, afundar um navio de 2 com bônus), abandono, partida nova com AUTO e vitória atirando só em navios (2.900 pontos), derrota com a frota a uma casa da morte, pausa, abandono e início/GIRA/AUTO/movimento/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
