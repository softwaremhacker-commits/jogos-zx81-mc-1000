# Loops Within Loops — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 399 da frente ZX 81 - MC 1000. Um laço dentro
do outro: o jogador lê o `FOR J` por fora e o `FOR K`
por dentro e prevê a saída — quantos `PRINT`, qual o
último `J+K` ou `J*K`, quantos blocos — entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ploughwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Loops Within Loops**, capítulo 17 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **53–55**;
- o corpo da edição confere a mecânica: laços separados
  podem reusar a mesma variável de controle (J nos dois);
  no laço aninhado, o `K` roda inteiro dentro de cada
  volta do `J`, com duas regras — letras diferentes para
  as variáveis de controle e o laço de dentro totalmente
  dentro do de fora, sem sobrepor as pontas. O capítulo
  desenha o quadrado de soma (`J+K`, com `J` e `K` de 0 a
  5), propõe o exercício do quadrado de multiplicação de
  1 a 7 e monta um quadrado de blocos gráficos 8×8,
  descobrindo que falta um `PRINT` no fim de cada volta
  do `J` para quebrar a linha.

Anti-duplicado: slug `loops-within-loops`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres. As irmãs da
399 reivindicaram em paralelo `flowcharts`,
`in-glorious-array` e `speeding-up-the-input`, sem
colisão com este. A pasta reservada
`cogitado-ploughwright-rat/` foi renomeada para
`loops-within-loops/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 laços), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo, em
  ciclo, com a pergunta no topo e a listagem de 4 linhas
  (10–40): **conta os prints** (voltas de J × voltas de
  K), **último J+K**, **último J\*K** (quadrado de
  multiplicação), **quadrado de soma** (a célula J/K
  pedida), **blocos no total** (o retângulo de blocos
  gráficos), **passo STEP 2** (último J+K com J de dois
  em dois) e **voltas de K** por volta do J.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma. Erro
  ou tempo esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas blocos
  e STEP 2. **Cota:** 6 laços (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, laços/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina laços aninhados no ZX81
  BASIC; virou partida solo curta: prever a saída entre
  4 cartões, 7 temas girando, limites sorteados, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o K dentro do J, as
  letras diferentes, o quadrado de soma, o exercício de
  multiplicação e o quadrado de blocos. As linhas de
  exemplo são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/loops-within-loops.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `loops-within-loops.wav` / `loops-within-loops.cas` | `loops-within-loops-basic.wav` / `loops-within-loops-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `loops-within-loops-mono.wav` / `loops-within-loops-mono.cas` | `loops-within-loops-mono-basic.wav` / `loops-within-loops-mono-basic.cas` |
| SG6 em blocos | `loops-within-loops-sg6.wav` / `loops-within-loops-sg6.cas` | `loops-within-loops-sg6-basic.wav` / `loops-within-loops-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  listagem, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `loops-within-loops` | `$36CD` |
| `loops-within-loops-basic` | `$38AB` |
| `loops-within-loops-mono` | `$36F0` |
| `loops-within-loops-mono-basic` | `$38CE` |
| `loops-within-loops-sg6` | `$3871` |
| `loops-within-loops-sg6-basic` | `$3A4F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema e voltas de J/K, confere que o cartão certo é a
  resposta, move o cursor 2×2 nos quatro sentidos,
  confirma a resposta certa até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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
