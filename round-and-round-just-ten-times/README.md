# Round and Round — Just Ten Times — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 402 da frente ZX 81 - MC 1000. Gire dez
vezes: o jogador lê a listagem curta e prevê o laço
— voltas do `FOR J=1 TO 10`, valor final de `J`,
voltas com `STEP` subindo, último valor descendo,
raiz quadrada, múltiplos de 4 e o `FOR` sem `NEXT`
— entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Weavers
Apprentice and the Rat”** (conto/fábula clássica). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente, ele
foi substituído por um programa ZX81 confirmado ainda
não convertido:

- **Round and Round — Just Ten Times**, capítulo 16 de
  **Robin Norman**, no livro **ZX81 BASIC Book**
  (Newnes, **1982**), páginas **50–52**;
- o corpo da edição confere a mecânica: o laço manual
  com `LET`/`IF`/`GOTO` girando exatamente dez vezes
  vira `FOR J=1 TO 10` / `NEXT J` com a mesma saída;
  a variável de controle tem uma só letra (A–Z), os
  limites inferior e superior ficam dos dois lados do
  `TO`, ela sobe 1 a cada volta e termina 1 acima do
  limite; `FOR` sem `NEXT` é incorreto mas ignorado e
  `NEXT` sem `FOR` para com erro 1/n ou 2/n; o `STEP`
  faz subir qualquer valor regular ou descer com
  passo negativo (exemplos do capítulo: 1 a 12
  `STEP 3`, 8 a 0 `STEP -1`, 0 a 5 `STEP 0.5`); e os
  exercícios 16.1 (tabela de raízes dos inteiros de 0
  a 16, também com `STEP 2` e `STEP -2`) e 16.2
  (múltiplos de 4 entre 0 e 100 em quatro colunas).

Anti-duplicado: slug `round-and-round-just-ten-times`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. As irmãs da 402
reivindicaram em paralelo `your-first-program`,
`talking-to-computers` e `the-hardware`, sem colisão
com este. A pasta reservada
`cogitado-weavers-apprentice-rat/` foi renomeada para
`round-and-round-just-ten-times/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 laços),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com a pergunta no topo e a listagem de 4
  linhas (10–40): **dez vezes** (voltas do
  `FOR J=1 TO 10`), **J final** (1 acima do limite),
  **STEP sobe** (voltas de 0 até o limite com passo),
  **STEP desce** (último valor descendo até 0),
  **raiz quadrada** (exercício 16.1), **múltiplos 4**
  (quantos de 0 até o limite, exercício 16.2) e
  **FOR sem NEXT** (ignorado: zero voltas).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas
  raiz quadrada e múltiplos 4. **Cota:** 6 laços
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, laços/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina o laço `FOR`/`NEXT`/
  `STEP` no ZX81 BASIC; virou partida solo curta:
  prever o laço entre 4 cartões, 7 temas girando,
  limites sorteados, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente.
  Do original vêm as dez voltas, o `J` final 1 acima
  do limite, o `STEP` subindo e descendo, o `FOR` sem
  `NEXT` ignorado e os dois exercícios (raízes e
  múltiplos de 4). As linhas de exemplo são novas e
  curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/round-and-round-just-ten-times.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `round-and-round-just-ten-times.wav` / `round-and-round-just-ten-times.cas` | `round-and-round-just-ten-times-basic.wav` / `round-and-round-just-ten-times-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `round-and-round-just-ten-times-mono.wav` / `round-and-round-just-ten-times-mono.cas` | `round-and-round-just-ten-times-mono-basic.wav` / `round-and-round-just-ten-times-mono-basic.cas` |
| SG6 em blocos | `round-and-round-just-ten-times-sg6.wav` / `round-and-round-just-ten-times-sg6.cas` | `round-and-round-just-ten-times-sg6-basic.wav` / `round-and-round-just-ten-times-sg6-basic.cas` |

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
| `round-and-round-just-ten-times` | `$33F8` |
| `round-and-round-just-ten-times-basic` | `$35D6` |
| `round-and-round-just-ten-times-mono` | `$341B` |
| `round-and-round-just-ten-times-mono-basic` | `$35F9` |
| `round-and-round-just-ten-times-sg6` | `$359C` |
| `round-and-round-just-ten-times-sg6-basic` | `$377A` |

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
