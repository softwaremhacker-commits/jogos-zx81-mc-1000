# Instalment Payments — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 373 da frente ZX 81 - MC 1000. A loja à esquerda,
o cofre à direita e o cliente levando o envelope entre os
dois enquanto você fecha o carnê: dado o cliente, o preço e
o número de parcelas, escolha a parcela certa — e o cobrador
cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farmer and the
Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Instalment Payments**, type-in ZX81 na
  ***ZX Computing***, **outubro/novembro de 1982**, **p. 113**
  (utilitário de prestações; o autor não consta no índice);
- o corpo da edição confere: o índice de type-ins ZX80/81 da
  revista registra a entrada como programa ZX81 (não é coluna
  Spectrum/ZX80).

Anti-duplicado: slug `instalment-payments`, título e variantes
(`instalment`, `installment`, `payments`, `prestacoes`) e a
fonte revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados por colisão: Calculating VAT (colide
com o VAT já convertido), Four in a Row (é o Connect Four já
convertido), Currency Conversion (colide com o Currency
Converter) e House Name File (é o House Names já convertido).
A pasta reservada `cogitado-farmer-rat/` foi renomeada para
`instalment-payments/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 carnês), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada carnê mostra o cliente e os dados no topo (ex.:
  `RUI 500/10`, `ANA 360-60/6`, `LEO 720-90+30/12`), o carnê
  no centro entre a loja e o cofre, com o cliente indo e
  voltando, e **quatro cartões de valor** embaixo: um certo e
  três vizinhos (±5 e +10). **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** parcela = preço ÷ parcelas (4–6 ou 10
  parcelas, parcela de 20–60), 30 s por carnê. **Normal:**
  desconta a entrada antes de dividir — (preço − entrada) ÷
  parcelas (5–6 ou 10) —, 25 s. **Difícil:** além da entrada,
  soma a taxa de financiamento mostrada antes de dividir
  (6–8 ou 12 parcelas), 20 s. Os valores nascem divisíveis:
  a parcela é sempre um número redondo.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  parcela certa (“ERA …”).
- O **cobrador** cruza o topo de tempos em tempos (aviso
  “COBRADOR VEM!”); se chegar ao cofre antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 carnês quitados (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, carnês/cota e vidas, os dados do
  carnê e o tempo (`TEMPO 25 OK 2`).

## Adaptações declaradas

- O utilitário original de prestações vira jogo de carnê da
  loja: clientes, valores, desenhos (carnê, moeda, calendário,
  calculadora, cofre e nota) são próprios, em pt-BR sem
  acentos; os valores errados dos cartões são gerados como
  vizinhos do certo. Do original vêm o tema — calcular
  prestações — e a divisão do saldo pelo número de parcelas.
- Entrada, taxa de financiamento, o cobrador que rouba tempo,
  o relógio por carnê, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/instalment-payments.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `instalment-payments.wav` / `instalment-payments.cas` | `instalment-payments-basic.wav` / `instalment-payments-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `instalment-payments-mono.wav` / `instalment-payments-mono.cas` | `instalment-payments-mono-basic.wav` / `instalment-payments-mono-basic.cas` |
| SG6 em blocos | `instalment-payments-sg6.wav` / `instalment-payments-sg6.cas` | `instalment-payments-sg6-basic.wav` / `instalment-payments-sg6-basic.cas` |

Na CG6, céu azul, loja e chão verdes, carnê e cofre amarelos
com detalhes vermelhos, cobrador e cursor vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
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
| `instalment-payments` | `$3533` |
| `instalment-payments-basic` | `$3711` |
| `instalment-payments-mono` | `$34C2` |
| `instalment-payments-mono-basic` | `$36A0` |
| `instalment-payments-sg6` | `$34C6` |
| `instalment-payments-sg6-basic` | `$36A4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o cobrador cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6 carnês
  pelo teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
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
