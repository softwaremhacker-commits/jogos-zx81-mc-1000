# How Many Blocks — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 285 da frente ZX 81 - MC 1000. Uma pilha de blocos
coloridos aparece na arena; conte quantos são e escolha o
cartão com o número certo antes que o relógio acabe — no
difícil, a pilha some e vale a memória.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Partridge”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **How Many Blocks**, de **Kelly**, type-in **ZX80/ZX81**
  em **SYNC**, vol. 2 nº 5, **setembro/outubro de 1982**,
  página **50**;
- o sumário da revista o descreve como “programa para
  crianças em idade pré-escolar” e o índice do
  Timex/Sinclair Computers o cataloga para ZX80, ZX81 e
  TS 1000, como type-in.

Anti-duplicado: slug `how-many-blocks`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `the-fox-and-the-partridge/` foi renomeada para
`how-many-blocks/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 contagens), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Conte os blocos da pilha e escolha entre os **quatro
  cartões** numerados embaixo da arena: **O/P** move a seta
  sobre o cartão e **M** (ou fogo) confirma. No joystick 1,
  esquerda/direita e fogo fazem o mesmo.
- **Níveis:** fácil, **3 a 9 blocos** sempre visíveis e
  relógio de **45 s**; normal, **6 a 15 blocos** e relógio
  de **40 s**; difícil, **10 a 24 blocos**, a pilha **some
  após 8 s** e a contagem é de memória, com relógio de
  **35 s**. Cartão errado custa **5 segundos**; tempo
  esgotado custa uma vida.
- Acerto vale 50 + 25 por nível + segundos restantes.
- **Cota:** 6 contagens (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas
  de informação mostram a pergunta (`QUANTOS BLOCOS?`) e
  tempo/nível (`TEMPO 38 FACIL`). Um mascote passeia pelo
  topo da arena.

## Adaptações declaradas

- Do original vêm o título, o público pré-escolar e a ideia
  de contar blocos na tela. Os quatro cartões de resposta,
  os níveis com quantidades e visibilidade da pilha, o
  relógio, cartão errado custando tempo, cota, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/how-many-blocks.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `how-many-blocks.wav` / `how-many-blocks.cas` | `how-many-blocks-basic.wav` / `how-many-blocks-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `how-many-blocks-mono.wav` / `how-many-blocks-mono.cas` | `how-many-blocks-mono-basic.wav` / `how-many-blocks-mono-basic.cas` |
| SG6 em blocos | `how-many-blocks-sg6.wav` / `how-many-blocks-sg6.cas` | `how-many-blocks-sg6-basic.wav` / `how-many-blocks-sg6-basic.cas` |

Na CG6, fundo azul, blocos amarelos e vermelhos, moldura e
seta verdes e cartão ativo verde com borda vermelha. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `how-many-blocks` | `$32DB` |
| `how-many-blocks-basic` | `$34B9` |
| `how-many-blocks-mono` | `$32A3` |
| `how-many-blocks-mono-basic` | `$3481` |
| `how-many-blocks-sg6` | `$325F` |
| `how-many-blocks-sg6-basic` | `$343D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que conta
  os blocos na grade, move a seta e confirma o cartão certo
  — fecha a cota de 6 contagens pelo teclado e uma contagem
  pelo joystick 1, além de cartão errado custando 5 s, pilha
  sumindo no difícil, tempo esgotado, pausa, cota 10 e
  derrota por vidas:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
