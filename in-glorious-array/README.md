# In Glorious Array — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 399 da frente ZX 81 - MC 1000. O parque de
caravanas é a matriz `V(3,5)` do capítulo: 15 vagas em
3 linhas e 5 colunas, `0` livre e `1` reservado — e o
jogador atende ao pedido do cliente reservando uma vaga
livre que sirva, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Arkwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **In Glorious Array**, capítulo 25 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**), páginas
  **86–90**;
- o corpo da edição confere a mecânica: variável *dummy*
  guarda o valor anterior para comparar com o novo;
  `DIM D(6)` cria os contadores dos lados do dado e 60
  lançamentos somam com `LET D(T)=D(T)+1`, pelo subscrito;
  matriz multidimensional com `DIM V(3,5)` são 15
  caravanas em 3 linhas e 5 colunas, nomeadas por linha e
  coluna, com `V(m,n)=0` livre e `V(m,n)=1` reservado — o
  programa de reserva pergunta linha e coluna, avisa se a
  vaga já está ocupada e marca `1` ao reservar; com
  `DIM V(3,5,12)` seria por mês.

Anti-duplicado: slug `in-glorious-array`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes sem
hífen, com espaço e tudo junto — livres (*Arrays*, de
*Making the Most of Your ZX81*, é outro jogo já
convertido). As irmãs da 399 reivindicaram em paralelo
`flowcharts`, `loops-within-loops` e
`speeding-up-the-input`, sem colisão com este. A pasta
reservada `cogitado-arkwright-rat/` foi renomeada para
`in-glorious-array/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 reservas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra o parque `V(3,5)` com os valores
  `0`/`1` e o pedido do cliente no topo: **linha** ou
  **coluna** no fácil; no normal entra **linha + coluna
  par/impar**; no difícil, também **evite a linha**. O
  pedido nasce de uma vaga livre sorteada, logo sempre há
  pelo menos uma vaga certa — qualquer vaga livre que
  sirva ao pedido vale.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` casa a casa pela grade 3×5; **M** (ou fogo) reserva.
  Reservar vaga ocupada (`V=1`), vaga que não serve ao
  pedido ou deixar o tempo acabar custa uma vida e mostra
  uma vaga que servia.
- **Nível:** fácil dá 20 s e 4 vagas ocupadas, normal
  15 s e 6 ocupadas, difícil 10 s e 8 ocupadas.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos pedidos de
  paridade e de evite-a-linha. **Cota:** 6 reservas
  (padrão) ou 10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, reservas/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina matrizes no ZX81 BASIC;
  virou partida solo curta: o parque de caravanas
  `V(3,5)` é a tela do jogo, e pedidos por linha, coluna,
  paridade e evite-a-linha, cursor casa a casa, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o `DIM`, os subscritos
  linha/coluna, `0` livre e `1` reservado e o aviso de
  vaga ocupada. A contagem de dados `D(6)` e a variável
  *dummy* do capítulo ficam citados na origem, sem virar
  mecânica.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/in-glorious-array.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `in-glorious-array.wav` / `in-glorious-array.cas` | `in-glorious-array-basic.wav` / `in-glorious-array-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `in-glorious-array-mono.wav` / `in-glorious-array-mono.cas` | `in-glorious-array-mono-basic.wav` / `in-glorious-array-mono-basic.cas` |
| SG6 em blocos | `in-glorious-array-sg6.wav` / `in-glorious-array-sg6.cas` | `in-glorious-array-sg6-basic.wav` / `in-glorious-array-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pedido,
  grade, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `in-glorious-array` | `$2F49` |
| `in-glorious-array-basic` | `$3127` |
| `in-glorious-array-mono` | `$2F6C` |
| `in-glorious-array-mono-basic` | `$314A` |
| `in-glorious-array-sg6` | `$3075` |
| `in-glorious-array-sg6-basic` | `$3253` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  pedido, vaga alvo e grade, confere que o alvo está livre
  e satisfaz o pedido e que ocupadas/livres batem, move o
  cursor 3×5 nos quatro sentidos, reserva a vaga certa até
  fechar a cota de 6 pelo teclado e uma pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
