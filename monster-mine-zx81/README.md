# Monster Mine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 42 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Gyruss → Monster Mine

O título pedido para esta vaga era **Gyruss**, mas não se confirmou edição ZX81 de Gyruss em descrições públicas: as buscas só encontram o arcade de 1983 da Konami, os portes da Parker Brothers para Atari 2600/5200/8-bit, ColecoVision e C64 (1984) e uma versão ZX Spectrum/TS2068 codificada mas nunca lançada. Sem edição ZX81 confirmada, a vaga foi trocada por outro clássico ZX81 confirmado e ainda não convertido: **Monster Mine** (Richard Shepherd Software, 1982, ZX81 16K; consta das listas públicas de jogos do ZX81 e do catálogo da editora). As regras recriadas vêm das descrições públicas da época: escapar das profundezas da lendária mina de El Dorado desviando dos monstros e coletando as pepitas de ouro — a resenha da época fala em comer os sinais de libra, valendo 100 cada — sem deixar ser encurralado nem pego pelos monstros que rondam a mina. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Mina**: galerias de rocha em grade de 28×32 células, com fileiras e pilares; as passagens mudam a cada nível e tudo é alcançável.
- **Ouro**: colete **todas as pepitas** do nível, **100 pontos** cada (8 no nível 1, +2 por nível até 20). O placar mostra quantas faltam.
- **Escada**: com o ouro todo coletado, suba a escada no canto superior direito para escapar: **500 pontos + 5 por segundo restante** e o próximo nível começa, mais fundo. Sem todo o ouro, a escada não sai.
- **Monstros**: rondam a mina atrás do mineiro (2 no nível 1, +1 por nível até 5, e mais rápidos). Se um pegar você, perde uma vida e volta ao início da galeria, com o ouro já coletado mantido.
- **Tempo**: o oxigênio do nível (barra verde embaixo) limita a fuga — de 90 s no nível 1 até o mínimo de 45 s. Estourar também tira uma vida. São **3 vidas**, com vida extra aos 5000 pontos.
- **Dinamite** (adaptação declarada, para não ficar encurralado): 3 por nível; o fogo abre a rocha logo à frente do mineiro (não a borda da mina).
- No título, **D** escolhe o nível inicial de 1 a 8. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**O** esquerda, **8**/**P** direita, **7** cima, **6** baixo; **M** ou espaço = dinamite. **H** ajuda no título, **D** nível inicial, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções andam, fogo = dinamite. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/monster-mine-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental redesenhando só mineiro, monstros, célula alterada e barra de tempo, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `monster-mine-zx81.wav/.cas`, `monster-mine-zx81-basic.wav/.cas` | 13513 / 13266 | $35C9 / $37A7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `monster-mine-zx81-mono.wav/.cas`, `monster-mine-zx81-mono-basic.wav/.cas` | 13560 / 13313 | $35F8 / $37D6 |
| Blocos SG6 64×48 ($80=$60) | `monster-mine-zx81-sg6.wav/.cas`, `monster-mine-zx81-sg6-basic.wav/.cas` | 13386 / 13139 | $354A / $3728 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, cada célula vira um bloco 2×1 e a cor é por byte de 2×3 elementos, então a rocha vizinha a um monstro pode ficar tingida por um instante (clash de cor do MC6847). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (mina de El Dorado, pepitas de 100, monstros rondando, não ser encurralado nem pego); o desenho das galerias, a escada que só abre com todo o ouro, o tempo/oxigênio, as 3 vidas, a vida extra, os bônus de fuga e a dinamite são desta conversão, declarados como adaptação.
- Movimento célula a célula; os monstros perseguem pelo caminho mais curto aparente (distância de Manhattan com um pouco de acaso), sem busca de caminho completa — podem hesitar atrás de fileiras de rocha.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65535.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (28 verificações cada, verde): título, ajuda, D girando o nível inicial, início pelo teclado, andar na galeria, pepita valendo 100 e contando o ouro, rocha bloqueando, dinamite abrindo a rocha, monstro pegando e tirando vida com volta à partida, escada sem todo o ouro não escapando, escada com o ouro escapando e subindo de nível, pausa pelo ENTER, tempo esgotado tirando vida, fim de jogo sem vidas, recomeço, X e início/movimento nas direções/dinamite pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
