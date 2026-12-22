# Data Sort — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 387 da frente ZX 81 - MC 1000. A **lista de
números** do programa original vira partida: de cinco a
sete números embaralhados aparecem na tela e o jogador
**pega sempre o maior restante**, montando embaixo a
fileira da **ordem decrescente**, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dyer and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Data Sort**, programa do livro **Getting Acquainted
  With Your ZX81**, de Tim Hartnell (Creative Computing
  Press, **1982**), página **12**;
- o corpo da edição confere a mecânica: o programa
  aceita até 100 números um a um — positivos, negativos
  ou mistos — e, ao receber 0, ordena a lista do maior
  para o menor (descending order) e a imprime.

Anti-duplicado: slug `data-sort`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`datasort` e “data sort” com espaço; `alphasort`,
`alphabetical-sorting` e `assortment-of-sorts` são outros
programas (ordenação de letras/palavras), e a página 12
desse livro estava livre. A pasta reservada
`cogitado-dyer-rat/` foi renomeada para `data-sort/` só
após confirmar que o destino não existia; as irmãs da
sequência 387 reivindicaram em paralelo
`overlapping-spirals` e `dice-rolls`, não este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 listas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra os **números embaralhados** em fileiras
  de três, com o cursor “>” no número escolhido, e
  embaixo a fileira **“ORDEM:”**, que vai sendo montada
  do maior para o menor. Número já pegado vira “--” na
  lista e aparece na fileira da ordem.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  números; **M** (ou fogo) **pega** o número. Pegar o
  maior restante vale **20 pontos**; completar a lista
  vale **100 pontos** mais 5 por segundo restante e 10
  por lista da sequência atual. Pegar um número que não
  é o maior, ou o tempo acabar, mostra “MAIOR ERA …”,
  zera a sequência e custa **uma vida**. Tentar pegar de
  novo um número já pegado não custa vida.
- **Nível (A):** 5 números de 1 a 99 / 6 números de
  −49 a 99 / 7 números de −99 a 99 (negativos entram
  nos níveis altos, como no original misto) e tempo por
  lista de 30/25/20 segundos (fácil/normal/difícil).
  Os números de cada lista são sempre distintos.
- **Cota:** 4 listas (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, listas/cota e vidas; a linha
  de informação mostra o número da lista, o tempo e a
  sequência de listas.

## Adaptações declaradas

- O original era um utilitário sem jogador: ele só
  recebia os números digitados e imprimia a lista
  ordenada. Pegar o maior restante um a um, os números
  distintos sorteados, o tempo por lista, os níveis de
  quantidade/faixa, as vidas, a cota de 4/6 listas, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vem a lista de
  números mistos (com negativos) ordenada do maior para
  o menor.
- Na SG6 a tela vai em blocos, com números, ordem e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/data-sort.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `data-sort.wav` / `data-sort.cas` | `data-sort-basic.wav` / `data-sort-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `data-sort-mono.wav` / `data-sort-mono.cas` | `data-sort-mono-basic.wav` / `data-sort-mono-basic.cas` |
| SG6 em blocos | `data-sort-sg6.wav` / `data-sort-sg6.cas` | `data-sort-sg6-basic.wav` / `data-sort-sg6-basic.cas` |

Na CG6, fundo azul com números vermelhos e textos
amarelos. Na RG6, tudo preto sobre fundo branco. Na SG6,
a tela em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (números,
  ordem, informação, placar) são redesenhadas, com cache
  de linhas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `data-sort` | `$3005` |
| `data-sort-basic` | `$31E3` |
| `data-sort-mono` | `$3028` |
| `data-sort-mono-basic` | `$3206` |
| `data-sort-sg6` | `$3131` |
| `data-sort-sg6-basic` | `$330F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê números, maior restante, pegados e ordem da memória
  e confere que a fileira montada é a lista em ordem
  decrescente — movimentos do cursor nas quatro
  direções, Q inerte no teclado, repegar sem custo, cota
  de 4 listas pelo teclado com vida extra na metade,
  pausa, cota 6, pegada pelo joystick 1 no nível normal
  (com negativos) e derrota por erros:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
