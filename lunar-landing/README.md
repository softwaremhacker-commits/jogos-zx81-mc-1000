# Lunar Landing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 410 da frente ZX 81 - MC 1000. Leia a velocidade
de descida e a gravidade e escolha, entre quatro cartões,
a queima certa para tocar na Lua a velocidade 2.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cordwainers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
um programa ZX81 confirmado ainda não convertido:

- **Lunar Landing**, de **Tim Hartnell**, em **Making
  the Most of Your ZX81** (Reston, **1981**), página **81**;
- o sumário da edição confere título e página, num livro de
  programas type-in para o ZX81.

Anti-duplicado: slug `lunar-landing`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres, e
distinto de **Lunar Lander**, **Lunar Rescue**,
**Moonlander** e **Touchdown**, já
convertidos de outras fontes. Candidatos descartados:
**Touchdown: ZX81 version** (Computer Spacegames, Usborne,
1982, p. 32) já foi convertido como **Touchdown** da mesma
fonte; **Writing a Program — Some General Thoughts**
(Making the Most of Your ZX81, p. 26) já foi convertido como
**Writing a Program** da mesma fonte. As irmãs da sequência
410 reivindicaram `arrows-game`, `character-set` e
`missile-launcher` em paralelo, sem colisão com este. A pasta reservada
`cogitado-cordwainers-apprentice-rat/` foi renomeada para
`lunar-landing/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pousos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada descida mostra a listagem numerada (10, 20, 30, 40)
  com velocidade e gravidade e **quatro cartões** com
  números: um é a queima certa (velocidade + gravidade − 2,
  para tocar a 2) e três são distratores. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- São **7 descidas** em ciclo: vel 18/grav 4 (queima 20),
  12/3 (13), 25/5 (28), 9/2 (9), 30/6 (34), 15/4 (17) e
  22/3 (23). A ajuda resume a regra.
- **Nível fácil:** 20 s por descida e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (as descidas 5 e 7 dão 50 a mais); errar ou
  deixar o tempo acabar custa uma vida e mostra a queima
  certa (“ERA …”).
- **Cota:** 6 pousos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, pousos/cota e vidas, o número do
  pouso, o tempo e a sequência (`POUSO2 T19 SER1`).

## Adaptações declaradas

- A regra queima = velocidade + gravidade − 2 e as sete
  descidas são próprias, em pt-BR sem acentos; do programa
  original vêm o tema do pouso lunar no ZX81 e o espírito de
  regular a queima contra a descida.
- Cartões de queima, relógio por descida, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/lunar-landing.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lunar-landing.wav` / `.cas` | `lunar-landing-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lunar-landing-mono.wav` / `.cas` | `lunar-landing-mono-basic.wav` / `.cas` |
| SG6 em blocos | `lunar-landing-sg6.wav` / `.cas` | `lunar-landing-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, descida e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `lunar-landing` | `$320C` |
| `lunar-landing-basic` | `$33EA` |
| `lunar-landing-mono` | `$322F` |
| `lunar-landing-mono-basic` | `$340D` |
| `lunar-landing-sg6` | `$33B0` |
| `lunar-landing-sg6-basic` | `$358E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência velocidade +
  gravidade − 2 = queima de cada descida,
  acerta até a cota de 6 pelo teclado, pausa/recomeça/título,
  cota 10, nível normal e derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
