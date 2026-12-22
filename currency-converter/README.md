# Currency Converter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 338 da frente ZX 81 - MC 1000. No bureau de
câmbio, o cliente entrega um valor numa moeda e quer
receber em outra: escolha entre os 4 cartões quanto ele
recebe, fazendo a conta pelas taxas da placa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Currency Converter**, de **Bob Perrigo e Tim Hartnell**,
  type-in ZX81 da revista ***ZX Computing***, edição do
  **verão de 1982** (número 1), página **23**;
- o corpo da edição confere a mecânica: é um bureau de
  change — entra a moeda e o valor e sai o valor convertido
  na outra moeda, com marco alemão, franco, iene e franco
  suíço entre as moedas da listagem.

Anti-duplicado: slug `currency-converter`, título e variantes
com e sem hífen, `bureau de change` e a fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados nas buscas: Orbit (já convertido,
edição Sinclair), Shootout da Usborne (já convertido),
Mousetrap da SYNC (é o Mouse Trap já convertido) e os
demais type-ins das edições consultadas da Sinclair
Programs de 1982–1983, já convertidos. A pasta reservada
`cogitado-horse-dog/` foi renomeada para
`currency-converter/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 trocas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra a **moeda entregue e o valor**, as chances
  restantes, a linha da troca (exemplo: `SUI>LIB 3>1` —
  franco suíço para libra, taxas 3 e 1), o tempo restante e
  os erros (E0/3 a E2/3). Os 4 cartões de valor ficam em
  grade 2x2, com moldura vermelha no cartão escolhido.
  **O/P** muda a coluna, **A/Z** muda a fileira e **M** (ou
  fogo) confirma o cartão. No joystick 1, as direções e o
  fogo fazem o mesmo.
- **Taxas por libra, redondas para conta de cabeça:** libra
  1, dólar 2, marco 4, franco 10, franco suíço 3 e iene 400.
  A conta: valor entregue dividido pela taxa de origem dá as
  libras; vezes a taxa de destino dá o valor a receber.
  Exemplo da ajuda: 40 marcos, taxa do marco 4 e do franco
  10 → 10 libras → recebe 100 francos. Os valores sorteados
  são sempre divisíveis, sem centavos.
- Os cartões errados são contas plausíveis: sem converter,
  dividir em vez de multiplicar, taxa da moeda vizinha, dez
  por cento a mais ou a menos, o valor em libras ou a metade
  do certo.
- **Níveis:** fácil, da libra para outra moeda (sem iene),
  5 a 30 libras, com 45 segundos; normal, entre moedas sem
  iene (a libra pode ser o destino), base de 10 a 60 libras,
  com 60 segundos; difícil, qualquer par com iene incluído e
  valores maiores, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma troca. Na **terceira errada**, ou
  quando o **tempo esgota**, o valor certo é revelado no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 trocas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, trocas/cota e vidas.

## Adaptações declaradas

- Do original vêm o bureau de câmbio e a conversão entre
  moedas (marco, franco, iene e franco suíço estão no corpo
  da edição; libra e dólar completam a placa). As taxas são
  valores redondos de época para conta de cabeça, não cotações
  exatas de 1982.
- A forma de jogo — o computador sorteia moeda de origem,
  destino e valor em vez de o cliente digitá-los, resposta
  escolhida entre 4 cartões com contas erradas plausíveis,
  cartão errado marcado, tempo por troca, níveis, vidas,
  pontos e bônus — é acréscimo do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/currency-converter.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `currency-converter.wav` / `currency-converter.cas` | `currency-converter-basic.wav` / `currency-converter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `currency-converter-mono.wav` / `currency-converter-mono.cas` | `currency-converter-mono-basic.wav` / `currency-converter-mono-basic.cas` |
| SG6 em blocos | `currency-converter-sg6.wav` / `currency-converter-sg6.cas` | `currency-converter-sg6-basic.wav` / `currency-converter-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, cartões
amarelos de moldura verde (vermelha no escolhido) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `currency-converter` | `$3509` |
| `currency-converter-basic` | `$36E7` |
| `currency-converter-mono` | `$3522` |
| `currency-converter-mono-basic` | `$3700` |
| `currency-converter-sg6` | `$35E4` |
| `currency-converter-sg6-basic` | `$37C2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  valor, moedas, taxas e libras, recalcula a conversão,
  erra dois cartões marcados e acerta na terceira, fecha a
  cota de 6 trocas pelo teclado e uma troca pelo joystick 1,
  além de pausa, cota 10, nível difícil com iene e derrota
  por três erros em três vidas:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
