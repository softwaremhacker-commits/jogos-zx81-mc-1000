# Tycoon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 544 da frente ZX 81 - MC 1000. A manchete sai no
painel e você, magnata, investe no ativo que vai subir —
antes que o urso cruze a rua e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Netartsmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Tycoon**, da **Microgame Simulations**, cassete para
  **ZX81**;
- anunciado na ***Sinclair User*** nº **1**, **abril de
  1982**, p. **39** (e de novo na nº 3, junho de 1982,
  p. 45), ao lado de Soccer Supremo, Balance of Power,
  Battle of Britain, Asset Stripper e Kingdom of Nam;
- consta do índice de fitas ZX81 “missing in action” do
  zx81stuff, ou seja, a fita não foi recuperada e não há
  descrição pública da mecânica original.

Anti-duplicado: slug `tycoon`, título e fonte+edição+página
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia — livres.
Battle of Britain e Kingdom of Nam, da mesma editora, já
convertidos, são outros jogos. A pasta reservada
`cogitado-netartsmen-apprentice-rat/` foi renomeada para
`tycoon/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: como a
fita é MIA, a mecânica foi recriada a partir do título
(simulação de negócios), com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 investimentos certos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra uma **manchete** de mercado no painel,
  o gráfico no centro entre os prédios e o banco, o
  **corretor** andando entre os dois e **quatro cartões de
  investimento** embaixo (OURO, ACOES, IMOVEL, MOEDA, CAFE,
  TRIGO, NAVIO, BANCO): um certo e três errados. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** manchete direta (“TRIGO ESCASSO” →
  TRIGO), 30 s por rodada. **Normal:** indireta (“GEADA NA
  LAVOURA” → CAFE; “GUERRA E MEDO” → OURO), 25 s.
  **Difícil:** sutil (“JUROS EM ALTA” → BANCO; “INFLACAO
  SOBE” → OURO), 20 s. São 6 manchetes por nível, 18 no
  total.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  ativo certo (“ERA …”).
- O **urso** cruza o topo de tempos em tempos (aviso “URSO
  VEM!”); se chegar ao banco antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 investimentos certos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a manchete
  e o tempo com o lucro (`TEMPO 25 LUCRO 2`).

## Adaptações declaradas

- Manchetes, ativos, gráficos, prédios, banco, corretor e
  urso são próprios, em pt-BR sem acentos. Do original vêm
  só o título, a editora e o tema de negócios — a fita é MIA
  e a mecânica original não é conhecida.
- O urso que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/tycoon.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tycoon.wav` / `tycoon.cas` | `tycoon-basic.wav` / `tycoon-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tycoon-mono.wav` / `tycoon-mono.cas` | `tycoon-mono-basic.wav` / `tycoon-mono-basic.cas` |
| SG6 em blocos | `tycoon-sg6.wav` / `tycoon-sg6.cas` | `tycoon-sg6-basic.wav` / `tycoon-sg6-basic.cas` |

Na CG6, céu azul, gráfico e banco amarelos, prédios e rua
verdes, manchete, urso e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `tycoon` | `$3663` |
| `tycoon-basic` | `$3841` |
| `tycoon-mono` | `$35F2` |
| `tycoon-mono-basic` | `$37D0` |
| `tycoon-sg6` | `$35F6` |
| `tycoon-sg6-basic` | `$37D4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o urso cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
