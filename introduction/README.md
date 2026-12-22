# Introduction — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 407 da frente ZX 81 - MC 1000. No quadro,
a abertura do livro: dados o ZX80 de abril de 1980,
o ZX81 de março de 1981 e o livro de dezembro de
1981, o jogador acha o número pedido — ano, mês,
meses entre os dois ou página — e escolhe o cartão
certo entre quatro, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Policemans Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por um capítulo
ZX81 confirmado ainda não convertido:

- **Introduction**, capítulo de abertura de **Making
  the Most of Your ZX81**, de **Tim Hartnell**
  (Reston, 1981), página **1**, com prefácio de Mark
  Charlton;
- o corpo do livro confere: o ZX80 do autor chegou
  em abril de 1980 e os programas do manual não o
  impressionaram; o ZX81 saiu em março de 1981; o
  livro, assinado em Londres em dezembro de 1981,
  promete jogos e programas a quem digitar cada
  listagem no seu ZX81, quase sem perceber que está
  aprendendo a programar.

Anti-duplicado: slug `introduction`, título e fonte
livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres. Candidatos descartados por
colisão: Days of Our Lives, Slot/Fruit Machines,
Moving Graphics, Labyrinth e Lunar Lander (variante
de Lunar Landing, já convertido), todos já
convertidos ou variantes de convertidos. As irmãs
da 407 (cogitados The Librarians Apprentice, The
Janitors Apprentice e The Grocers Apprentice and
the Rat) reivindicam em paralelo — `review/` e
`let-the-longer-games-begin/` já apareceram — sem
colisão com este substituto. A pasta reservada
`cogitado-policemans-apprentice-rat/` foi renomeada
para `introduction/` só após confirmar que o
destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 formas**, em
  ciclo, com os dados no quadro (linhas 10–40):
  **ano do ZX81** (1981), **ano do ZX80** (1980),
  **mês do ZX80** (abril = 4), **mês do ZX81**
  (março = 3), **meses entre** abril de 1980 e
  março de 1981 (11), **página da introdução** (1,
  com os gráficos na página 2) e **mês do livro**
  (dezembro = 12).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores embaralhados e distratores vizinhos;
  **M** (ou fogo) confirma. Erro ou tempo esgotado
  custa uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada com
  distratores afastados, normal 15 s e difícil 10 s
  com distratores colados na resposta.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas formas meses entre e mês do livro. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o capítulo de abertura de um livro
  de programação para o ZX81, sem jogo; virou
  partida solo curta: achar o número entre 4
  cartões, 7 formas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o tema e os
  dados — as datas do ZX80 e do ZX81, a página da
  introdução e o mês em que o livro foi assinado.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/introduction.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `introduction.wav` / `.cas` | `introduction-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `introduction-mono.wav` / `.cas` | `introduction-mono-basic.wav` / `.cas` |
| SG6 em blocos | `introduction-sg6.wav` / `.cas` | `introduction-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (dados, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `introduction` | `$32D1` |
| `introduction-basic` | `$34AF` |
| `introduction-mono` | `$32F4` |
| `introduction-mono-basic` | `$34D2` |
| `introduction-sg6` | `$3475` |
| `introduction-sg6-basic` | `$3653` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê forma e parâmetros, confere que o cartão
  certo satisfaz a forma (ano/mês/página da
  introdução), move o cursor 2×2 nos quatro
  sentidos, confirma a resposta certa até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
