# Car Costs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 348 da frente ZX 81 - MC 1000. O carro roda na
estrada rumo ao posto enquanto você calcula o custo da
viagem — distância, consumo e preço do litro — e um
guincho cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hunter and
the Hare”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Car Costs**, de **Peter Lawrence**, type-in ZX81 na
  ***ZX Computing***, **outubro/novembro de 1984**,
  **p. 73**;
- o sumário da edição confere o programa (“Car Costs …
  73 — Is your car driving you around the Mercedes-Benz?
  This little program could tell you what's wrong”) e o
  índice de type-ins da revista marca o programa para
  ZX81 (e Spectrum), de custos do carro — não é só
  Spectrum nem ZX80.

Anti-duplicado: slug `car-costs`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Chess
Clock**, da mesma revista, é outro título e não foi
usado. A pasta reservada `cogitado-hunter-hare/` foi
renomeada para `car-costs/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra a **distância em km** grande no
  centro, o **consumo em km/l** embaixo e o **preço do
  litro** na linha do tempo, com o carro rodando para o
  posto e **quatro cartões** com o custo: uma certa e
  três de valores vizinhos. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
  A conta: km ÷ consumo = litros; litros × preço = custo.
- **Nível fácil:** só o combustível, 30 s por pergunta.
  **Normal:** alterna combustível e combustível +
  **pedágio**, 25 s. **Difícil:** pedagio, **ida e volta**
  (o km mostrado é só a ida) e **quantos litros** a
  viagem pede, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a resposta certa (“ERA …”).
- O **guincho** cruza o topo de tempos em tempos (aviso
  “GUINCHO VEM!”); se chegar ao posto antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta (“CUSTO DA VIAGEM”, “CUSTO + PED 10”, “IDA E
  VOLTA”, “QUANTOS LITROS?”) e o tempo com o preço do
  litro (`TEMPO 25 LITRO 6`).

## Adaptações declaradas

- Do original vêm o título e o cálculo dos custos do
  carro. O utilitário doméstico virou jogo: o carro na
  estrada rumo ao posto, os quatro cartões (erradas de
  valores vizinhos da resposta), os três níveis (pedágio,
  ida e volta, quantos litros), o guincho que rouba
  tempo, o relógio por pergunta, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente. Os valores
  são inteiros e sem moeda desenhada, para a conta fechar
  de cabeça.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/car-costs.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `car-costs.wav` / `car-costs.cas` | `car-costs-basic.wav` / `car-costs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `car-costs-mono.wav` / `car-costs-mono.cas` | `car-costs-mono-basic.wav` / `car-costs-mono-basic.cas` |
| SG6 em blocos | `car-costs-sg6.wav` / `car-costs-sg6.cas` | `car-costs-sg6-basic.wav` / `car-costs-sg6-basic.cas` |

Na CG6, céu azul, carro e cursor vermelhos, árvores e
estrada verdes, posto e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os cartões em fonte de blocos 3×5; na SG6 a distância, o
consumo e o preço vão nas linhas de informação em blocos.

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
| `car-costs` | `$357C` |
| `car-costs-basic` | `$375A` |
| `car-costs-mono` | `$350E` |
| `car-costs-mono-basic` | `$36EC` |
| `car-costs-sg6` | `$34AE` |
| `car-costs-sg6-basic` | `$368C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o guincho cruzar e roubar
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
