# Multisave — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 544 da frente ZX 81 - MC 1000. A fita vai
gravar várias cópias do mesmo programa: dado o tamanho
do programa e o número de cópias, escolha entre os 4
cartões o tempo total de gravação, em segundos.

## Origem e troca declarada

O cogitado reservado da sequência era **“Oceansidemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ainda não convertido:

- **Multisave**, de **Doug Watson**, type-in **ZX81**
  (8K ROM, 1K RAM) da revista ***SYNC***, vol. 3, nº 1,
  **janeiro/fevereiro de 1983**, **p. 39**;
- o corpo da edição confere a mecânica: para não vigiar
  cada SAVE, tecla-se quantas cópias se quer (1 a 9; a
  tecla 0 dá 256 cópias), o contador guarda N-1 e
  decrementa a cada cópia idêntica até acabar, sem usar
  variáveis; o modo de cópia única continua disponível.

Anti-duplicado: slug `multisave`, título e variantes
(`multi-save`) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/` — livres, assim como a
fonte revista+edição+página. Da mesma edição já foram
convertidos **Calculating the Days**, **A Loan
Amortization Program** e **As Easy as 2+2**, que por isso
foram descartados. A pasta reservada
`cogitado-oceansidemen-apprentice-rat/` foi renomeada para
`multisave/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fitas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra as **COPIAS**, as chances restantes, a
  linha do programa (exemplo: `PROG 4K T45 N3` — programa
  de 4K, 45 segundos por cópia, 3 cópias), o tempo
  restante e os erros (E0/3 a E2/3), com a fita cassete e
  os dois carreteis no centro. Os 4 cartões de tempo
  ficam em grade 2x2, com moldura vermelha no cartão
  escolhido. **O/P** muda a coluna, **A/Z** muda a fileira
  e **M** (ou fogo) confirma o cartão. No joystick 1, as
  direções e o fogo fazem o mesmo.
- A conta da fita: **SEG = T x N**. T vem da tabela por
  tamanho do programa — 1K: 20, 2K: 30, 4K: 45, 8K: 60,
  12K: 80, 16K: 100 segundos por cópia — e N é o número
  de cópias, de 2 a 6. Exemplo da ajuda: programa de 4K,
  T45, 3 cópias → 45x3 = **135 SEG**. Programa maior e
  mais cópias pedem mais tempo de fita.
- Os cartões errados são contas plausíveis: tamanho
  vizinho, número de cópias vizinho, metade do tempo, ou
  dez por cento a mais ou a menos.
- **Níveis:** fácil, só programas de 1K/2K e 2 a 3 cópias,
  com 45 segundos; normal, 1K/2K/8K/12K e 2 a 5 cópias,
  com 60 segundos; difícil, todos os tamanhos e até 6
  cópias, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma fita. Na **terceira errada**, ou
  quando o **tempo esgota**, o total certo é revelado no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 fitas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fitas/cota e vidas.

## Adaptações declaradas

- Do original vêm os dados da conta: o número de cópias
  idênticas gravadas sem vigiar cada SAVE. O tempo por
  cópia tabelado por tamanho do programa (T) e o total
  SEG = T x N são a simplificação da oficina do jogo. A
  tecla 0 = 256 cópias do original é citada no título e
  fica fora das contas, por estourar os cartões.
- A forma de jogo — o computador sorteia tamanho e número
  de cópias em vez de o usuário teclar o número, resposta
  escolhida entre 4 cartões com contas erradas plausíveis,
  cartão errado marcado, tempo por fita, níveis, vidas,
  pontos e bônus — é acréscimo do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/multisave.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `multisave.wav` / `multisave.cas` | `multisave-basic.wav` / `multisave-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `multisave-mono.wav` / `multisave-mono.cas` | `multisave-mono-basic.wav` / `multisave-mono-basic.cas` |
| SG6 em blocos | `multisave-sg6.wav` / `multisave-sg6.cas` | `multisave-sg6-basic.wav` / `multisave-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, fita
vermelha com carreteis amarelos, cartões amarelos de
moldura verde (vermelha no escolhido) e textos vermelhos
e amarelos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `multisave` | `$34C5` |
| `multisave-basic` | `$36A3` |
| `multisave-mono` | `$34DE` |
| `multisave-mono-basic` | `$36BC` |
| `multisave-sg6` | `$35A0` |
| `multisave-sg6-basic` | `$377E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere cópias, combo, tempo T, tamanho e N, recalcula
  o total certo, erra cartões de propósito, acerta pelo
  único cartão do total, fecha a cota de 6 pelo teclado,
  joga uma rodada pelo joystick 1, acerta no difícil e
  perde as vidas errando cartões, além de cartão marcado,
  pausa, cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
