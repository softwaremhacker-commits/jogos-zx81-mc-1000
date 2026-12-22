# Number Base Conversion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 379 da frente ZX 81 - MC 1000. Um número
aparece em uma base — decimal, binária ou hexadecimal —
e você escolhe entre quatro cartões a conversão exata
para a base pedida, antes que o tempo esgote. As
lâmpadas no meio da tela mostram os bits do valor.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Painter and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Number Base Conversion**, programa **ZX81 1K**
  número **8** do Apêndice 3 (*Programs for the ZX81*) de
  ***ZX81 BASIC Book***, de **Robin Norman**;
- editora **Newnes Microcomputer Books**, **1982**,
  página **130**;
- o corpo do livro confere a mecânica: o programa
  converte números da **base dez para a base dois ou
  vice-versa**, conforme a escolha do usuário, e sugere
  tentar outras bases — com a **hexadecimal** citada
  como importante.

Anti-duplicado: slug `number-base-conversion`, título e
fonte livro+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com/sem hífen e tudo junto — livres.
*Rectangles*, *Bar Chart*, *Reaction* e *Sales Chart*
(programa 4 do mesmo livro), já convertidos, são outros
programas. A pasta reservada `cogitado-painter-rat/` foi
renomeada para `number-base-conversion/` só após
confirmar que o destino não existia e que as pastas irmãs
da sequência 379 não haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de cima mostra o desafio, por exemplo
  `01111 BIN>DEC?`; as duas linhas seguintes mostram os
  **quatro cartões** na base de destino, na ordem
  esquerda-direita, cima-baixo. O cartão selecionado
  muda de cor (na RG6 ganha miolo branco) e a barra
  verde é o relógio. As **lâmpadas** mostram os bits do
  valor, de 128 a 1.
- **O/P** (ou esquerda/direita do joystick 1) escolhe o
  cartão e **M** (ou fogo) confirma. Cartão com a
  conversão exata acerta: **100 pontos** mais o tempo
  restante dividido por 10. Errar, ou deixar o tempo
  esgotar, custa **uma vida** e revela a conversão
  (`ERA 15!`).
- **Nível (A):** fácil só DEC↔BIN com valores até 31 e
  **18 segundos**; normal soma DEC↔HEX, valores até 99
  e **14 segundos**; difícil soma BIN↔HEX, valores até
  255 nas conversões com decimal e **10 segundos**.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; os
  blocos da base marcam o progresso na cota.

## Adaptações declaradas

- O original era uma calculadora de conversão sobre
  números digitados, sem pontuação. Os valores
  sorteados, os quatro cartões, o relógio, os níveis, as
  vidas, a cota de 6/10 acertos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
- A base **hexadecimal** entra como o próprio livro
  sugere tentar; binários são mostrados com largura fixa
  (5 bits no fácil, 6 nos demais) e hexadecimais com
  dois dígitos.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/number-base-conversion.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `number-base-conversion.wav` / `number-base-conversion.cas` | `number-base-conversion-basic.wav` / `number-base-conversion-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-base-conversion-mono.wav` / `number-base-conversion-mono.cas` | `number-base-conversion-mono-basic.wav` / `number-base-conversion-mono-basic.cas` |
| SG6 em blocos | `number-base-conversion-sg6.wav` / `number-base-conversion-sg6.cas` | `number-base-conversion-sg6-basic.wav` / `number-base-conversion-sg6-basic.cas` |

Na CG6, fundo azul, desafio e cartões vermelhos,
lâmpadas de bit amarelas e vermelhas, cartões verdes e o
selecionado amarelo. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `number-base-conversion` | `$35BF` |
| `number-base-conversion-basic` | `$379D` |
| `number-base-conversion-mono` | `$3575` |
| `number-base-conversion-mono-basic` | `$3753` |
| `number-base-conversion-sg6` | `$35FA` |
| `number-base-conversion-sg6-basic` | `$37D8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o valor e as bases, move o cursor até o cartão da
  conversão exata e confirma — fecha a cota de 6 pelo
  teclado e acerta pelo joystick 1, além de erro que
  custa vida, Q inerte, pausa, cota 10 e derrota por
  tempo esgotado:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
