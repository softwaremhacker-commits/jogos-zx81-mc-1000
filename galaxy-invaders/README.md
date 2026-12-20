# Galaxy Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 57 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: After Burner → Galaxy Invaders

O título pedido para esta posição da sequência 57 era **After Burner**, mas não se confirmou edição ZX81 dele em descrições públicas: After Burner (Sega, 1987, arcade) consta para ZX Spectrum 48K/128K (Activision, 1988) e outras máquinas (Amiga, Amstrad CPC, Atari ST, C64, MSX, NES, Master System etc.), sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os 224 slugs do repositório do conjunto e as pastas já criadas da sequência 57): **Galaxy Invaders**.

**Galaxy Invaders** consta como edição ZX81 em descrições públicas: jogo em código de máquina para ZX81 16K (cassete de jogos da época, anunciado na Sinclair User de 1982), em que **frotas de naves alienígenas em voo rasante e mergulho** devem ser repelidas pela nave do jogador na base da tela, atirando para cima. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- As frotas descem em voo rasante, balançando de lado a lado, e de vez em quando um alienígena **mergulha** mirando a sua nave; eles também soltam **bombas**. Mova a nave na base e **atire para cima**: alienígena abatido vale **10 × habilidade** pontos.
- Abater a meta do nível (12 no nível 1, +2 por nível) sobe de nível: frota mais rápida e numerosa, com bônus de 100 × habilidade. No título, **D** escolhe a habilidade de 1 a 5 (alienígenas mais rápidos e mais pontos).
- Alienígena que **pousa**, acerta a nave ou bomba que atinge a nave **custa uma vida** (são **3 vidas**), com breve invulnerabilidade depois da perda.
- Adaptações declaradas (a descrição pública é curta): a **nave-mãe dourada** rara cruza o topo e vale cinco alienígenas (50 × habilidade); bombas, mergulhadores mirando o jogador, metas e velocidades por nível são desta conversão. A nave também sobe e desce um pouco. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** movem a nave para os lados, **7**/**6** sobem e descem, **M** ou espaço **atira**. **H** ajuda no título, **D** habilidade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem (baixo é o Q da matriz), **fogo atira**. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/galaxy-invaders.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — nave, alienígenas, tiros, bombas e HUD só redesenham quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `galaxy-invaders.wav/.cas`, `galaxy-invaders-basic.wav/.cas` | 13656 / 13409 | $3658 / $3836 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `galaxy-invaders-mono.wav/.cas`, `galaxy-invaders-mono-basic.wav/.cas` | 13690 / 13443 | $367A / $3858 |
| Blocos SG6 64×48 ($80=$60) | `galaxy-invaders-sg6.wav/.cas`, `galaxy-invaders-sg6-basic.wav/.cas` | 13502 / 13255 | $35BE / $379C |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa o núcleo (frotas em voo rasante e mergulho repelidas pela nave na base atirando para cima); pontuação, três vidas, habilidade 1–5, metas e velocidades por nível, bombas, mergulhadores, nave-mãe dourada e invulnerabilidade breve são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (32 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado, mover nos quatro sentidos, frota nascendo, tiro abatendo e pontuando, nave-mãe dourada valendo 50, mergulhador chegando ao chão, pouso custando vida, bomba na nave custando vida, meta cumprida subindo de nível, pausa pelo ENTER, fim de jogo na última vida, X e começo/movimento/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
