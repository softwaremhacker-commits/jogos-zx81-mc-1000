# Table and Graph — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 388 da frente ZX 81 - MC 1000. A **tabela de
valores X:Y** e o **gráfico de barras** do programa
original viram partida: seis valores para **X = 1 a 6**
aparecem na tabela e nas barras, e o jogador responde
entre **quatro cartões** — qual X tem o maior Y, qual
tem o menor Y ou qual é o Y de um X dado — antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Saddler and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Table and Graph**, programa do livro **Getting
  Acquainted With Your ZX81**, de Tim Hartnell (Creative
  Computing Press, **1982**), página **11**;
- o sumário da edição lista “TABLE AND GRAPH” na página
  11, entre Squares (p. 10) e Arithmetic Mean (p. 11), na
  seção de aplicações sérias do ZX81 — programa do corpo
  do livro, não coluna de outra máquina.

Anti-duplicado: slug `table-and-graph`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`tableandgraph`, `table-graph` e “table and graph” (sem
ocorrência); a página 11 desse livro estava livre. A
pasta reservada `cogitado-saddler-rat/` foi renomeada
para `table-and-graph/` só após confirmar que o destino
não existia; as irmãs da sequência 388 reivindicaram
`butterfly`, `double-sine-wave` e
`incredible-disappearing-ram`, sem colisão com este
título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“TABELA+GRAFICO”**, a tabela em duas
  fileiras (“1:6 2:4 3:3” / “4:5 5:1 6:2”), as **seis
  barras** do gráfico (da esquerda para a direita,
  X = 1 a 6), a pergunta em destaque (“X DO MAIOR Y?”,
  “X DO MENOR Y?” ou “Y PARA X=4?”) e **quatro cartões**
  de resposta em grade 2×2, com o cursor “>” no cartão
  escolhido. Os seis valores Y são sempre distintos, por
  desenho, para maior e menor serem únicos.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem um gráfico novo.
  Erro ou tempo esgotado mostra “ERA …” com a resposta
  certa, zera a sequência e custa **uma vida**.
- **Nível (A):** valores Y de 1 até 6/8/9 e tempo de
  20/15/10 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número do gráfico, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era um programa de demonstração/aplicação
  sem jogador: ele montava a tabela de valores e o
  gráfico correspondente. Responder perguntas sobre a
  tabela e as barras entre quatro cartões, os três tipos
  de pergunta, os valores Y sempre distintos, o tempo por
  gráfico, os níveis de faixa de Y, as vidas, a cota de
  6/10 acertos, os pontos e os bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm a tabela X:Y e o gráfico de barras dos valores.
- Na SG6 a tela vai em blocos, com tabela, barras,
  cartões e placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/table-and-graph.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `table-and-graph.wav` / `table-and-graph.cas` | `table-and-graph-basic.wav` / `table-and-graph-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `table-and-graph-mono.wav` / `table-and-graph-mono.cas` | `table-and-graph-mono-basic.wav` / `table-and-graph-mono-basic.cas` |
| SG6 em blocos | `table-and-graph-sg6.wav` / `table-and-graph-sg6.cas` | `table-and-graph-sg6-basic.wav` / `table-and-graph-sg6-basic.cas` |

Na CG6, fundo azul com tabela, pergunta e cartões
amarelos e valores e barras em vermelho. Na RG6, tudo
preto sobre fundo branco. Na SG6, a tela em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tabela,
  barras, cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `table-and-graph` | `$2F4C` |
| `table-and-graph-basic` | `$312A` |
| `table-and-graph-mono` | `$2F6F` |
| `table-and-graph-mono-basic` | `$314D` |
| `table-and-graph-sg6` | `$3081` |
| `table-and-graph-sg6-basic` | `$325F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê valores Y, faixa, tipo de pergunta, X alvo, cartões
  e cursor da memória e confere que os valores são
  distintos dentro da faixa e que a resposta confere com
  a tabela/gráfico (maior/menor únicos) — movimentos do
  cursor nas quatro direções, Q inerte no teclado, cota
  de 6 acertos pelo teclado com vida extra na metade,
  pausa, cota 10, acerto pelo joystick 1 e derrota por
  erros:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
