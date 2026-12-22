# Mind Reader — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 573 da frente ZX 81 - MC 1000. O computador pensa
num símbolo secreto da grade 4×4 e você lê a mente dele:
palpite, ouça a dica e deduza onde o símbolo está antes de
os palpites acabarem.

## Origem e troca declarada

O cogitado reservado da sequência era **“Eaglepointmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Mind Reader**, type-in **ZX81**;
- revista ***Popular Computing Weekly***, vol. 1, nº 4,
  **13 de maio de 1982**, páginas **8–9**;
- anunciado na edição anterior (vol. 1, nº 3, 6 de maio de
  1982) como o programa que lê os segredos mais íntimos do
  jogador — “play Mind Reader and you'll discover things
  you never even…”.

Anti-duplicado: slug `mind-reader`, título e fonte
revista+edição+página foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen —
livres. Mastermind, Mega Mind, Blaster Mind, Mind That
Meteor, Mind vs Machine e Fastermind são outros jogos, já
convertidos. A pasta reservada
`cogitado-eaglepointmen-apprentice-rat/` foi renomeada para
`mind-reader/` logo ao decidir o substituto, e as pastas de
`sequencia-573/` e `sequencia-574/` foram reconferidas sem
colisão de slug.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 mentes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o cursor pela grade 4×4 de
  símbolos (letras A–P); **M** (ou fogo) palpita na célula
  do cursor. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Cada mente, o computador pensa num símbolo secreto.
  Palpite errado dá dica: **MESMA LINHA!**, **MESMA
  COLUNA!**, **PERTO!** (célula vizinha do segredo) ou
  **LONGE...**, e vale 5 pontos. Palpitar de novo numa
  célula já tentada não conta.
- Palpites por mente: **6** no fácil, **5** no normal,
  **4** no difícil. Acertar lê a mente e vale **100 + 50
  por palpite que sobrou**. Esgotar os palpites revela o
  segredo e custa uma vida.
- **Cota:** 6 mentes (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mentes/cota e vidas; a linha de
  informação mostra os palpites restantes.

## Adaptações declaradas

- O “leitor de mentes” do type-in virou jogo de dedução
  solo: grade 4×4 de símbolos, segredo sorteado, dicas de
  linha/coluna/perto/longe, palpites por nível, cota de
  mentes, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o título
  e a ideia de ler a mente/segredo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mind-reader.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mind-reader.wav` / `mind-reader.cas` | `mind-reader-basic.wav` / `mind-reader-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mind-reader-mono.wav` / `mind-reader-mono.cas` | `mind-reader-mono-basic.wav` / `mind-reader-mono-basic.cas` |
| SG6 em blocos | `mind-reader-sg6.wav` / `mind-reader-sg6.cas` | `mind-reader-sg6-basic.wav` / `mind-reader-sg6-basic.cas` |

Na CG6, fundo azul, grade e textos amarelos, palpites
errados e cursor vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade e o
  cursor são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `mind-reader` | `$2B0A` |
| `mind-reader-basic` | `$2CE8` |
| `mind-reader-mono` | `$2B29` |
| `mind-reader-mono-basic` | `$2D07` |
| `mind-reader-sg6` | `$2C2D` |
| `mind-reader-sg6-basic` | `$2E0B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o segredo da memória (sem escrever nela), confere as dicas
  de mesma linha e mesma coluna, palpite repetido sem custo,
  fecha a cota de 6 mentes pelo teclado e lê uma mente pelo
  joystick 1, além de pausa, cota 10 e derrota esgotando os
  palpites longe do segredo:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
