# Space Blockade — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 602 da frente ZX 81 - MC 1000, fila A. A armada
alienígena cerca a Terra: guie as naves de fuga dos
sobreviventes entre os atacantes até a estação espacial.

## Origem e troca declarada

O cogitado reservado da sequência era **“Lakewoodmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Space Blockade**, type-in **ZX81**;
- revista ***Computer and Video Games***, **nº 27, janeiro
  de 1984**, páginas **102–103** (o sumário credita David
  Langford por parte do crédito do jogo);
- o corpo da edição confere a mecânica: uma armada
  alienígena cerca a Terra, as defesas foram destruídas e
  os sobreviventes fogem em naves rumo à última estação
  espacial bem defendida; as naves são invisíveis aos
  scanners alienígenas, mas o piloto precisa guiá-las
  **entre os atacantes** que cercam o planeta. Teclas
  originais: **5** esquerda, **8** direita, **6** paira
  (hover). **100 pontos** por fuga bem-sucedida e **−50**
  por colisão. Não é Spectrum nem ZX80.

Anti-duplicado: slug `space-blockade`, título, variantes
com e sem hífen e fonte revista+edição+página foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as sequências
601 e 602 reconferidas antes de finalizar — livres.
*Blockade Runner* é outro jogo, já convertido, e *Rat
Invasion* (Sinclair Programs, janeiro de 1984, p. 33),
candidato temático, já foi convertido na sequência 189. A
pasta reservada `cogitado-lakewoodmen-apprentice-rat/` foi
renomeada para `space-blockade/` logo após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **nave de fuga** sobe sozinha da base, na parte inferior
  da arena 20×10, rumo à **estação** no topo. **O/P**
  desvia para a esquerda/direita (ou as direções do
  joystick 1), **Z** (baixo do joystick) **paira**,
  segurando a subida enquanto a frota passa, e **M** (ou
  fogo) dá um **impulso** de 2 casas para cima.
- A **frota alienígena** patrulha as faixas do meio,
  andando de um lado para o outro e invertendo nas bordas.
  **Estrelas** valem +20 ao passar por elas. Alcançar a
  estação fecha a fuga: **+100**. Colidir com um alienígena
  custa **−50** e uma vida; ficar **sem tempo** também
  custa uma vida, e a fuga recomeça.
- Nível (A): tempo 60/50/40, frota de 6/8/10 naves,
  estrelas 6/7/8, frota a cada 34/26/19 quadros e subida a
  cada 30/24/18 quadros conforme fácil/normal/difícil, com
  a frota acelerando 1 quadro por fuga feita (piso 9).
- **Cota:** 6 fugas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram fuga e estrelas restantes
  (`FUGA 1 EST 6`) e tempo/frota (`T59 FROTA 6`).

## Adaptações declaradas

- Do original vêm a fuga entre os atacantes rumo à estação,
  o pairar, os +100 por fuga e os −50 por colisão. Arena
  20×10, subida automática com impulso, estrelas, tempo por
  fuga, níveis, vidas, cota e bônus são acréscimos do
  padrão da frente para partida solo curta (o bônus de 200
  do original acima de 750 pontos vira o bônus padrão de
  300 + 100/vida).
- Controles do MC-1000 (O/P, Z para pairar, M ou joystick
  1), no lugar das teclas 5/8/6 do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/space-blockade.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-blockade.wav` / `space-blockade.cas` | `space-blockade-basic.wav` / `space-blockade-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-blockade-mono.wav` / `space-blockade-mono.cas` | `space-blockade-mono-basic.wav` / `space-blockade-mono-basic.cas` |
| SG6 em blocos | `space-blockade-sg6.wav` / `space-blockade-sg6.cas` | `space-blockade-sg6-basic.wav` / `space-blockade-sg6-basic.cas` |

Na CG6, céu azul, frota e bordas verdes, nave, estação,
estrelas e textos amarelos, textos de informação vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `space-blockade` | `$3473` |
| `space-blockade-basic` | `$3651` |
| `space-blockade-mono` | `$3424` |
| `space-blockade-mono-basic` | `$3602` |
| `space-blockade-sg6` | `$3432` |
| `space-blockade-sg6-basic` | `$3610` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade da arena, desvia da frota pairando quando preciso e
  fecha a cota de 6 fugas pelo teclado e uma fuga pelo
  joystick 1, além de impulso, pausa, cota 10 e derrota por
  colisão com a frota:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
