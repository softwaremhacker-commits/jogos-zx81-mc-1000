# Isosceles Triangle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 381 da frente ZX 81 - MC 1000. O triângulo
isósceles vira partida: o **contorno** de um triângulo —
ápice no topo, dois **lados iguais** em escada simétrica
e a **base** embaixo — aparece em pontinhos e a sua pena
precisa **traçar o contorno inteiro**, deixando rastro no
modo desenha e apagando no modo apaga. Pintura fora do
contorno é **mancha** vermelha: o triângulo só fecha sem
nenhuma mancha, e 6 manchas — ou o tempo esgotado —
custam uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mechanic and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Isosceles Triangle**, de **Michael W. Schultz**,
  type-in da coluna *Just for Fun* da revista **SYNC**,
  vol. 3, nº 4, **julho/agosto de 1983**, página **117**;
- o corpo da edição confere a mecânica: o programa
  desenha um triângulo isósceles, primeiro a base e
  depois duas linhas serrilhadas (“ragged lines”) de um
  ponto fixo até cada extremidade da base, resultando em
  lados iguais e ângulos iguais na base.

Anti-duplicado: slug `isosceles-triangle`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `isoscelestriangle` e `isosceles triangle` —
livres. *Triangles* e *Mandala Checkers* são outros
programas. A pasta reservada `cogitado-mechanic-rat/` foi
renomeada para `isosceles-triangle/` só após confirmar
que o destino não existia e que as pastas irmãs da
sequência 381 não reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 triângulos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **tela de desenho 14×9** mostra o contorno do
  triângulo sorteado em pontinhos: ápice centrado, lados
  iguais em escada e base embaixo. A pena começa no
  **ápice**, **apagando**. **O/P/A/Z** (ou o joystick 1)
  move a pena; **D** põe no modo **desenha**, **R** volta
  ao modo **apaga** e **M** (ou fogo) **alterna** o modo
  — trocar de modo não pinta a célula atual; o rastro é
  ao mover. Desenhando, a pena pinta cada célula em que
  entra; apagando, apaga cada célula em que entra,
  inclusive pintura certa.
- Célula do contorno pintada vale **10 pontos** na
  primeira vez. Pintura fora do contorno — inclusive no
  interior do triângulo — é **mancha** (vermelha na
  CG6/SG6, emoldurada com ponto na RG6). O triângulo
  fecha quando **todo o contorno está pintado e não sobra
  mancha**, valendo **100 pontos** mais o tempo restante.
  **6 manchas** ao mesmo tempo, ou o **tempo esgotado**,
  custam **uma vida**: as manchas são limpas, a pintura
  certa fica e o tempo recomeça.
- **Nível (A):** base do triângulo de 7–9 / 9–11 / 11–13
  células (altura 4–5 / 5–6 / 6–7) e tempo por triângulo
  de 120/90/60 segundos (fácil/normal/difícil), com o
  ápice em posição sorteada.
- **Cota:** 4 triângulos (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, triângulos/cota e vidas; a
  linha de informação mostra número e tamanho do
  triângulo (base×altura), tempo, quantas células faltam
  e quantas manchas há.

## Adaptações declaradas

- O original era uma demonstração gráfica sem jogador: o
  computador desenhava o triângulo isósceles de uma vez.
  A pena que traça o contorno, os modos desenha/apaga, as
  manchas com limite de 6, o tempo por triângulo, os
  níveis de tamanho, as vidas, a cota de 4/7 triângulos,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm o triângulo
  isósceles de base e lados iguais em linhas serrilhadas
  do ápice às pontas da base, aqui em escada de células
  simétrica na tela 14×9.
- Na SG6 a tela vai em blocos (pontinho = contorno, bloco
  amarelo = pintado, vermelho = mancha, moldura azul =
  pena) e o placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/isosceles-triangle.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `isosceles-triangle.wav` / `isosceles-triangle.cas` | `isosceles-triangle-basic.wav` / `isosceles-triangle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `isosceles-triangle-mono.wav` / `isosceles-triangle-mono.cas` | `isosceles-triangle-mono-basic.wav` / `isosceles-triangle-mono-basic.cas` |
| SG6 em blocos | `isosceles-triangle-sg6.wav` / `isosceles-triangle-sg6.cas` | `isosceles-triangle-sg6-basic.wav` / `isosceles-triangle-sg6-basic.cas` |

Na CG6, tela azul com contorno em pontinhos amarelos,
pintura amarela, mancha vermelha e pena emoldurada de
vermelho. Na RG6, pontinhos e pintura pretos sobre fundo
branco, mancha emoldurada com ponto. Na SG6, a tela em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da tela
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `isosceles-triangle` | `$3051` |
| `isosceles-triangle-basic` | `$322F` |
| `isosceles-triangle-mono` | `$315C` |
| `isosceles-triangle-mono-basic` | `$333A` |
| `isosceles-triangle-sg6` | `$3116` |
| `isosceles-triangle-sg6-basic` | `$32F4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  contorno, pintura e pena da memória e traça os
  triângulos célula a célula alternando desenha/apaga —
  mancha proposital fora do contorno com D e limpeza com
  R, cota de 4 triângulos pelo teclado com vida extra na
  metade, pausa, cota 7, triângulo pelo joystick 1 e
  derrota por manchas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
