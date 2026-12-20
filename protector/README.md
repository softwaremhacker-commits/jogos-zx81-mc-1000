# Protector — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 58 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Sonic the Hedgehog → Protector

O título pedido para esta posição da sequência 58 era **Sonic the Hedgehog**, mas não se confirmou edição ZX81 dele em descrições públicas: Sonic consta para Mega Drive e outras máquinas da Sega e, nas listas Sinclair, para ZX Spectrum 48K (1994, não oficial) e Spectrum Next, sem ZX81. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os 228 slugs do repositório do conjunto e as pastas já criadas da sequência 58): **Protector**.

**Protector** consta como edição ZX81 em descrições públicas: jogo para ZX81 16K (Abacus Programs, 1982), em que o jogador é o **guardião encarregado de proteger uma base** de **ondas de drones hostis que descem sem parar** sobre um campo de batalha em grade, movendo o seu cursor/nave para **interceptá-los e eliminá-los**; destruir drones acumula pontos e aumenta a dificuldade. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Você voa sobre a **base** no centro da base da tela. Os drones descem em ondas, balançando de lado a lado, e de vez em quando um **mergulha mirando a base**; eles também soltam **bombas**. Intercepte-os e **atire para cima**: drone abatido vale **10 × habilidade** pontos.
- A base tem **integridade 100** (barra sobre os prédios e número no HUD): drone que cai nela tira **20**, bomba que a atinge tira **10**; em zero, a base é destruída e o jogo acaba. Drone que cai fora da base não tira nada.
- Abater a meta do nível (12 no nível 1, +2 por nível) sobe de nível: onda mais rápida e numerosa, bônus de 100 × habilidade e **reparo de 20** na base. No título, **D** escolhe a habilidade de 1 a 5 (drones mais rápidos e mais pontos).
- Colisão com drone ou bomba no guardião **custa uma vida** (são **3 vidas**), com breve invulnerabilidade depois da perda.
- Adaptações declaradas (a descrição pública é curta): integridade da base e seus danos, três vidas, habilidade 1–5, metas e reparos por nível, bombas, mergulhadores mirando a base e o **drone dourado** raro que cruza o topo, vale cinco drones (50 × habilidade) e repara 10 da base. **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** movem o guardião para os lados, **7**/**6** sobem e descem, **M** ou espaço **atira**. **H** ajuda no título, **D** habilidade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem (baixo é o Q da matriz), **fogo atira**. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/protector.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — guardião, drones, tiros, bombas e HUD só redesenham quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `protector.wav/.cas`, `protector-basic.wav/.cas` | 14448 / 14201 | $3970 / $3B4E |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `protector-mono.wav/.cas`, `protector-mono-basic.wav/.cas` | 14484 / 14237 | $3994 / $3B72 |
| Blocos SG6 64×48 ($80=$60) | `protector-sg6.wav/.cas`, `protector-sg6-basic.wav/.cas` | 14262 / 14015 | $38B6 / $3A94 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa o núcleo (guardião protegendo a base de ondas de drones que descem, interceptando-os, com pontos e dificuldade crescente); integridade da base, três vidas, habilidade 1–5, metas e reparos por nível, bombas, mergulhadores mirando a base, drone dourado de reparo e invulnerabilidade breve são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com base em 100, mover nos quatro sentidos, onda nascendo, tiro abatendo e pontuando, dourado valendo 50 e reparando, mergulhador atingindo a base (−20), impacto fora da base sem custo, bomba no guardião custando vida, bomba na base (−10), meta cumprida subindo de nível e reparando, pausa pelo ENTER, base destruída encerrando o jogo, X e começo/movimento/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
