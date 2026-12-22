# Quadratic Equations — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 324 da frente ZX 81 - MC 1000. A equação do
segundo grau aparece no quadro, com a parábola desenhada
atrás: ajuste o palpite da **maior raiz** e confirme antes
que as três chances acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Quadratic Equations**, type-in da revista ***Sinclair
  Programs***, edição de **setembro/outubro de 1982**, página
  **24**;
- o corpo da edição foi conferido para não cair em programa
  de Spectrum: os programas Spectrum da edição (Amaze,
  Clearance, Cube Rotate, Earth Defence, Graphic Generator,
  Hurkle, Paintpad, Pattern Maker e Rocket Attack) não
  incluem Quadratic Equations, que fica entre Bomb Run e
  Builder, ambos de ZX81 na mesma edição, sem comandos de
  Spectrum.

Anti-duplicado: slug `quadratic-equations`, título, variantes
`quadratic`/`equations` e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Candidatos descartados da mesma edição: Twos Up e Alphabetical
Sorting, já convertidos, e Generate/Maze, que o corpo da
edição prova serem de Spectrum. A pasta reservada
`cogitado-ass-wolf/` foi renomeada para
`quadratic-equations/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de informação mostra a equação **ax2+bx+c=0** (x2 é
  x vezes x); a outra mostra o **palpite** de x e a tentativa
  (T1/3 a T3/3). **O/P** muda o palpite de 1 em 1, **A/Z** de
  5 em 5 (a bandeira anda pelo eixo da parábola) e **M** (ou
  fogo) confirma: a bola marcadora rola pelo eixo até o
  palpite. No joystick 1, as direções e o fogo fazem o mesmo.
- As duas raízes são sempre inteiras; o alvo é a **maior**
  delas. A ajuda lembra a fórmula: D = b2−4ac e
  x = (−b+raiz de D)/2a (exemplo: x2−5x+6=0 tem raízes 2 e
  3, maior 3). O palpite começa em 0 e vai de −15 a 15.
- **Níveis:** fácil, a=1 e raízes de −6 a 6; normal, a=1 ou
  2 e raízes de −9 a 9; difícil, a=2 ou 3 e raízes de −12 a
  12.
- Errar devolve **SUBA! MAIOR** ou **DESCA! MENOR** e uma
  nova chance na mesma equação. Na **terceira errada**, a raiz
  certa é revelada com um X no eixo e custa uma vida.
- **Pontos:** acerto vale 100 mais 25 por nível acima do
  fácil, menos 25 por tentativa extra.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vem o tema: resolver equações do segundo grau.
  A forma de jogo — equações sorteadas com raízes inteiras,
  palpite ajustável da maior raiz em vez de coeficientes
  digitados, três chances com dica sobe/desce, parábola
  desenhada como ajuda visual, quadro, bandeira, bola
  marcadora, níveis, vidas, pontos e bônus — é acréscimo do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/quadratic-equations.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `quadratic-equations.wav` / `quadratic-equations.cas` | `quadratic-equations-basic.wav` / `quadratic-equations-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `quadratic-equations-mono.wav` / `quadratic-equations-mono.cas` | `quadratic-equations-mono-basic.wav` / `quadratic-equations-mono-basic.cas` |
| SG6 em blocos | `quadratic-equations-sg6.wav` / `quadratic-equations-sg6.cas` | `quadratic-equations-sg6-basic.wav` / `quadratic-equations-sg6-basic.cas` |

Na CG6, céu azul, quadro amarelo de telhado vermelho,
parábola e bandeira vermelhas, eixos e textos amarelos e bola
marcadora amarela. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só bandeira, bola e parábola alteradas
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `quadratic-equations` | `$2FDE` |
| `quadratic-equations-basic` | `$31BC` |
| `quadratic-equations-mono` | `$3005` |
| `quadratic-equations-mono-basic` | `$31E3` |
| `quadratic-equations-sg6` | `$30BA` |
| `quadratic-equations-sg6-basic` | `$3298` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a/b/c, confere delta e a maior raiz pela fórmula, erra para
  baixo e para cima de propósito, acerta na terceira, fecha a
  cota de 6 pelo teclado e uma rodada pelo joystick 1, além
  de limite do palpite, pausa, cota 10, níveis e derrota pela
  raiz revelada:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
