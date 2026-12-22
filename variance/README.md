# Variance — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 392 da frente ZX 81 - MC 1000. A **tabela de
valor × frequência** do programa original vira partida:
três valores simétricos em torno da média (dada na tela),
com suas frequências, e o jogador completa **“VAR = ?”**
escolhendo um de **quatro cartões** — a variância é a
média dos desvios ao quadrado, ponderada pela frequência.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Embroiderer
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Variance**, do programa **Standard Deviation, Mean,
  Variance** do livro **Getting Acquainted With Your
  ZX81**, de Tim Hartnell (Creative Computing Press,
  **1982**), páginas **13–14**;
- o corpo da edição confere a mecânica: o programa
  apresenta as fórmulas de média, variância e desvio
  padrão, aceita número e frequência item a item (a letra
  **E** corrige um item e a letra **Q** encerra a entrada)
  e imprime média, variância e desvio padrão dos dados.

Anti-duplicado: slug `variance`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen/espaço — livres. `standard-deviation`
(de outro livro) e `arithmetic-mean` (página 11 do mesmo
livro) são programas distintos já convertidos; as
páginas 13–14 desse livro estavam livres. A pasta
reservada `cogitado-embroiderer-rat/` foi renomeada para
`variance/` só após confirmar que o destino não existia
e que as pastas irmãs da sequência 392
(`indy-the-skater`, `sines`) não reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra a **tabela valor × frequência** (ex.:
  `8X1  12X2  16X1`), a **média dada**, o lembrete
  “VAR = MEDIA DOS DESVIOS AO QUAD” e **quatro cartões**
  de resposta em grade 2×2, com o cursor “>” no cartão
  escolhido. A tabela é simétrica em torno da média, logo
  a variância é sempre inteira; os distratores são a
  variância mais o desvio, mais o dobro do desvio e a
  própria média, embaralhados.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma tabela nova.
  Erro ou tempo esgotado mostra “ERA …” com a variância
  certa, zera a sequência e custa **uma vida**.
- **Nível (A):** frequências 1-2-1 com desvio 2/4/6 e
  média 10–30 (variância 2/8/18) / frequências 2-2-2 com
  desvio 3/6/9 e média 15–45 (variância 6/24/54) /
  frequências 3-2-3 com desvio 4/6/8/10 e média 25–70
  (variância 12/27/48/75), com tempo por tabela de
  20/15/10 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da tabela, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era um utilitário sem jogador: ele só
  recebia os dados digitados e imprimia média, variância
  e desvio padrão. Escolher a variância entre quatro
  cartões, a média dada na tela, os distratores, a
  variância sempre inteira (tabela simétrica), o tempo
  por tabela, os níveis de desvio/frequência, as vidas,
  a cota de 6/10 acertos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm a tabela de valor e frequência e a
  variância como resultado procurado.
- Na SG6 a tela vai em blocos, com tabela, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/variance.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `variance.wav` / `variance.cas` | `variance-basic.wav` / `variance-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `variance-mono.wav` / `variance-mono.cas` | `variance-mono-basic.wav` / `variance-mono-basic.cas` |
| SG6 em blocos | `variance-sg6.wav` / `variance-sg6.cas` | `variance-sg6-basic.wav` / `variance-sg6-basic.cas` |

Na CG6, fundo azul com tabela e cartões amarelos e os
valores em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tabela,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `variance` | `$2D23` |
| `variance-basic` | `$2F01` |
| `variance-mono` | `$2D46` |
| `variance-mono-basic` | `$2F24` |
| `variance-sg6` | `$2E4F` |
| `variance-sg6-basic` | `$302D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê variância, média, valores, frequências, cartões e
  cursor da memória e confere que a soma ponderada é
  média × total e que a variância é exata — movimentos
  do cursor nas quatro direções, Q inerte no teclado,
  cota de 6 acertos pelo teclado com vida extra na
  metade, pausa, cota 10, acerto pelo joystick 1 e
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
