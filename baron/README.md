# Baron — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 75 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Crusader Kings III**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Crusader Kings III é o jogo de grande estratégia medieval da Paradox (2020, Windows/macOS/Linux; depois PlayStation 5 e Xbox Series), sem edição para o ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido neste conjunto: **Baron** (Temptation Software, consta da lista pública de jogos do ZX81), descrito publicamente como gerir um pequeno feudo medieval — todos começam com a mesma terra, camponeses e caixa, e o jogador pode cuidar das colheitas e comprar terra pacificamente ou contratar mercenários e pilhar os vizinhos. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição.

## Como jogar

Você e **três barões vizinhos** começam iguais: **100 de terra, 100 camponeses, 500 de caixa**. A cada **ano** (10 no total), mova o cursor no menu, ajuste a **quantidade (10–50)** e confirme as ações que quiser, quantas vezes o caixa permitir:

- **Comprar terra** — 5 por unidade de terra.
- **Contratar mercenários** — quantidade/5 mercenários, a 20 cada (custo total = quantidade × 4).
- **Alimentar camponeses** — 2 por ração; no fim do ano, quem não comeu vai embora (metade dos não alimentados). Alimentados, os camponeses crescem.
- **Pilhar vizinho** — uma vez por ano, contra o vizinho mais fraco: seus mercenários atacam a defesa dele (mercenários + terra). Vencendo, rouba terra e ouro e pode eliminar o feudo; perdendo, perde metade dos mercenários.
- **Encerrar ano: colheita** — rende terra × 2 + camponeses de caixa, mercenários custam 10 de soldo cada, pode haver seca ou feira, e os vizinhos jogam o turno deles (colhem, compram terra, contratam mercenários e podem pilhar você se estiverem bem mais fortes).

**Vence** quem conquistar todos os feudos ou tiver a maior **riqueza** (caixa + terra × 5 + camponeses × 2 + mercenários × 20) ao fim dos 10 anos. Ficar sem camponeses ou com dívida acima de 300 arruína o feudo. **A** no título gira a **dificuldade 1–3** (vizinhos mais agressivos), **H** mostra a ajuda e **T** volta ao título.

Adaptações declaradas: a descrição pública fixa o tema (feudo, terra/camponeses/caixa iguais no início, colheitas, compra de terra, mercenários e pilhagem); o menu por cursor, os preços, os 10 anos, os três vizinhos com turno próprio, seca/feira e a fórmula da riqueza são desta conversão. O painel mostra terra e mercenários dos vizinhos (o caixa deles fica oculto).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **K/S** movem o cursor, **O/P** ajustam a quantidade, **M** confirma.
- **Joystick 1**: comece com o **fogo**; direções movem o cursor e ajustam a quantidade, **fogo** confirma. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/baron.c`, z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM, desenho incremental — cena estática e painel/menu redesenhados só nas linhas que mudam —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `baron.wav/.cas`, `baron-basic.wav/.cas` | 12029 / 11782 | $2FFD / $31DB |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `baron-mono.wav/.cas`, `baron-mono-basic.wav/.cas` | 12056 / 11809 | $3018 / $31F6 |
| Blocos SG6 64×48 ($80=$60) | `baron-sg6.wav/.cas`, `baron-sg6-basic.wav/.cas` | 11400 / 11153 | $2D88 / $2F66 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: painel e menu vão em letras de bloco, e cada célula de bloco tem uma só cor. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (29 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título, dificuldade girando 1–2–3–1, ajuda, começo pelo teclado (ano 1, feudos iguais), cursor nas quatro direções, **comprar 20 de terra**, **contratar 4 mercenários**, **alimentar 100 camponeses**, **pilhar um vizinho** (e a segunda pilhagem no ano recusada), **colheita encerrando o ano** e **os 10 anos até o fim** com riqueza final, sem pokes; pelo joystick (incluindo Q como baixo) cursor nas quatro direções, compra pelo fogo e colheita. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
