# Wages — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 372 da frente ZX 81 - MC 1000. A firma à esquerda,
o cofre à direita e o mensageiro levando o envelope entre os
dois enquanto você fecha a folha: dado o funcionário, as
horas e o valor da hora, escolha o salário certo — e o fiscal
cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Calf and the
Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Wages**, de **Alan Beadle**, type-in ZX81 na
  ***ZX Computing***, **dezembro de 1982/janeiro de 1983**,
  **p. 46**, seção *Wage control for a small firm*;
- o corpo da edição confere: o sumário apresenta a seção como
  um programa comercial completo de controle de salários de
  uma pequena firma para o ZX81 (não é coluna Spectrum/ZX80).

Anti-duplicado: slug `wages`, título e variantes (`wage`,
`salary`, `payroll`) e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados por colisão:
Currency Conversion (colide com o Currency Converter já
convertido), Maths Maze (colide com Math Maze), String Sort
(próximo demais de Alphabetical Sorting) e Power Boat
(colide com Powerboat). A pasta reservada
`cogitado-calf-rat/` foi renomeada para `wages/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 folhas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada folha mostra o funcionário e os dados no topo (ex.:
  `LEO 20X5`, `ANA 40X5 +4EX`, `RUI 36X6 +2EX -30`), o
  holerite no centro entre a firma e o cofre, com o
  mensageiro indo e voltando, e **quatro cartões de valor**
  embaixo: um certo e três vizinhos (±10 e +20). **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** salário = horas × valor da hora (20–40 h,
  valor 3–8), 30 s por folha. **Normal:** soma as horas
  extras **pagas em dobro** (`+4EX` = 4 extras × 2 × valor),
  25 s. **Difícil:** além das extras, desconta o imposto fixo
  mostrado (`-30`), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  salário certo (“ERA …”).
- O **fiscal** cruza o topo de tempos em tempos (aviso
  “FISCAL VEM!”); se chegar ao cofre antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 folhas certas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, folhas/cota e vidas, os dados da
  folha e o tempo (`TEMPO 25 FOL 2`).

## Adaptações declaradas

- O utilitário original de controle de salários vira jogo de
  folha de pagamento: funcionários, valores, desenhos
  (holerite, moeda, relógio, calculadora, cofre e nota) são
  próprios, em pt-BR sem acentos; os valores errados dos
  cartões são gerados como vizinhos do certo. Do original vêm
  o tema — controlar os salários de uma pequena firma — e o
  cálculo por horas e valor da hora.
- Horas extras em dobro, imposto fixo, o fiscal que rouba
  tempo, o relógio por folha, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/wages.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wages.wav` / `wages.cas` | `wages-basic.wav` / `wages-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wages-mono.wav` / `wages-mono.cas` | `wages-mono-basic.wav` / `wages-mono-basic.cas` |
| SG6 em blocos | `wages-sg6.wav` / `wages-sg6.cas` | `wages-sg6-basic.wav` / `wages-sg6-basic.cas` |

Na CG6, céu azul, firma e chão verdes, holerite e cofre
amarelos com detalhes vermelhos, fiscal e cursor vermelhos.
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
| `wages` | `$34DC` |
| `wages-basic` | `$36BA` |
| `wages-mono` | `$346B` |
| `wages-mono-basic` | `$3649` |
| `wages-sg6` | `$346F` |
| `wages-sg6-basic` | `$364D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o fiscal cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 folhas pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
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
