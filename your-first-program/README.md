# Your First Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 402 da frente ZX 81 - MC 1000. Seu
primeiro programa: o jogador lê a listagem curta e
escolhe a resposta certa — linhas que sobram depois
do `NEW`, aspas que faltam para fechar o par, linha
final do report, caracteres do literal impresso,
linhas que ficam na memória, quantos são comandos e
quantos comandos falham — entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Potters
Apprentice and the Rat”** (conto/fábula clássica). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente, ele
foi substituído por um programa ZX81 confirmado ainda
não convertido:

- **Your First Program**, capítulo 5 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **12–14**;
- o corpo da edição confere a mecânica: `NEW` apaga
  o programa velho da memória; comandos (`NEW`,
  `NEWLINE`, `RUN`) são ordens de fora do programa,
  obedecidas uma vez e esquecidas, enquanto
  instruções ficam nas linhas numeradas e valem a
  cada `RUN`; a linha `10 PRINT` de texto literal
  entre aspas, com as aspas vindo em pares — sem o
  par, erro de sintaxe e a linha não entra; na saída
  não aparecem número da linha, cursores nem aspas,
  só o literal; o report `0/10` diz que rodou sem
  problema e acabou na linha 10; o programa fica na
  memória até `NEW` ou desligar, e `NEWLINE` lista
  de novo; `INPUT` como comando dá erro,
  `FOR`/`NEXT`/`PAUSE`/`SCROLL` não servem de
  comando e `CONT` não é instrução.

Anti-duplicado: slug `your-first-program`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres.
As irmãs da 402 reivindicaram em paralelo
`round-and-round-just-ten-times` (primeira escolha
deste conversor, abandonada por colisão com a irmã) e
`talking-to-computers` e
`the-hardware`, sem colisão com este. A pasta
reservada `cogitado-potters-apprentice-rat/` foi
renomeada para `your-first-program/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 programas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com a pergunta no topo e a listagem de 4
  linhas (10–40): **NEW apaga tudo** (linhas que
  sobram), **aspas em pares** (quantas faltam),
  **report final** (linha do `0/...`), **literal
  impresso** (caracteres de `RULE n`, sem linha nem
  aspas), **fica na memória** (linhas após `RUN` e
  `NEWLINE`), **comandos** (`NEW`/`RUN`/`NEWLINE`
  contra o `PRINT` na linha) e **comando falha**
  (`INPUT` que dá erro mais `FOR`/`NEXT`/`PAUSE`/
  `SCROLL` inúteis como comando).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas
  report final e literal impresso. **Cota:** 6
  programas (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, programas/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a escrever o primeiro
  programa no ZX81 BASIC; virou partida solo curta:
  responder entre 4 cartões, 7 temas girando, limites
  sorteados, níveis, tempo, vidas, cota, pontos e
  bônus são acréscimos do padrão da frente. Do
  original vêm o `NEW` que apaga, as aspas em pares e
  o erro de sintaxe, o literal sem linha/cursores/
  aspas, o report `0/linha`, o programa que fica na
  memória, comandos contra instruções e os comandos
  que falham. As linhas de exemplo são novas e curtas
  para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/your-first-program.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `your-first-program.wav` / `your-first-program.cas` | `your-first-program-basic.wav` / `your-first-program-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `your-first-program-mono.wav` / `your-first-program-mono.cas` | `your-first-program-mono-basic.wav` / `your-first-program-mono-basic.cas` |
| SG6 em blocos | `your-first-program-sg6.wav` / `your-first-program-sg6.cas` | `your-first-program-sg6-basic.wav` / `your-first-program-sg6-basic.cas` |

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
| `your-first-program` | `$337D` |
| `your-first-program-basic` | `$355B` |
| `your-first-program-mono` | `$33A0` |
| `your-first-program-mono-basic` | `$357E` |
| `your-first-program-sg6` | `$3521` |
| `your-first-program-sg6-basic` | `$36FF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere a fórmula da
  resposta de cada tema e que o cartão certo é a
  resposta, move o cursor 2×2 nos quatro sentidos,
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
