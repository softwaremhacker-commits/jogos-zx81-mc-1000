# Greedy Gulch — ZX81 → CCE MC-1000 (substituto declarado)

Preparado por Marcelo Coelho Silva.

Sequência 33 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: The Temple of Vran não é ZX81

O título pedido, *The Temple of Vran* (Incentive Software, 1984, parte 2 da Ket Trilogy), **não teve edição ZX81**: as descrições públicas consultadas o registram apenas para **ZX Spectrum 48K** (com versão BBC Micro da trilogia), aventura de texto com atributos de destreza/energia/sorte e combate por rodadas. Sem edição ZX81 confirmável, ele foi substituído por um clássico ZX81 confirmado ainda não convertido (conferido nas pastas do conjunto, sequências 01–32):

**Greedy Gulch** (Phipps Associates, 1982), aventura de texto do ZX81 escrita com o sistema de Trevor Toms (texto de Mike Farley): cidade fantasma do Velho Oeste com mais de 20 locais, vocabulário de mais de 50 palavras e comandos verbo+substantivo. Regras confirmadas em descrições públicas: recolher na cidade os objetos (lamparina, mapa de Zeek, garrafa de couro, lata de óleo, fósforos, chapéu de mineiro, machado, balas, revólver, varas), bombear a bomba da praça várias vezes para encher a garrafa, saltar o barranco, atravessar o deserto bebendo água (a sede mata), reabastecer na fonte do platô, entrar na mina com chapéu e lamparina acesa, atirar na cascavel, escorar o teto instável com as varas cortadas pelo machado, pegar a pepita de ouro e voltar vivo à cidade. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som do original foi copiado — implementação original a partir dessas descrições.

## Como jogar

Mapa único (16×11): cidade fantasma a oeste, bomba na praça, barranco, deserto, platô com fonte e mina a leste. Você começa na rua principal.

- Recolha os **10 objetos** da cidade (5 pontos cada): lamparina, mapa de Zeek, fósforos, chapéu, machado, balas, revólver, garrafa, lata de óleo e varas. A lamparina acende sozinha ao juntar lamparina + óleo + fósforos.
- Na **bomba** (casa vermelha junto ao barranco), bombeie **3 vezes** (entrar na casa conta a primeira; depois **M**/fogo) para encher a garrafa.
- O **salto do barranco** só passa com mapa e garrafa cheia. No **deserto**, a sede acumula: cheia, a garrafa é bebida sozinha; vazia, a sede fere −20. A **fonte** do platô reenche a garrafa.
- A **porta da mina** exige chapéu e lamparina acesa. Dentro: **cascavel** (atire com revólver + balas; sem eles, −25), **teto instável** (escore com varas + machado) e a **pepita** (+30).
- Volte à **rua principal** com a pepita para vencer (+20; total **100**). Vida inicial 100; sem vida, a expedição acaba.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). Mover: **O** esquerda, **P** direita, **I** norte, **Q** sul (ou **5/8/7/6**). **M**/espaço interage com a casa atual (bombear). **H** ajuda no título, **ENTER** pausa, **T** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Direções movem; fogo interage. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/greedy-gulch.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `greedy-gulch.wav/.cas`, `greedy-gulch-basic.wav/.cas` | 11412 / 11165 | $2D94 / $2F72 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `greedy-gulch-mono.wav/.cas`, `greedy-gulch-mono-basic.wav/.cas` | 11519 / 11272 | $2DFF / $2FDD |
| Blocos SG6 64×48 ($80=$60) | `greedy-gulch-sg6.wav/.cas`, `greedy-gulch-sg6-basic.wav/.cas` | 12058 / 11811 | $301A / $31F8 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e o mapa é grosseiro (uma casa = 4×3 elementos). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A aventura de texto vira **aventura gráfica de exploração** em mapa único: sem parser verbo+substantivo, sem descrições de locais, sem salvar partida. Objetos são recolhidos ao entrar na casa; lamparina, tiro na cascavel e escoramento do teto acontecem automaticamente ao ter os objetos certos.
- O mapa é um desenho próprio e compacto que reúne cidade, bomba, barranco, deserto, fonte e mina; não reproduz os mais de 20 locais originais um a um (hotel, saloon, xerife, estábulo etc. viram casas da cidade).
- A pontuação (10 objetos × 5 + pepita 30 + volta 20 = 100) e os danos de sede (−20) e cascavel (−25) são a simplificação adotada; o original não tinha placar numérico assim.
- Som apenas efeitos curtos pelo AY-3-8910.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (31 verificações cada, verde): título, ajuda, início pelo teclado, parede, salto sem mapa/água, os 10 objetos, lamparina acesa, bomba três vezes, travessia do barranco/deserto andando, fonte, porta da mina, cascavel atirada, teto escorado, pepita, volta andando com 100 pontos, sede sem água, morte pela cascavel, pausa, abandono e início/movimento pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
