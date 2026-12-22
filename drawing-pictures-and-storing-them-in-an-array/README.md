# Drawing Pictures and Storing Them in an Array — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 433 da frente ZX 81 - MC 1000.
Desenhar e guardar: o programa 9a do livro
desenha figuras e as guarda numa matriz
(array) de 16K para recuperar depois. O
jogador escolhe a resposta certa entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Samurais Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica.
Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Drawing Pictures and Storing Them in an
  Array**, programa **9a** (16K) do Apêndice 3
  (Programs for the ZX81) de **ZX81 BASIC
  Book**, de **Robin Norman**, **Newnes**,
  **1982**, página **132**;
- a lista de programas do livro foi conferida:
  o 9a é listagem própria, distinta do
  programa 9 **Drawing Pictures** (1K), página
  131, já convertido antes nesta frente.

Anti-duplicado: slug
`drawing-pictures-and-storing-them-in-an-array`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto —
livres.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): quantas células têm
  as linhas dadas (8 colunas); quantas linhas
  formam as células dadas (8 por linha); quantas
  linhas de 10 formam as células dadas; quantos
  pontos ficam guardados, metade dos pontos
  dados; quantas células de 2 bytes formam os
  bytes dados; quantas matrizes têm os desenhos
  (2 cada); e quantos valores guardam N bits de
  0 ou 1 por célula.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas das células de 2 bytes e
  dos valores dos bits. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é a listagem 9a do apêndice do
  livro; virou partida solo curta: quiz de 4
  cartões sobre desenhar e guardar na matriz
  (linhas, colunas, células, pontos guardados e
  matrizes), 7 perguntas girando com valores
  sorteados, distratores, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm o tema e a matriz
  que guarda o desenho.
- Os fatores 8 colunas, 10 por linha, metade
  guardada e 2 bytes por célula / 2 matrizes por
  desenho são valores redondos de exercício
  sobre esse conteúdo, declarados no enunciado
  de cada pergunta.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/drawing-pictures-and-storing-them-in-an-array.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `drawing-pictures-and-storing-them-in-an-array.wav` / `.cas` | `drawing-pictures-and-storing-them-in-an-array-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `drawing-pictures-and-storing-them-in-an-array-mono.wav` / `.cas` | `drawing-pictures-and-storing-them-in-an-array-mono-basic.wav` / `.cas` |
| SG6 em blocos | `drawing-pictures-and-storing-them-in-an-array-sg6.wav` / `.cas` | `drawing-pictures-and-storing-them-in-an-array-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `drawing-pictures-and-storing-them-in-an-array` | `$3392` |
| `drawing-pictures-and-storing-them-in-an-array-basic` | `$3570` |
| `drawing-pictures-and-storing-them-in-an-array-mono` | `$33B5` |
| `drawing-pictures-and-storing-them-in-an-array-mono-basic` | `$3593` |
| `drawing-pictures-and-storing-them-in-an-array-sg6` | `$3536` |
| `drawing-pictures-and-storing-them-in-an-array-sg6-basic` | `$3714` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa da forma e do valor
  perguntado, confere distratores distintos e
  na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
