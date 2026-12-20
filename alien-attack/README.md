# Alien Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 60 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Mortal Kombat**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Mortal Kombat é jogo de luta de fliperama de 1992 (Midway), com conversões oficiais para os consoles e computadores da época e apenas um homebrew inacabado para ZX Spectrum 128K; nenhuma edição ZX81 consta. Escolheu-se outro clássico ZX81 confirmado e ainda não convertido: **Alien Attack** (Bug-Byte Software, 1981), catalogado na lista pública de jogos do ZX81. As descrições públicas do gênero fixam o núcleo: defender a superfície de ondas de alienígenas que avançam em formação, atirando neles antes que pousem, com ondas cada vez mais agressivas e placar por alienígena abatido. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Uma **formação 6×3** de alienígenas avança de lado a lado e **desce** a cada virada. A sua **nave**, na base, move-se e atira (um tiro por vez).
- Fileiras valem **30/20/10 × habilidade** pontos (de cima para baixo). Abater todos **limpa a onda**: bônus de **100 × habilidade** e a onda seguinte começa mais baixa, mais rápida e soltando bombas com mais frequência.
- Os alienígenas **soltam bombas**: bomba na nave custa **uma vida** (você tem 3). Se a formação **pousar**, também custa uma vida. Sem vidas, fim de jogo.
- No título, **D** escolhe a habilidade de 1 a 5 (mais pontos, formação mais rápida e bombas mais frequentes), **H** abre a ajuda, **ENTER** pausa, **X** volta ao título e **M**/fogo joga de novo no fim.
- Adaptações declaradas (a descrição pública fixa só o núcleo): formação 6×3, valores por fileira, bombas, 3 vidas, bônus de onda, habilidade 1–5 e a progressão das ondas.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** movem a nave, **M** ou espaço **atira**. **H** ajuda no título, **D** habilidade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; esquerda/direita movem a nave, **fogo atira**. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/alien-attack.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só o objeto que muda é redesenhado, mais o HUD quando muda —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `alien-attack.wav/.cas`, `alien-attack-basic.wav/.cas` | 9600 / 9353 | $2680 / $285E |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `alien-attack-mono.wav/.cas`, `alien-attack-mono-basic.wav/.cas` | 9624 / 9377 | $2698 / $2876 |
| Blocos SG6 64×48 ($80=$60) | `alien-attack-sg6.wav/.cas`, `alien-attack-sg6-basic.wav/.cas` | 9936 / 9689 | $27D0 / $29AE |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa só o núcleo (ondas de alienígenas em formação, defender a superfície atirando antes do pouso, ondas mais agressivas, placar por abate); formação 6×3, valores por fileira, bombas, vidas, bônus e habilidade são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000. Um tiro e uma bomba por vez.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (24 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com formação/vidas/onda, nave para a direita e para a esquerda, bombas saindo sozinhas, tiro abatendo e limpando a onda com bônus, bomba na nave tirando vida, pouso da formação tirando vida, pausa pelo ENTER, X e começo/movimento/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
