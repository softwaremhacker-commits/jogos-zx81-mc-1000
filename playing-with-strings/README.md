# Playing with Strings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 398 da frente ZX 81 - MC 1000. Brincar com
textos no ZX81 é contar letras, achar códigos e fatiar
palavras — e o jogador escolhe a resposta certa entre
quatro cartões antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wainwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Playing with Strings**, capítulo 24 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **82–85**;
- o corpo da edição confere a mecânica: os macacos
  datilografando Shakespeare geram letras com `CHR$` de
  código **38 a 63** (as letras A a Z do ZX81); `CODE`
  dá o código do primeiro caractere do texto e `LEN`
  conta os caracteres, inclusive espaços; a fatia
  `s(m TO n)` corta do m-ésimo ao n-ésimo caractere e
  `s(n)` pega uma letra só, contando a partir do 1
  (exemplos `SPORTSMAN` e `CAKE`); a palavra sai ao
  contrário e em letras inversas somando **128** ao
  `CODE`; o exercício 24.1, **Ants**, pede reconhecer
  palavras que começam ou terminam em `ANT`.

Anti-duplicado: slug `playing-with-strings`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres.
Uma irmã da 398 reivindicou `graphics-ride-again` em
paralelo, sem colisão com este título. A pasta reservada
`cogitado-wainwright-rat/` foi renomeada para
`playing-with-strings/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo, em
  ciclo, sobre uma palavra sorteada (`W=APPLE`):
  **LEN** (quantas letras?), **CODE** (código da primeira
  letra, A=38 até Z=63), **CHR** (que letra tem este
  código?), **letra N** (a n-ésima letra, contando do 1),
  **fatia M até N** (o pedaço da palavra), **inverso
  +128** (o `CODE` da letra n mais 128) e **ANTS**
  (o `ANT` está no início, no fim, nos dois ou em
  nenhum?).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** A–D em 2×2; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e mostra
  a resposta certa.
- **Nível:** fácil dá 20 s por rodada e mostra uma dica
  (por exemplo `A=38 B=39 C=40`), normal 15 s e difícil
  10 s, sem dica.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas fatia e
  ANTS. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro apresenta as funções de texto do
  ZX81 BASIC; virou partida solo curta: quiz de 4
  cartões girando pelos 7 temas, palavras sorteadas de
  uma lista curta (incluindo `SPORTSMAN`, `CAKE`,
  `APPLE`, `BEETLE` e `SHAKESPEARE`, citadas no
  capítulo), distratores vizinhos da resposta — nas
  fatias, pedaços vizinhos da mesma palavra, sem texto
  repetido entre cartões —, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente. Do
  original vêm os códigos 38–63, o `LEN`, o `CODE`, a
  fatia `s(m TO n)`, a letra `s(n)`, o inverso com
  +128 e o exercício ANTS.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; na tela o `$` de `W$`/`CHR$` é omitido por não
  existir na fonte de blocos do jogo.

## Versões e fitas

O mesmo fonte C (`src/playing-with-strings.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `playing-with-strings.wav` / `playing-with-strings.cas` | `playing-with-strings-basic.wav` / `playing-with-strings-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `playing-with-strings-mono.wav` / `playing-with-strings-mono.cas` | `playing-with-strings-mono-basic.wav` / `playing-with-strings-mono-basic.cas` |
| SG6 em blocos | `playing-with-strings-sg6.wav` / `playing-with-strings-sg6.cas` | `playing-with-strings-sg6-basic.wav` / `playing-with-strings-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tema,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `playing-with-strings` | `$3990` |
| `playing-with-strings-basic` | `$3B6E` |
| `playing-with-strings-mono` | `$39B3` |
| `playing-with-strings-mono-basic` | `$3B91` |
| `playing-with-strings-sg6` | `$3ABC` |
| `playing-with-strings-sg6-basic` | `$3C9A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema e parâmetros, confere a resposta recalculando a
  função de texto do tema sobre a palavra sorteada, move
  o cursor 2×2 nos quatro sentidos, confirma o cartão
  certo até fechar a cota de 6 pelo teclado e um acerto
  pelo joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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
