# Putting in Data — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 401 da frente ZX 81 - MC 1000. Ponha os
dados: o jogador lê a listagem curta e põe o dado
certo — capital com juros de 8% ao ano, linhas do
laço de `INPUT`, porcentagem da nota, consumo em
milhas por galão, ano final, linha do `STOP`/`CONT`
e o que sobra depois do `CLS` — entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Painters
Apprentice and the Rat”** (conto/fábula clássica). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente, ele
foi substituído por um programa ZX81 confirmado ainda
não convertido:

- **Putting in Data**, capítulo 14 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **42–44**;
- o corpo da edição confere a mecânica: `INPUT` para
  pôr valor numa variável (o capital `C` a juros de
  8% ao ano, em vez de redigitar a linha do `LET`),
  `PRINT` de prompt antes do `INPUT` para avisar que
  dado se espera, laço de entrada com `GOTO` de volta
  ao início, tela cheia (report 5/100) pedindo `CLS`
  para limpar a tela antes da nova impressão, `STOP`
  digitado no pause do `INPUT` para sair do laço
  (D/20) e `CONT` para retomar ainda esperando o
  dado, e os exercícios 14.1 (porcentagem da nota) e
  14.2 (consumo em milhas por galão).

Anti-duplicado: slug `putting-in-data`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/`
e em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres. As irmãs
da 401 reivindicaram em paralelo
`tidy-up-your-programs`, `sums-no-problem` e
`saving-programs-and-data`, sem colisão com este. A
pasta reservada `cogitado-painters-apprentice-rat/` foi
renomeada para `putting-in-data/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 dados),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com a pergunta no topo e a listagem de 4
  linhas (10–40): **capital e juros** (`INPUT C` com
  juros de 8% por um ano), **laço de INPUT** (voltas ×
  linhas impressas), **porcentagem** (nota sobre o
  máximo, exercício 14.1), **consumo** (milhas por
  galão, exercício 14.2), **anos de juros** (ano final
  da repetição), **STOP e CONT** (linha em que o
  programa volta a esperar o dado) e **CLS limpa tela**
  (linhas que sobram depois de limpar).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas
  porcentagem e consumo. **Cota:** 6 dados (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, dados/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a pôr dados no ZX81
  BASIC; virou partida solo curta: pôr o dado entre 4
  cartões, 7 temas girando, limites sorteados, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o `INPUT` com
  prompt, o capital a juros de 8%, o laço de entrada,
  o `CLS` da tela cheia, o `STOP`/`CONT` e os dois
  exercícios (porcentagem e consumo). As linhas de
  exemplo são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/putting-in-data.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `putting-in-data.wav` / `putting-in-data.cas` | `putting-in-data-basic.wav` / `putting-in-data-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `putting-in-data-mono.wav` / `putting-in-data-mono.cas` | `putting-in-data-mono-basic.wav` / `putting-in-data-mono-basic.cas` |
| SG6 em blocos | `putting-in-data-sg6.wav` / `putting-in-data-sg6.cas` | `putting-in-data-sg6-basic.wav` / `putting-in-data-sg6-basic.cas` |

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
  (pergunta, listagem, cartões, placar) são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `putting-in-data` | `$351C` |
| `putting-in-data-basic` | `$36FA` |
| `putting-in-data-mono` | `$353F` |
| `putting-in-data-mono-basic` | `$371D` |
| `putting-in-data-sg6` | `$36C0` |
| `putting-in-data-sg6-basic` | `$389E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere que o cartão certo
  é a resposta, move o cursor 2×2 nos quatro sentidos,
  confirma a resposta certa até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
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
