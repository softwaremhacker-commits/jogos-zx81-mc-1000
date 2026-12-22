# What a Friendly Machine! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 400 da frente ZX 81 - MC 1000. A máquina amigável
guarda palavras em variáveis string `A$` e `B$`, junta,
troca, compara e imprime — e o jogador aponta a saída certa
entre quatro cartões de palavra, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tailors
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só
o conto. Pela regra de troca da frente, ele foi substituído
por um programa ZX81 confirmado ainda não convertido:

- **What a Friendly Machine!**, capítulo 18 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **56–59**;
- o corpo da edição confere a mecânica: a variável string
  `A$` guarda a palavra digitada no `INPUT`; `LET` define e
  troca `A$` e `B$`; `C$=A$+B$` concatena duas strings;
  o `IF` compara strings com `=`, `<>`, `>` e `<`, inclusive
  a ordem de dicionário; `PRINT` mostra na tela e `LPRINT`
  imprime no papel da impressora; o exercício 18.1 pede
  nome, idade e cidade e agradece à pessoa.

Anti-duplicado: slug `what-a-friendly-machine`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `friendly-machine`, `friendlymachine` e
`what a friendly machine` — livres. As irmãs da 400 que
reivindicaram `a-little-punctuation-works-wonders`,
`anyone-can-make-a-mistake` e `arrays-of-strings` em
paralelo não colidem com este. A pasta reservada
`cogitado-tailors-apprentice-rat/` foi renomeada para
`what-a-friendly-machine/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 diálogos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por um dos **7 diálogos**, em ciclo, com
  4 variantes cada e quatro linhas de programa:
  1. **JUNTA A$+B$** — `C$=A$+B$`, escolher o `C$` juntado
     (ex.: `MAR`+`ELO` = `MARELO`, contra a ordem trocada
     e cada pedaço sozinho);
  2. **A$ RECEBE B$** — `A$=B$` troca o conteúdo de `A$`,
     escolher o que o `PRINT A$` mostra;
  3. **IF COMPARA** — `IF A$>B$?`, `IF A$<>B$?` ou
     `IF A$<B$?`, responder `SIM` ou `NAO` (com `IGUAL` e
     `JUNTO` de distratores);
  4. **DICIONARIO** — quem vem antes no dicionário entre
     `A$` e `B$` (contra `AMBOS` e `NENHUM`);
  5. **INPUT E PRINT** — nome digitado no `INPUT A$` e
     `PRINT "OLA"+A$`, escolher a saudação da tela;
  6. **PRINT OU LPRINT** — a palavra sai na `TELA` com
     `PRINT` ou no `PAPEL` com `LPRINT` (contra `FITA` e
     `DISCO`);
  7. **A NOME B CIDADE** — a ficha do exercício: `A$` é o
     nome, `B$` a cidade e `N` a idade; responder o campo
     pedido (`NOME?`, `CIDADE?` ou `IDADE?`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** de palavra em 2×2, embaralhados;
  **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma
  vida e mostra a palavra certa (`ERA ...`).
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos diálogos de
  juntar, dicionário, INPUT, LPRINT e ficha (e no IF quando
  a resposta é `SIM`). **Cota:** 6 diálogos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, diálogos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é um guia de variáveis string para o
  ZX81 BASIC; virou partida solo curta: 7 diálogos de 4
  linhas com 4 variantes cada, cartões de palavra, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o `INPUT` de string, a
  troca por `LET`, a concatenação com `+`, a comparação com
  `IF` (inclusive `<>` e a ordem de dicionário), o
  `PRINT` na tela, o `LPRINT` no papel e a ficha de nome,
  idade e cidade do exercício 18.1. As palavras e os nomes
  são novos e curtos para caber nos cartões; os glifos `$`,
  `<` e aspas foram acrescentados à fonte 3×5 da frente
  para escrever `A$`, `<>` e as strings entre aspas.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/what-a-friendly-machine.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `what-a-friendly-machine.wav` / `what-a-friendly-machine.cas` | `what-a-friendly-machine-basic.wav` / `what-a-friendly-machine-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `what-a-friendly-machine-mono.wav` / `what-a-friendly-machine-mono.cas` | `what-a-friendly-machine-mono-basic.wav` / `what-a-friendly-machine-mono-basic.cas` |
| SG6 em blocos | `what-a-friendly-machine-sg6.wav` / `what-a-friendly-machine-sg6.cas` | `what-a-friendly-machine-sg6-basic.wav` / `what-a-friendly-machine-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (diálogo,
  programa, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `what-a-friendly-machine` | `$388E` |
| `what-a-friendly-machine-basic` | `$3A6C` |
| `what-a-friendly-machine-mono` | `$38B1` |
| `what-a-friendly-machine-mono-basic` | `$3A8F` |
| `what-a-friendly-machine-sg6` | `$39BA` |
| `what-a-friendly-machine-sg6-basic` | `$3B98` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  diálogo e variante, recalcula a palavra certa (junta,
  troca, IF, dicionário, saudação, destino ou campo da
  ficha), confere que o cartão certo traz essa palavra,
  move o cursor 2×2 nos quatro sentidos, confirma a
  palavra certa até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros:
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
