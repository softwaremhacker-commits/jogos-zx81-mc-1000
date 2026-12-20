# Fair Shares — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 303 da frente ZX 81 - MC 1000. Divida o vinho em
duas porções exatamente iguais virando de copo em copo, sem
derramar: cada virada só para quando um copo enche ou o
outro esvazia.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fawn and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Fair Shares**, type-in **ZX81** (pelo menos 4K de RAM),
  capítulo 5 do livro ***Computer Puzzles for Spectrum &
  ZX81***, de **Ian Stewart e Robin Jones**, Shiva
  Publishing, **1982**, página **18**;
- o corpo da edição confere a mecânica: três copos de 8, 5 e
  3 medidas, o de 8 cheio de vinho e os outros vazios;
  dividir o vinho em duas porções exatamente iguais virando
  de um copo para outro, parando só quando um copo fica
  cheio ou o outro fica vazio — ou seja, terminar com 4
  medidas no copo de 8 e 4 no copo de 5. O livro traz a
  versão ZX81 primeiro e a de Spectrum como modificação
  dela.

Anti-duplicado: slug `fair-shares`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (o único
“fair” próximo é Fun Fair Adventure, outro jogo). A pasta
reservada `the-fawn-and-the-wolf/` foi renomeada para
`fair-shares/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 divisões), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** (ou **A/Z**) escolhe o copo, **M** (ou fogo) marca
  o copo de origem e, depois de escolher o destino, **M**
  vira o vinho. Marcar a própria origem de novo cancela.
  Copo vazio não vira origem e copo cheio não recebe —
  tentativa inválida não conta como virada. A linha de
  mensagem mostra a escolha (ex.: `DE 8 PARA 5`).
- Cada virada transfere o máximo possível: para só quando o
  destino enche ou a origem esvazia, como no original.
- **Conjuntos crescentes** a cada divisão, sempre com o copo
  maior cheio no início e meta de metade dele no copo maior
  e no do meio: **3/5/8** (meta 4, par 7 viradas),
  **3/7/10** (meta 5, par 9), **5/7/12** (meta 6, par 11),
  **5/9/14** (meta 7, par 13) e **7/9/16** (meta 8, par 15).
- **Nível** muda o limite de viradas por divisão: par+10 no
  fácil, par+6 no normal e par+3 no difícil. Estourar o
  limite custa uma vida e a divisão recomeça no mesmo
  conjunto. Acertar a meta na última virada vale.
- **Pontos:** 5 por virada e 200 mais 20 por virada que
  sobrar do limite a cada divisão.
- **Cota:** 3 divisões (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, divisões/cota e vidas; as linhas
  de informação mostram capacidades e meta (`COPOS 3 5 8
  M4`) e quantidades e viradas (`TEM 3 2 3 2/17`).

## Adaptações declaradas

- O conjunto único 3/5/8 do original virou a escada de cinco
  conjuntos acima (o primeiro é o do livro, com o mesmo par
  de 7 viradas), para a cota de 3/5 divisões do padrão da
  frente; os pares foram conferidos por busca em largura.
- Limite de viradas por nível, marcar origem/destino com
  cancelamento, pontos, vidas, vida extra na metade e bônus
  são acréscimos do padrão da frente para partida solo
  curta. Do original vêm os três copos, o maior cheio, a
  regra de virar até encher/esvaziar e a meta de duas
  porções iguais.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/fair-shares.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fair-shares.wav` / `fair-shares.cas` | `fair-shares-basic.wav` / `fair-shares-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fair-shares-mono.wav` / `fair-shares-mono.cas` | `fair-shares-mono-basic.wav` / `fair-shares-mono-basic.cas` |
| SG6 em blocos | `fair-shares-sg6.wav` / `fair-shares-sg6.cas` | `fair-shares-sg6-basic.wav` / `fair-shares-sg6-basic.cas` |

Na CG6, fundo azul, vinho vermelho com superfície amarela,
paredes dos copos e textos amarelos, mesa verde e marcador
de origem verde. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `fair-shares` | `$3497` |
| `fair-shares-basic` | `$3675` |
| `fair-shares-mono` | `$3448` |
| `fair-shares-mono-basic` | `$3626` |
| `fair-shares-sg6` | `$3570` |
| `fair-shares-sg6-basic` | `$374E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  resolve cada divisão por busca em largura a partir das
  quantidades e capacidades lidas da memória — fecha a cota
  de 3 divisões pelo teclado (conjuntos 3/5/8, 3/7/10 e
  5/7/12), uma divisão pelo joystick 1 e a derrota por
  limite de viradas, além de copo vazio/cheio inválidos,
  cancelamento de origem, pausa, cota 5 e Q inerte:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
