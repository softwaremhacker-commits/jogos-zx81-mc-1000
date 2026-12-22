# Cheque Book Balancer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 437 da frente ZX 81 - MC 1000. O carteiro anda
entre o talão e o banco enquanto você concilia o saldo do
extrato com os cheques do talão — e o fiscal cruza o topo
para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Skiers
Apprentice and the Rat”** (sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Cheque Book Balancer**, de **Tim Hartnell**, na seção
  *Keeping tabs on your cheques*;
- type-in doméstico para **ZX81** em ***ZX Computing***,
  **agosto/setembro de 1982**, **p. 109** (índice de type-ins
  da revista: código `[D/1/B]` — doméstico, ZX81, BASIC).

Anti-duplicado: slug `cheque-book-balancer`, título e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e tudo junto — livres. O **VAT** da
*Home Computing Weekly* e o **Checkbook Balance** do livro
*70 Games for the Timex/Sinclair 1000 and 1500*, já
convertidos, são outros títulos, de outras fontes e outra
mecânica (imposto sobre a nota; lançamentos um a um).
Candidato descartado por colisão de fonte: *Calculating VAT*
(*ZX Computing*, outubro/novembro de 1982, p. 113), página que
já tem três programas convertidos (Area Calculator,
Instalment Payments e Metric Conversions). A pasta reservada
`cogitado-skiers-apprentice-rat/` foi renomeada para
`cheque-book-balancer/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 conciliações), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra o saldo do **EXTRATO**, os cheques do
  talão marcados **P** (pendente: ainda não compensou, então
  **subtrai**) ou **C** (compensado: já está no extrato,
  então **ignora**) e, no normal e no difícil, um **+DEP**
  (depósito em trânsito: **soma**). O saldo certo é
  **extrato − P + DEP**. Embaixo, **quatro cartões de saldo**:
  um certo e três erros clássicos de conciliação (esquecer o
  depósito, somar o depósito duas vezes, subtrair também o
  cheque compensado, ou não conciliar nada). **O/P** e **A/Z**
  movem o cursor entre os cartões e **M** (ou fogo) confirma.
  No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** 2 cheques de valores redondos, sem
  depósito, 30 s por rodada. **Normal:** 3 cheques com
  depósito, 25 s. **Difícil:** 4 cheques de valores quebrados
  com depósito, 20 s, e a assinatura do cheque grande
  piscando.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  saldo certo (“ERA …”).
- O **fiscal** cruza o topo de tempos em tempos (aviso
  “FISCAL VEM!”); se chegar ao banco antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 conciliações (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, conciliações/cota e vidas; as
  linhas de dados mostram extrato, cheques e depósito/tempo
  (`+DEP150 T25`).

## Adaptações declaradas

- O original é um utilitário doméstico de conciliação do
  talão de cheques; aqui ele vira jogo de cartões com valores
  gerados a cada rodada, desenhos próprios (talão, cheque
  grande, banco, carteiro) e textos em pt-BR sem acentos.
  Do original vêm o tema e a conta de conciliação
  (extrato − pendentes + depósito em trânsito).
- O fiscal que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cheque-book-balancer.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cheque-book-balancer.wav` / `cheque-book-balancer.cas` | `cheque-book-balancer-basic.wav` / `cheque-book-balancer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cheque-book-balancer-mono.wav` / `cheque-book-balancer-mono.cas` | `cheque-book-balancer-mono-basic.wav` / `cheque-book-balancer-mono-basic.cas` |
| SG6 em blocos | `cheque-book-balancer-sg6.wav` / `cheque-book-balancer-sg6.cas` | `cheque-book-balancer-sg6-basic.wav` / `cheque-book-balancer-sg6-basic.cas` |

Na CG6, fundo azul, talão e chão verdes, cheque e banco
amarelos com estrutura vermelha, cursor e fiscal vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos e os cartões em fonte de blocos 3×5.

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
| `cheque-book-balancer` | `$37C4` |
| `cheque-book-balancer-basic` | `$39A2` |
| `cheque-book-balancer-mono` | `$3753` |
| `cheque-book-balancer-mono-basic` | `$3931` |
| `cheque-book-balancer-sg6` | `$3757` |
| `cheque-book-balancer-sg6-basic` | `$3935` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o fiscal cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 conciliações
  pelo teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil (4 cheques) e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
- Pasta completa com 40 itens.
