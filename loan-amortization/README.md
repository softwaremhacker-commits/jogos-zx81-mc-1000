# A Loan Amortization Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 349 da frente ZX 81 - MC 1000. O saco de
moedas roda na rua rumo ao banco enquanto você calcula a
amortização do empréstimo — principal, taxa anual e
meses — e um cobrador cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sheep and
the Pig”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (e o
“The Pig and the Sheep” de sequência anterior também era
troca declarada). Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **A Loan Amortization Program**, de **Gerald Hoag**,
  type-in **ZX81/TS1000** (1K) na ***SYNC***, **vol. 3,
  nº 1, janeiro/fevereiro de 1983**, **p. 30** (página
  confirmada pela carta de correção publicada na SYNC
  vol. 3, nº 4, que cita “SYNC 3:1, p. 30”);
- a descrição pública do programa confere a mecânica:
  dados o valor do empréstimo (principal), a taxa de
  juros anual e o número de prestações mensais, o
  programa calcula a prestação mensal necessária para
  amortizar o empréstimo e a tabela de amortização —
  quanto de cada prestação é juros, quanto reduz o
  principal e o saldo restante.

Anti-duplicado: slug `loan-amortization`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-sheep-pig/` foi renomeada para
`loan-amortization/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra o **principal** grande no centro,
  a **taxa anual** embaixo e os **meses** na linha do
  tempo, com o saco de moedas rodando para o banco e
  **quatro cartões** com a resposta: uma certa e três de
  valores vizinhos. **O/P** e **A/Z** movem o cursor entre
  os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo. A conta é a do
  original: a prestação mensal que amortiza o principal
  à taxa dada no prazo dado (fórmula de anuidade,
  arredondada ao inteiro).
- **Nível fácil:** só a **prestação mensal**, 30 s por
  pergunta. **Normal:** alterna prestação mensal e
  **total pago** (prestação × meses), 25 s. **Difícil:**
  total pago, **juros totais** (total pago − principal)
  e **juros do primeiro mês** (principal × taxa anual ÷
  1200), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a resposta certa (“ERA …”).
- O **cobrador** cruza o topo de tempos em tempos (aviso
  “COBRADOR VEM!”); se chegar ao banco antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta (“PRESTACAO MENSAL”, “TOTAL PAGO?”, “JUROS
  TOTAIS?”, “JUROS DO 1 MES?”) e o tempo com os meses
  (`TEMPO 25 MESES 24`).

## Adaptações declaradas

- Do original vêm o título e o cálculo da amortização:
  principal, taxa anual e número de prestações mensais
  gerando a prestação pela fórmula de anuidade. O
  utilitário financeiro virou jogo: o saco de moedas na
  rua rumo ao banco, os quatro cartões (erradas de
  valores vizinhos da resposta), os três níveis
  (prestação, total pago, juros totais e juros do
  primeiro mês), o cobrador que rouba tempo, o relógio
  por pergunta, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente. Os valores são
  inteiros e sem moeda desenhada; a prestação é
  arredondada ao inteiro mais próximo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/loan-amortization.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `loan-amortization.wav` / `loan-amortization.cas` | `loan-amortization-basic.wav` / `loan-amortization-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `loan-amortization-mono.wav` / `loan-amortization-mono.cas` | `loan-amortization-mono-basic.wav` / `loan-amortization-mono-basic.cas` |
| SG6 em blocos | `loan-amortization-sg6.wav` / `loan-amortization-sg6.cas` | `loan-amortization-sg6-basic.wav` / `loan-amortization-sg6-basic.cas` |

Na CG6, céu azul, saco de moedas e cursor vermelhos,
casa e rua verdes, banco e textos amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos e os cartões em fonte de blocos 3×5; na
SG6 o principal, a taxa, os meses e o tipo da pergunta
(`PREST`/`TOTAL`/`JUROS`/`JURO1`) vão nas linhas de
informação em blocos.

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
| `loan-amortization` | `$38BC` |
| `loan-amortization-basic` | `$3A9A` |
| `loan-amortization-mono` | `$384E` |
| `loan-amortization-mono-basic` | `$3A2C` |
| `loan-amortization-sg6` | `$37BB` |
| `loan-amortization-sg6-basic` | `$3999` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`. Na CG6, principal 3000, taxa
  12 e 12 meses dão a prestação 267 no cartão certo; na
  SG6, 5000, taxa 6 e 12 meses dão 431.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o cobrador cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick
  1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
