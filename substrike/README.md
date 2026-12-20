# Substrike — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 63 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Fallout**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Fallout é o RPG da Interplay (1997, PC) e "Fallout ZX" é um jogo de ZX Spectrum de 2023 — nenhum dos dois é ZX81. Escolheu-se outro clássico ZX81 confirmado e ainda não convertido: **Substrike** (Sinclair, Cassette 4 - Games, 1981, ZX81 com 16K). O catálogo Sinclair da época descreve: o jogador comanda uma fragata patrulhando uma área do mar onde até 10 submarinos inimigos estão submersos; destruir um submarino é marcado com um asterisco, senão um número mostra a distância, em casas, ao submarino mais próximo; os outros submarinos conhecem a sua posição e lançam torpedos, por isso é preciso mover-se depressa; o objetivo é eliminar todos os submarinos no mínimo de movimentos e lançamentos. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- A fragata patrulha uma grade de **12×10 casas** do mar com **10 submarinos ocultos**. Mova de casa em casa e lance a **carga de profundidade** com **M/fogo** na casa atual.
- Acertar afunda o submarino (marcado com **asterisco**, 200 pontos). Errar grava na casa um **número com a distância** (em casas) ao submarino mais próximo — deduza a posição cruzando leituras. O HUD mostra também o sonar da casa atual.
- Errar atrai um **torpedo** mirado na casa do lançamento (cantos vermelhos): ele chega após alguns movimentos/lançamentos, então **saia da casa** ou o casco sofre. Você tem **casco 3** e **cargas limitadas** (32 na habilidade 1, menos nas maiores).
- Afundar os 10 fecha a patrulha com bônus (casco e cargas restantes) e abre a **patrulha seguinte**, com torpedo mais rápido e casco reforçado até 5. Sem casco ou sem cargas, a patrulha acaba.
- No título, **D** escolhe a habilidade de 1 a 5 (menos cargas, torpedo mais rápido), **H** abre a ajuda, **X** volta ao título e **M**/fogo joga de novo no fim.
- Adaptações declaradas: a descrição pública fixa o núcleo (fragata, 10 submarinos ocultos, asterisco ao afundar, número de distância ao errar, torpedos de revide, mínimo de movimentos e lançamentos); a grade 12×10, a distância de Manhattan, a leitura de sonar em cada casa visitada, o torpedo mirado que chega após alguns movimentos, casco, cargas, pontos, bônus e patrulhas sucessivas são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8**/**7**/**6** movem a fragata, **M** ou espaço lança a carga, **H** ajuda no título, **D** habilidade, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem a fragata, **fogo** lança a carga. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/substrike.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só as casas que mudam são redesenhadas, mais o HUD quando muda —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `substrike.wav/.cas`, `substrike-basic.wav/.cas` | 10457 / 10210 | $29D9 / $2BB7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `substrike-mono.wav/.cas`, `substrike-mono-basic.wav/.cas` | 10509 / 10262 | $2A0D / $2BEB |
| Blocos SG6 64×48 ($80=$60) | `substrike-sg6.wav/.cas`, `substrike-sg6-basic.wav/.cas` | 10662 / 10415 | $2AA6 / $2C84 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, a grade é desenhada numa só cor acesa por byte (fundo preto, grade amarela) e pode haver clash de cor do MC6847 entre vizinhos nos marcadores. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa só o núcleo (fragata, 10 submarinos, asterisco/número de distância, torpedos, mínimo de movimentos e lançamentos); grade, métrica de distância, sonar por casa, ritmo do torpedo, casco, cargas, pontos e patrulhas são desta conversão, declarados como adaptação.
- Submarinos sorteados a cada patrulha sem repetir casa nem a casa inicial da fragata. Som apenas efeitos curtos pelo AY-3-8910. O placar espelhado é a pontuação.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (29 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com patrulha 1/10 submarinos/casco 3/cargas 32, fragata nas quatro direções, carga afundando submarino com asterisco e pontos, erro marcando a distância e atraindo torpedo, sair da casa miradia fazendo o torpedo errar, ficar fazendo acertar o casco, afundar o último abrindo a patrulha 2, casco destruído encerrando, jogar de novo, X e começo/movimento nas quatro direções/lançamento pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
