# Frustration — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 358 da frente ZX 81 - MC 1000. O ponto com
inércia precisa pousar exatamente no alvo de um canto —
e o alvo salta de canto em canto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crab and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Frustration**, de **Mike J Whitcombe**, type-in
  para **ZX81 16K** na ***ZX Computing***,
  **outubro/novembro de 1983**, **p. 83** (o índice de
  type-ins da revista registra “Frustration, Mike J
  Whitcombe, Oct/Nov'83 p.083” como jogo ZX81 BASIC; o
  corpo da edição foi conferido: seção ZX81 GAME, jogo
  para o ZX81 16K — não Spectrum nem ZX80 —, descrito
  como pôr o pixel piscante sobre o pixel alvo num
  canto, no menor número de movimentos, em quatro
  jogos de dificuldade crescente, com o alvo saltando
  entre os cantos, fundo meio preto ou todo preto nas
  fases finais e tecla que limpa o rastro).

Anti-duplicado: slug `frustration`, título e fonte
(revista + edição + página) foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. A pasta reservada
`cogitado-crab-dog/` foi renomeada para `frustration/`
só após confirmar que o destino não existia. Nota: um
primeiro substituto cogitado nesta tarefa foi
abandonado por ter sido reivindicado por outro
conversor da sequência, conforme a regra da frente.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (3 ou 5 alvos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- O **ponto** parte do centro do campo 20×10 parado.
  **O/P** e **A/Z** (no joystick 1, as direções) fixam
  a **velocidade do eixo**: o ponto anda sozinho, com
  inércia, deixando um **rastro**, e **rebate** nas
  paredes invertendo o eixo.
- O **alvo** fica num canto: fixo no superior esquerdo
  na 1ª rodada, como no original, e **saltando entre
  os quatro cantos** nas seguintes. Pisar exatamente
  no alvo fecha a rodada e vale **300 + 5 por segundo**
  de tempo restante, menos 1 por movimento (mínimo
  150) — o menor número de movimentos, como pede o
  original.
- **M** (ou fogo) **freia** o ponto e **limpa o
  rastro** — freios limitados por rodada. Na 3ª rodada
  o fundo fica **meio preto** e da 4ª em diante **todo
  preto**, escondendo o rastro, como nas fases finais
  do original.
- O **tempo** drena; se acabar, custa uma vida.
  **Nível fácil:** passo a cada 18 quadros, 90 s,
  salto do alvo a cada 6 s, 4 freios. **Normal:** 14
  quadros, 75 s, 5 s, 3 freios. **Difícil:** 10
  quadros, 60 s, 4 s, 2 freios.
- **Cota:** 3 alvos (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, alvos/cota e vidas, o tempo,
  a distância ao alvo, os movimentos da rodada e os
  freios restantes.

## Adaptações declaradas

- Do original ficaram o ponto piscante com inércia, o
  alvo no canto (fixo na 1ª rodada, saltando entre
  cantos depois), o fundo meio preto/todo preto nas
  rodadas finais, a tecla que limpa o rastro e o
  objetivo de acertar no menor número de movimentos.
  A adaptação de jogo declarada acrescenta campo
  20×10 em células, velocidade por eixo com rebote na
  parede, freio limitado que também limpa o rastro,
  tempo por rodada, pontos, vidas, cota e bônus —
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/frustration.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `frustration.wav` / `frustration.cas` | `frustration-basic.wav` / `frustration-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `frustration-mono.wav` / `frustration-mono.cas` | `frustration-mono-basic.wav` / `frustration-mono-basic.cas` |
| SG6 em blocos | `frustration-sg6.wav` / `frustration-sg6.cas` | `frustration-sg6-basic.wav` / `frustration-sg6-basic.cas` |

Na CG6, campo verde, texto, alvo e rastro amarelos,
ponto vermelho, fundo preto azul. Na RG6, desenho
preto sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do
  campo 20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `frustration` | `$327C` |
| `frustration-basic` | `$345A` |
| `frustration-mono` | `$3214` |
| `frustration-mono-basic` | `$33F2` |
| `frustration-sg6` | `$32B7` |
| `frustration-sg6-basic` | `$3495` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que governa a velocidade do ponto até o canto-alvo,
  usa o freio e limpa o rastro, fecha a cota de 3
  alvos pelo teclado, pausa/recomeça/título, cota 5,
  nível normal e derrota por tempo pelo joystick 1:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre
    branco);
  - SG6: **92/92**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
