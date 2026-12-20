# Starquest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 44 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Dig Dug → Starquest

O título pedido para esta posição da sequência 44 era **Dig Dug**, mas não se confirmou edição ZX81 dele em descrições públicas: as listas de plataformas do Dig Dug (Namco, 1982) não incluem ZX81 nem ZX Spectrum, a edição da Bug-Byte citada nos catálogos é de outra máquina, e o "Digger" ZX81 16K que aparece nos catálogos não tem editor nem regras confirmáveis. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra a lista do repositório do conjunto, sem repetir nenhum dos 172 anteriores nem os outros da sequência 44): **Starquest**.

**Starquest** (1982, Pixel Productions, ZX81 16K, na mesma fita que Encounter) consta de descrições públicas e foi resenhado na *Personal Computer News*: a nave de exploração Starquest procura mundos novos para colonizar, investigando estrelas e reivindicando planetas de mineração; os perigos incluem chuva de meteoros, mísseis não identificados, supernovas e buracos negros (estes podem destruir a nave); a partida termina ao achar um planeta habitável ou perder a nave, com placar de estrelas visitadas, planetas reivindicados e naves auxiliares perdidas. As regras recriadas vêm dessa descrição. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Mapa**: grade de 14×11 células com cerca de 26 estrelas sorteadas a cada missão — 1 mundo **habitável** (longe da base), 6 planetas de **mineração**, perigos e sistemas estéreis, todos iguais por fora até sondar.
- **Voar gasta combustível**: cada célula voada custa 1. Pouse numa estrela e **sonde** (fogo/**M**): sistema estéril vale **50 pontos**; mineração reivindicada vale **300 pontos e +18 de combustível**; o **mundo habitável vence a missão** (1000 pontos + 5 por unidade de combustível restante) e **M**/fogo vai à próxima missão mantendo os pontos.
- **Perigos custam nave**: chuva de meteoros, míssil, supernova e buraco negro tiram uma das **3 naves auxiliares** e a nave volta à base com tanque cheio (o mapa já revelado fica). Ficar **sem combustível** também custa uma nave. Sem naves, fim de jogo. Nave extra aos 5000 pontos.
- **Missões**: cada missão seguinte tem mais perigos e menos combustível inicial. No título, **D** escolhe a missão inicial de 1 a 8. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**O** esquerda, **8**/**P** direita, **7** cima, **6** baixo; **M** ou espaço = sondar. **H** ajuda no título, **D** missão inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções voam, fogo sonda. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/starquest.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental redesenhando só a célula antiga, a nave e o placar, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `starquest.wav/.cas`, `starquest-basic.wav/.cas` | 11239 / 10992 | $2CE7 / $2EC5 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `starquest-mono.wav/.cas`, `starquest-mono-basic.wav/.cas` | 11282 / 11035 | $2D12 / $2EF0 |
| Blocos SG6 64×48 ($80=$60) | `starquest-sg6.wav/.cas`, `starquest-sg6-basic.wav/.cas` | 11234 / 10987 | $2CE2 / $2EC0 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e cada célula vira um bloco 4×3 elementos, com a cor por byte de 2×3 elementos (clash de cor do MC6847 possível entre vizinhos). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (procurar mundo habitável investigando estrelas, reivindicar mineração, perigos nomeados, placar de visitadas/reivindicados/auxiliares perdidas); o mapa 14×11, os números de estrelas, o combustível por célula e o bônus da mineração, os pontos, as 3 naves auxiliares, a nave extra e a progressão de missões são desta conversão, declarados como adaptação.
- O original era em BASIC e em grande parte passivo — a resenha da época nota que o jogador pouco comandava a ação. Aqui o voo e a sondagem são comandados pelo jogador, adaptação declarada para virar jogo de ação no MC-1000; a segunda metade da fita original (Encounter, quiz) não foi convertida.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535. O sorteio do mapa pode, raramente, deixar o mundo habitável cercado de perigos — sondar a mineração para reabastecer é a saída prevista.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde): título, ajuda, D girando a missão inicial, início pelo teclado com mapa conferido (1 habitável, 6 mineração, perigos), voar nas quatro direções gastando combustível, sondar estéril/mineração (pontos e combustível)/supernova (custa nave e volta à base), sem combustível custando nave, mundo habitável vencendo e M indo à próxima missão, pausa pelo ENTER, fim sem naves, recomeço, X e início/voo nas direções/sondagem pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
