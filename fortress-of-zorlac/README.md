# Fortress of Zorlac — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 55 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Shinobi → Fortress of Zorlac

O título pedido para esta posição da sequência 55 era **Shinobi**, mas não se confirmou edição ZX81 dele em descrições públicas: Shinobi (Sega, arcade de 1987) consta convertido para ZX Spectrum 48K/128K (Virgin Games, 1989), Master System, NES, C64, Amiga, CPC, Atari ST, MSX e PC Engine, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os 216 slugs do repositório do conjunto e as pastas já criadas da sequência 55): **Fortress of Zorlac**.

**Fortress of Zorlac** consta como edição ZX81 em descrições públicas: jogo da Timex Computer Corporation (1982) para ZX81/TS1000 16K, um tiro espacial parecido com Yars' Revenge. As regras recriadas vêm dessa descrição: o alienígena Zorlac fica à direita protegido por uma fortaleza de **três muralhas giratórias** e **quatro canhões fixos indestrutíveis**; a nave começa à esquerda, move-se em todas as direções e precisa **abrir um buraco nas muralhas** para acertar o alienígena, que também se move; os canhões **miram automaticamente** na nave, a **fortaleza avança devagar** sobre o jogador, acertar Zorlac enfurece-o e passa ao **nível seguinte mais rápido**, com pontos pelos blocos da muralha e pelo alienígena (**cinquenta vezes** um bloco), conforme o **nível de habilidade de 1 a 5** e a distância, e **cinco naves**. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- A nave voa livremente à esquerda da fortaleza. **Atire torpedos** (um por vez) para destruir blocos das três muralhas elípticas giratórias (12 + 16 + 20 blocos, sentidos de giro alternados) e abrir caminho até Zorlac, que **sobe e desce** dentro da fortaleza.
- Os **quatro canhões** da borda direita são indestrutíveis (o torpedo morre neles) e atiram mirando na nave. A **fortaleza avança** um passo a cada poucos segundos, apertando o espaço de manobra.
- **Bloco destruído**: habilidade × (2 + x/24) pontos, ou seja, vale mais atirar de perto da fortaleza. **Zorlac acertado**: cinquenta blocos, muralhas refeitas e nível seguinte mais rápido (giro, Zorlac e canhões). São **5 naves**; bater na muralha, em Zorlac, num canhão ou levar tiro custa uma nave, com breve invulnerabilidade ao renascer à esquerda e a fortaleza recuando (o dano nas muralhas fica — adaptação). No título, **D** escolhe a habilidade de 1 a 5 (mais rápido e mais pontos). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8**/**7**/**6** movem nos quatro sentidos (diagonais combinando teclas), **M** ou espaço **atira** o torpedo. **H** ajuda no título, **D** habilidade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem (baixo é o Q da matriz), **fogo atira**. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/fortress-of-zorlac.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — nave, muralhas, alienígena, tiros e HUD só redesenham quando mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `fortress-of-zorlac.wav/.cas`, `fortress-of-zorlac-basic.wav/.cas` | 13964 / 13717 | $378C / $396A |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `fortress-of-zorlac-mono.wav/.cas`, `fortress-of-zorlac-mono-basic.wav/.cas` | 13991 / 13744 | $37A7 / $3985 |
| Blocos SG6 64×48 ($80=$60) | `fortress-of-zorlac-sg6.wav/.cas`, `fortress-of-zorlac-sg6-basic.wav/.cas` | 13922 / 13675 | $3762 / $3940 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa o núcleo (muralhas giratórias, canhões que miram, fortaleza que avança, Zorlac que se move, habilidade 1–5, cinco naves, alienígena valendo cinquenta blocos); o desenho elíptico das muralhas, a fórmula exata dos pontos por distância, o recuo da fortaleza ao perder nave mantendo o dano, a invulnerabilidade breve e as velocidades são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (30 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado, mover nos quatro sentidos, torpedo quebrando bloco e pontuando, canhões atirando, fortaleza avançando, acertar Zorlac subindo de nível e repondo a muralha, morte por colisão, pausa pelo ENTER, fim de jogo na última nave, X e começo/movimento/tiro pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
