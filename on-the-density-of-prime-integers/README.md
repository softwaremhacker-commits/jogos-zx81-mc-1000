# On the Density of Prime Integers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 359 da frente ZX 81 - MC 1000. O crivo e o gráfico
de barras mostram como os primos vão rareando: você escolhe o
valor certo entre quatro cartões — e o borrão cruza o topo
para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shepherd and the
Dog”** (fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula, um jogo de tabuleiro e
jogos modernos. Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **On the Density of Prime Integers**, de **Edgar Pulsford**,
  type-in ZX81 de educação em ***ZX Computing*** nº **5**,
  **fevereiro/março de 1983**, pp. **85–89**;
- o corpo da edição confere a seção **ZX81 Education** (não é
  Spectrum nem ZX80).

Anti-duplicado: slug `on-the-density-of-prime-integers`, título
e fonte (revista+edição+página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia/slug com e sem hífen — livres. Distinto de
**Prime Numbers** já convertido (Sinclair Programs, jul/ago
1982, p. 37: achar o primo entre cartas). Candidatos
descartados por colisão no corpo da edição: Cover the Box
(Sinclair Programs, jul/ago 1982, pp. 42–43) é o Shut the Box
já convertido; Fire Brigade do sumário é Fire Escape no corpo,
já convertido; Skittles, Climber e Alphabetical Sorting também
já convertidos. A pasta reservada `cogitado-shepherd-dog/` foi
renomeada para `on-the-density-of-prime-integers/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra o **gráfico de barras** da densidade no
  centro, entre o crivo e o quadro, com um **marcador** voando
  entre os dois, e **quatro cartões numéricos** embaixo: um
  certo e três vizinhos. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** pi(x), quantos primos há até x (10→4,
  20→8, 30→10, 50→15, 100→25, 200→46), 30 s por pergunta.
  **Normal:** a densidade pi(x)/x em % (até 30→33%, 50→30%,
  100→25%, 200→23%, 1000→17%, 10000→12%), 25 s.
  **Difícil:** primos no intervalo (100–200→21, 200–300→16,
  300–400→16, 400–500→17, 500–1000→73, 1000–2000→135),
  20 s. Valores conferidos pela contagem pi(x).
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  valor certo (“ERA …”).
- O **borrão** cruza o topo de tempos em tempos (aviso “BORRAO
  VEM!”); se chegar ao quadro antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pergunta e
  o tempo (`TEMPO 25 P 2`).

## Adaptações declaradas

- O programa educacional original vira jogo de cartões: crivo,
  gráfico de barras e valores são próprios; os cartões errados
  são vizinhos gerados por passo conforme a grandeza. Do
  original vêm o tema — a densidade dos primos rareando com x —
  e a contagem pi(x).
- O borrão que rouba tempo, o relógio por pergunta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/on-the-density-of-prime-integers.c`)
gera três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `on-the-density-of-prime-integers.wav` / `.cas` | `on-the-density-of-prime-integers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `on-the-density-of-prime-integers-mono.wav` / `.cas` | `on-the-density-of-prime-integers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `on-the-density-of-prime-integers-sg6.wav` / `.cas` | `on-the-density-of-prime-integers-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, barras/quadro/cartões amarelos, crivo e
chão verdes, borrão e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `on-the-density-of-prime-integers` | `$3791` |
| `on-the-density-of-prime-integers-basic` | `$396F` |
| `on-the-density-of-prime-integers-mono` | `$3720` |
| `on-the-density-of-prime-integers-mono-basic` | `$38FE` |
| `on-the-density-of-prime-integers-sg6` | `$3724` |
| `on-the-density-of-prime-integers-sg6-basic` | `$3902` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o borrão cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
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
