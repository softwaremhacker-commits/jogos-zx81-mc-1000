# The Magic Forest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 305 da frente ZX 81 - MC 1000. Uma floresta
quadrada de casas numeradas fica entre dois santuários:
entre pela esquerda, atravesse somando à sua carga
mágica o número de cada casa pisada — sem vai-um, de
modo que 5 + 7 = 2 — e só emerja pela direita com a
carga de volta a zero.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goose and
the Crane”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 distinta confirmada desse título — só
o conto. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **The Magic Forest**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81** (ao menos 4K de RAM);
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **6**, página
  **21**;
- o corpo da edição confere a mecânica: o computador
  desenha uma floresta quadrada de casas numeradas, o
  número é a carga mágica daquele ponto, o jogador move
  um cursor da esquerda para o santuário do outro lado e
  a carga de cada casa encontrada soma à sua ignorando
  os vai-uns (5 + 7 = 2, 8 + 6 = 4, 3 + 7 = 0); o
  objetivo é emergir com carga zero, e o programa conta
  quantos movimentos foram necessários.

Anti-duplicado: slug `the-magic-forest`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `magic-forest` e `magicforest` —
livres. A pasta reservada `the-goose-and-the-crane/` foi
renomeada para `the-magic-forest/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 florestas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou o joystick 1) anda uma casa por vez,
  inclusive de volta ao santuário da esquerda. Entrar
  numa casa soma o dígito dela à carga, módulo 10; pisar
  de novo soma de novo. A casa pisada fica marcada
  (rastro) e a sua posição aparece destacada.
- A saída da direita só aceita carga **zero**: tentar
  sair com carga diferente é recusado, sem gastar
  movimento. **M** (ou fogo) mostra quanto falta para
  zerar.
- O nível muda o tamanho da floresta e o limite de
  movimentos: **fácil 6×6 / 40 movimentos**, **normal
  8×8 / 60**, **difícil 10×10 / 80** (o tamanho do
  original). Estourar o limite custa uma vida e recomeça
  a floresta. Alcançar uma coluna nova vale **10
  pontos**; emergir vale **300 pontos** mais **5 por
  movimento** que sobrou do limite.
- **Cota:** 2 florestas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, florestas/cota e vidas; as
  linhas de informação mostram carga, movimentos/limite,
  número da floresta e quanto falta para zerar.

## Adaptações declaradas

- No original a floresta é sempre 10×10 e o programa só
  conta os movimentos; aqui o nível (A) varia o tamanho
  (6/8/10) e impõe limite de movimentos, e cota de
  florestas, vidas, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Para a floresta nunca nascer sem saída, uma trilha
  oculta de uma casa por coluna é garantida: a casa final
  dela é ajustada para a soma da trilha fechar zero
  módulo 10. O rastro das casas pisadas e o M que mostra
  a falta também são acréscimos. Do original vêm a
  floresta numerada, os santuários dos dois lados, a soma
  sem vai-um, emergir só com zero e a contagem de
  movimentos.
- Na SG6 os dígitos das casas são padrões próprios de
  3×3 vazados na casa amarela (o 8 é o bloco cheio),
  pois o glifo de texto em blocos não distingue todos os
  dígitos nesse tamanho.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-magic-forest.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-magic-forest.wav` / `the-magic-forest.cas` | `the-magic-forest-basic.wav` / `the-magic-forest-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-magic-forest-mono.wav` / `the-magic-forest-mono.cas` | `the-magic-forest-mono-basic.wav` / `the-magic-forest-mono-basic.cas` |
| SG6 em blocos | `the-magic-forest-sg6.wav` / `the-magic-forest-sg6.cas` | `the-magic-forest-sg6-basic.wav` / `the-magic-forest-sg6-basic.cas` |

Na CG6, fundo azul, casas verdes com dígito amarelo, casa
pisada vermelha, posição amarela com dígito azul,
santuários vermelhos e textos amarelos/vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, casas
amarelas com dígito vazado sobre fundo preto, posição
verde, rastro azul, santuários vermelhos e o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a casa que o jogador deixa, a
  que ele entra e os santuários são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-magic-forest` | `$2D43` |
| `the-magic-forest-basic` | `$2F21` |
| `the-magic-forest-mono` | `$2D61` |
| `the-magic-forest-mono-basic` | `$2F3F` |
| `the-magic-forest-sg6` | `$2ECF` |
| `the-magic-forest-sg6-basic` | `$30AD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê os dígitos e resolve a travessia em BFS sobre
  (x, y, carga) — fecha a cota de 2 florestas pelo
  teclado e uma floresta pelo joystick 1, além de passo
  inválido, dica do M, pausa, cota 3 e derrota estourando
  o limite de movimentos:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
