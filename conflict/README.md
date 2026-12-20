# Conflict — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 61 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Command & Conquer**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Command & Conquer é jogo de estratégia em tempo real de PC de 1995 (Westwood), sem edição ZX81 conhecida. Escolheu-se outro clássico ZX81 confirmado, de estratégia e ainda não convertido: **Conflict** (Martech, 1983, ZX81 16K), anunciado junto de Galaxy Conflict e resenhado na imprensa da época. As descrições públicas fixam o núcleo: guerra entre dois países, vence quem marchar com um exército sobre a cidade do adversário; o dinheiro para comprar e manter unidades vem da bolsa de valores, da prospecção e perfuração de petróleo e da pirataria contra navios neutros com metais preciosos, decidindo a cada turno quanto gastar em ações, exércitos, navios de guerra e petróleo. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

- Tabuleiro **16×11**: o seu país a oeste (verde), o rival a leste (vermelho), mar no meio e um **istmo** central por onde os exércitos marcham. Você começa com tesouro 120, 2 exércitos e 1 navio de guerra; o rival, igual.
- **Cursor** sobre uma unidade sua + **M/fogo** seleciona; cursor numa casa vizinha + **M/fogo** move ou ataca. Cada unidade move **uma vez por turno**. Exército só em terra (e toma o território onde pisa), navio só no mar.
- **Economia** (teclado): **A** recruta exército por 30 na sua cidade, **N** compra navio de guerra por 45, **I** compra 5 ações e **V** vende 5 (o preço oscila a cada turno), **O** prospecta petróleo por 20 num campo do seu território (poço produtivo rende +15 por turno; pode dar seco), **T** dispara um míssil por 50 na unidade rival sob o cursor. Navio de guerra que alcança o **navio neutro** faz pirataria: **+60** de tesouro.
- **ENTER** (ou fogo na faixa "FIM DO TURNO") encerra o turno: o rival compra, marcha e ataca; entram a renda (base + território + petróleo − manutenção das unidades), o preço das ações muda e o navio neutro navega.
- **Vitória**: exército atacando a cidade rival até derrubá-la (3 HP) e tomá-la. **Derrota**: o rival toma a sua cidade, ou o tesouro acaba sem unidades. No título, **D** escolhe a habilidade de 1 a 5 (tesouro e renda do rival), **H** abre a ajuda, **X** volta ao título e **M**/fogo joga de novo no fim.
- Adaptações declaradas: o original era para **dois jogadores**, com tabuleiro físico, contadores e o computador moderando; aqui o tabuleiro está na tela e o rival é o computador. Grade 16×11 com istmo, cidades com HP, míssil, preços/custos/rendimentos, combate e IA são desta conversão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8**/**6**/**7** movem o cursor, **M** ou espaço seleciona/move, **A**/**N**/**I**/**V**/**O**/**T** são a economia e o míssil, **ENTER** termina o turno, **H** ajuda no título, **D** habilidade, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem o cursor, **fogo** seleciona/move, fogo sobre a **sua cidade** recruta exército e fogo na faixa inferior termina o turno (bolsa, petróleo, navio e míssil são só no teclado). No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/conflict.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só a célula que muda é redesenhada, mais o HUD quando muda —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `conflict.wav/.cas`, `conflict-basic.wav/.cas` | 15560 / 15313 | $3DC8 / $3FA6 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `conflict-mono.wav/.cas`, `conflict-mono-basic.wav/.cas` | 15601 / 15354 | $3DF1 / $3FCF |
| Blocos SG6 64×48 ($80=$60) | `conflict-sg6.wav/.cas`, `conflict-sg6-basic.wav/.cas` | 15573 / 15326 | $3DD5 / $3FB3 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- A descrição pública fixa só o núcleo (dois países, tomar a cidade rival, bolsa/petróleo/pirataria pagando exércitos e navios); tabuleiro na tela contra o computador, grade, istmo, HP das cidades, míssil, preços, rendimentos, combate e IA são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. Máximo de 16 unidades em campo. O placar espelhado combina tesouro, território, capturas, pirataria e ações.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (34 verificações cada, verde): título, ajuda, D girando a habilidade de 1 a 5, começo pelo teclado com tesouro/unidades/turno, cursor nas quatro direções, seleção e marcha do exército, recrutar (A), comprar e vender ações (I/V), comprar navio (N), prospectar petróleo (O), míssil (T), pirataria capturando o neutro, ENTER encerrando o turno com ação do rival e renda, vitória tomando a cidade rival, jogar de novo, X e começo/cursor/seleção/movimento/fim de turno pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
