# Magic Mountain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 35 do conjunto **ZX 81 - MC 1000**.

## Edição ZX81 confirmada

*Magic Mountain* (Phipps Associates, 1982, Mike Farley) teve edição **ZX81 16K** confirmada em descrições públicas: aventura de texto, terceira da fita com *Greedy Gulch* e *Pharaoh's Tomb* (a versão ZX Spectrum 48K, com gráficos, veio depois, em 1983). Regras confirmadas: começar ao pé da montanha, com caminhos a leste, oeste e para baixo (direções N/S/E/W/D); o objetivo é o **Pergaminho da Sabedoria**, com placar de progresso até **1.600**; chapéu de mago; porta de aço puxada para o cofre com a moeda de ouro que sempre volta ao cofre; anão vendendo foices pela moeda; labirinto com tapete mágico e a palavra RETURN; caixa; foice no bambu virando cana que puxa a corda fora de alcance sobre a fenda; sapatos macios para balançar na corda; aranha venenosa guardando a garrafa rolhada, e o lagarto na caixa comendo a aranha; alçapão com livro; cobertores amarrados virando corda até a lanterna; gênio da garrafa movendo as pedras; espada matando o dragão; chaves e código ABC; remos e bote cruzando o rio até o pergaminho e a fuga. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som do original foi copiado — implementação original a partir dessas descrições.

## Como jogar

Mapa único (16×11): cofre e bambu a oeste, pé da montanha no centro, fenda, desfiladeiro, penhasco e rio a leste. Você começa ao pé da montanha, com o chapéu ao norte.

- **Chapéu** vestido, **puxe a porta de aço** (**M**/fogo ao lado dela) e pegue a **moeda de ouro** do cofre. A **caixa** fica a oeste.
- O **anão** ao sul vende a **foice** pela moeda — e a moeda **volta ao cofre** (pode pegá-la de novo, sem pontuar outra vez). No **labirinto** ao sul estão o **tapete mágico** e os **fósforos**: com o tapete, **M**/fogo sem alvo ao lado diz **RETURN** e volta ao cofre.
- **Foice no bambu** vira **cana**; com cana e **sapatos macios**, balance na corda sobre a **fenda** (sem eles, −10).
- **Lagarto** na caixa (sem caixa ele não entra); a **aranha** que guarda a **garrafa rolhada** come o lagarto — ou fere −25 quem tenta passar sem ele.
- **Alçapão** (**M**/fogo ao lado) esconde o **livro**; os **cobertores** amarrados são a corda do **penhasco**, até a **lanterna** (acende com os fósforos) e a **espada** no escuro.
- O **gênio** da garrafa move as **pedras** (**M**/fogo ao lado delas); **chaves**, **dragão** (só com espada; sem ela, −25), porta trancada (código ABC), **remos** e o **bote** pelo rio até o **Pergaminho da Sabedoria**. Volte ao **pé da montanha** para escapar.
- **16 marcos de 100 pontos = 1.600** (chapéu, porta, moeda, foice, tapete, cana, fenda, lagarto, aranha, garrafa, livro, pedras, dragão, rio, pergaminho, fuga). Vida inicial 100; sem vida, a expedição acaba.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). Mover: **O** esquerda, **P** direita, **I** norte, **Q** sul (ou **5/8/7/6**). **M**/espaço puxa a porta, compra a foice, corta o bambu, levanta o alçapão, solta o gênio ou diz RETURN com o tapete. **H** ajuda no título, **ENTER** pausa, **T** abandona para o título.
- **Joystick 1**: comece com o **fogo**. Direções movem; fogo faz as ações acima. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/magic-mountain.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz, desenho incremental, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `magic-mountain.wav/.cas`, `magic-mountain-basic.wav/.cas` | 13193 / 12946 | $3489 / $3667 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `magic-mountain-mono.wav/.cas`, `magic-mountain-mono-basic.wav/.cas` | 13281 / 13034 | $34E1 / $36BF |
| Blocos SG6 64×48 ($80=$60) | `magic-mountain-sg6.wav/.cas`, `magic-mountain-sg6-basic.wav/.cas` | 13877 / 13630 | $3735 / $3913 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e o mapa é grosseiro (uma casa = 4×3 elementos). O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A aventura de texto vira **aventura gráfica de exploração** em mapa único: sem parser verbo+substantivo, sem descrições de locais, sem salvar partida. Objetos são recolhidos ao entrar na casa; vestir o chapéu e os sapatos, acender a lanterna e abrir portas com o objeto certo acontecem automaticamente; as ações de verbo (puxar, comprar, cortar, levantar, soltar o gênio, RETURN) são o **M**/fogo ao lado do alvo.
- O mapa é um desenho próprio e compacto que reúne pé da montanha, cofre, bambu, anão, labirinto, fenda, desfiladeiro ventoso, cavernas, alçapão, penhasco, pedras, dragão, porta, rio e pergaminho numa cadeia só; não reproduz os locais originais um a um (o labirinto vira um canto ao sul, as cavernas molhada/fria viram a casa do lagarto, e a ordem penhasco→gênio é a do mapa, não a do original). As dicas em forma de palavras cruzadas e o desejo formulado ao gênio ficam de fora; o código ABC é declarado, não digitado.
- Para não travar a partida como no original, a moeda sempre volta ao cofre e pode ser repegada, o lagarto só entra com a caixa e a espada só sai do escuro com a lanterna acesa — nenhum erro deixa o jogo impossível. Os danos (fenda −10, aranha e dragão −25) e os 16 marcos de 100 pontos são a simplificação adotada sobre o placar de progresso de 1.600 do original.
- Som apenas efeitos curtos pelo AY-3-8910.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (55 verificações cada, verde): título, ajuda, início pelo teclado ao pé da montanha, chapéu, porta de aço bloqueando e puxada com M, moeda do cofre, caixa, bambu sem foice, anão vendendo a foice e a moeda voltando ao cofre, tapete e fósforos no labirinto, RETURN ao cofre, moeda reaparecida sem pontuar de novo, sapatos, fenda ferindo sem cana, cana do bambu, balanço na corda, lagarto na caixa, aranha, garrafa, alçapão, livro, cobertores, penhasco, espada no escuro, lanterna acesa, gênio movendo as pedras, chaves, dragão, porta ABC, remos, rio, pergaminho, fuga andando com 1.600, morte pela aranha, pausa, abandono e início/movimento/puxar a porta pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
