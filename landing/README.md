# Landing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 599 da frente ZX 81 - MC 1000. A cápsula de fuga
da nave-zoo Menagerie cai com animais raros a bordo:
queime o petrol na hora certa e pouse devagar na clareira,
antes que os bichos se machuquem.

## Origem e troca declarada

O cogitado reservado da sequência era **“Caspermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **Landing** (no corpo da edição, **Lander**), type-in
  **ZX81 16K** de **Richard Santy**;
- revista ***Sinclair Programs***, edição de **abril de
  1985**, página **53**;
- o corpo da edição confere a mecânica: a nave-zoo
  Menagerie foi destruída e a cápsula de fuga leva animais
  raros acostumados à gravidade zero; controlando o uso do
  combustível, o jogador tenta o pouso perfeito — tocar o
  solo a mais de 5 (parsecs por hora, no texto) mata todos,
  a mais de 1 fere vários, e até 1 é pouso perfeito. A tela
  do original mostra altura, velocidade e petrol.

Anti-duplicado: slug `landing`, título e fonte
revista+edição+página foram conferidos nos 3 catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia (`lander`,
`landing`) — livres. Candidatos descartados: Inca Tomb (é
o Aztec Tomb já convertido), Star Score (é o Star Dodge já
convertido) e David's Run, Knockout Fred and the
Circlemen e Santa's Helper (já convertidos com outra
grafia de slug). A pasta reservada
`cogitado-caspermen-apprentice-rat/` foi renomeada para
`landing/` só após confirmar que o destino não existia,
com reconferência das sequências 599 e 600.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 pousos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **M** (ou fogo) liga o propulsor e queima combustível
  para frear a queda; **O/P** (ou esquerda/direita do
  joystick 1) deriva a cápsula até a clareira de 3 casas.
  Pousar com deriva lateral, fora da clareira ou sem tempo
  custa uma vida.
- Cada rodada leva **5 bichos** de uma espécie (panda,
  koala, tigre, lobo, em rodízio). A velocidade de toque
  decide o destino deles, como no original: **até 1** é
  pouso perfeito e salva todos (150 pontos + combustível
  restante + 20 por bicho); **de 2 a 5** fere parte deles
  e salva o resto (60 + metade do combustível + 20 por
  bicho salvo), contando para a cota; **acima de 5** a
  cápsula bate e perde-se uma vida.
- Rajadas de **vento** empurram a cápsula de lado por
  alguns segundos — corrija com O/P e não pouse derivando.
- Nível muda combustível (90/70/55), velocidade inicial e
  tempo da rodada; a gravidade aperta nas espécies mais
  pesadas do rodízio.
- **Cota:** 4 pousos (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as linhas
  de informação mostram altura/velocidade e
  combustível/bichos a bordo, com barras de combustível e
  velocidade.

## Adaptações declaradas

- O original é por turnos (digitar a queima a cada passo);
  aqui a descida é em tempo real, com propulsor contínuo,
  deriva lateral até a clareira, vento em rajadas, espécies
  em rodízio, contagem de bichos salvos/feridos, níveis,
  cota, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm a
  cápsula da Menagerie, os animais raros, altura,
  velocidade e petrol, e os limites de toque 1 e 5.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/landing.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `landing.wav` / `landing.cas` | `landing-basic.wav` / `landing-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `landing-mono.wav` / `landing-mono.cas` | `landing-mono-basic.wav` / `landing-mono-basic.cas` |
| SG6 em blocos | `landing-sg6.wav` / `landing-sg6.cas` | `landing-sg6-basic.wav` / `landing-sg6-basic.cas` |

Na CG6, céu azul, solo verde, clareira e textos amarelos,
cápsula e alertas vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `landing` | `$3544` |
| `landing-basic` | `$3722` |
| `landing-mono` | `$3508` |
| `landing-mono-basic` | `$36E6` |
| `landing-sg6` | `$32C7` |
| `landing-sg6-basic` | `$34A5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  altura/velocidade/posição, corrige a deriva até a
  clareira e dosa o propulsor para tocar devagar — fecha a
  cota de 4 pousos pelo teclado e pousa pelo joystick 1,
  além de Q inerte, queda sem propulsor, pausa, cota 6,
  nível difícil e derrota por vidas:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
