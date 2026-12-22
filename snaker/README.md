# Snaker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 427 da frente ZX 81 - MC 1000.

## Origem e troca declarada

O cogitado desta sequência era **"The Earls Apprentice and
the Rat"**. Nas buscas feitas, não apareceu edição ZX81/TS1000
confirmada desse título — é conto/fábula clássica, sem jogo
ZX81 localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Snaker**, de **Andrew Ford**, type-in ZX81 de 1K na seção
  **The 1K Corral** da revista **ZX Computing**, edição de
  **dezembro de 1983/janeiro de 1984, p. 50** (índice de
  type-ins da ZX Computing: código [G/1/B] — jogo, ZX81,
  BASIC).

Título e slug `snaker` foram conferidos livres no catálogo
da frente, no `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, espaço e tudo junto.
Snake, Snakebite, Snake Bytes, Snake Trap e Grass Snake já
convertidos são outros títulos, de outras fontes. A pasta
reservada `cogitado-earls-apprentice-rat/` foi renomeada para
`snaker/` só depois de confirmar o destino livre.

Sem ROM, código, arte ou listagem copiados: a mecânica foi
recriada a partir do título e do gênero, com as adaptações
declaradas abaixo.

## Como jogar

A cobra anda sozinha pela horta murada, sem parar. Você só
vira: **O/P** esquerda/direita, **A/Z** cima/baixo (ou
joystick 1, se começar por ele). Não há meia-volta: apertar
para trás não faz nada. Coma as maçãs para crescer e somar
pontos; a cada 5 maçãs aparece um ovo dourado por tempo
limitado, que vale bônus. Bater na parede, numa pedra ou no
próprio corpo custa uma vida, e o relógio de cada vida também
corre. **M** (ou fogo) liga e desliga o turbo, que dobra o
passo da cobra.

- No título: **A** muda o nível (fácil/normal/difícil —
  passo, número de pedras e tempo por vida mudam), **B**
  muda a cota (**12 ou 20 maçãs**), **H** mostra a ajuda.
- Quem começa escolhe o controle, sem misturar: **ENTER**
  (ou M) começa no teclado; direção/fogo do joystick 1
  começa no joystick. **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **ESPAÇO** pausa: ENTER volta, R recomeça, T volta ao
  título.
- Maçã vale 50 pontos, ovo dourado 100. Na metade da cota,
  vida extra. Cota cumprida: bônus de 300 pontos mais 100
  por vida restante. São 3 vidas; perder uma vida reinicia
  só a cobra, mantendo as maçãs já comidas.

## Adaptações declaradas

- Do type-in de 1K vêm o título e o tema da cobra. A horta
  murada 20×10, as pedras fixas por nível, o ovo dourado
  temporário, o turbo, o relógio por vida, os níveis, a cota
  de 12/20 maçãs, as vidas, os pontos e os bônus são a
  recriação no padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/snaker.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `snaker.wav` / `snaker.cas` | `snaker-basic.wav` / `snaker-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `snaker-mono.wav` / `snaker-mono.cas` | `snaker-mono-basic.wav` / `snaker-mono-basic.cas` |
| SG6 em blocos | `snaker-sg6.wav` / `snaker-sg6.cas` | `snaker-sg6-basic.wav` / `snaker-sg6-basic.cas` |

Na CG6, horta azul, muro, pedras e corpo da cobra verdes,
cabeça e placar amarelos, maçã vermelha. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `snaker` | `$3878` |
| `snaker-basic` | `$3A56` |
| `snaker-mono` | `$3815` |
| `snaker-mono-basic` | `$39F3` |
| `snaker-sg6` | `$37AF` |
| `snaker-sg6-basic` | `$398D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade, traça caminho até a maçã desviando de pedras e do
  corpo (com flood-fill para não se encurralar), fecha a cota
  de 12 maçãs pelo teclado — metade com vida extra, bônus da
  cota — e come 2 maçãs pelo joystick 1, além de andar
  sozinha, virar, turbo liga/desliga, Q inerte, pausa
  (ENTER/R/T), cota 20 e derrota batendo na parede:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível. No MAME4droid, carregue a fita
  gaming/TLOAD e use o joystick A para o joystick 1.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
