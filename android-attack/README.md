# Android Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 613 da frente ZX 81 - MC 1000, fila A. Androides
nascem nas bordas da arena e perseguem você passo a passo:
mova-se, encare o androide e atire antes que ele alcance
você ou a sua energia acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Jamestownmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Android Attack**, type-in **ZX81 1K** da seção
  *Three 1K Wonders*;
- revista ***Computer and Video Games***, **nº 3, janeiro
  de 1982**, página **60** — três jogos de 1K para o
  Sinclair sem expansão (Mole, Swag e Android Attack),
  conforme o sumário da edição e o índice de type-ins da
  revista, que conferem título, página e máquina ZX81;
  não é Spectrum nem ZX80.

Anti-duplicado: slug `android-attack`, título, variantes
com e sem hífen e fonte revista+edição+página foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md` e `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as pastas já
reservadas nas sequências 613 e 614 — livres (`androids`,
da sequência 18, é outro jogo). Candidatos descartados na
conferência: Cannon Master, Catch-a-Bag-of-Swag, Chicken,
Cosmax, Cosmos Landing, Dodgems e Fox at Dusk (já
convertidos na mesma revista) e Colditz Castle (já
convertido como Castle Colditz). A pasta reservada
`cogitado-jamestownmen-apprentice-rat/` foi renomeada para
`android-attack/` só após confirmar que o destino estava
livre, e reconferida logo após renomear e antes de
finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da seção, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 ondas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o herói na arena 20×10 e encara a
  direção do movimento; **M** (ou fogo) atira na direção
  encarada, acertando o primeiro androide na linha (pilares
  e bordas bloqueiam o tiro). No joystick 1, as direções e
  o fogo fazem o mesmo.
- Os **androides** nascem nas bordas e perseguem o herói
  passo a passo, contornando os pilares. Destruir um vale
  **100 pontos**; limpar a onda vale 100 mais a energia
  restante dividida por 10.
- **Células de energia** espalhadas pela arena valem
  **50 pontos e +100 de energia**. A energia drena com o
  tempo, com aviso quando está acabando.
- Androide que alcança o herói, ou energia que chega a
  zero, custa uma vida e a onda recomeça. São **3 vidas**;
  na metade da cota ganha-se uma vida extra.
- **Nível (A):** fácil tem 3 androides por onda, passo a
  cada 70 quadros, energia 1800 e 6 células; normal tem 4
  androides, passo a cada 55 quadros, energia 1500 e 7
  células; difícil tem 6 androides, passo a cada 40
  quadros, energia 1200 e 8 células.
- **Cota (B):** 6 ondas (padrão) ou 10. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, ondas/cota e vidas; as linhas de
  informação mostram onda e células (`ONDA 1 CEL 6`) e
  energia e androides vivos (`ENERGIA 1800 A2`).

## Adaptações declaradas

- Do original vêm o título, o tema dos androides atacando
  e o formato de jogo curto de 1K para o ZX81 sem expansão.
  A arena 20×10 com pilares, o tiro na direção encarada, a
  perseguição passo a passo, as células de energia, a
  energia que drena, as ondas, os níveis, a cota 6/10, as
  vidas, os pontos e os bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/android-attack.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `android-attack.wav` / `android-attack.cas` | `android-attack-basic.wav` / `android-attack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `android-attack-mono.wav` / `android-attack-mono.cas` | `android-attack-mono-basic.wav` / `android-attack-mono-basic.cas` |
| SG6 em blocos | `android-attack-sg6.wav` / `android-attack-sg6.cas` | `android-attack-sg6-basic.wav` / `android-attack-sg6-basic.cas` |

Na CG6, arena azul, androides e textos de informação
vermelhos, herói, células e placar amarelos, pilares e
bordas verdes. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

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
| `android-attack` | `$3ACA` |
| `android-attack-basic` | `$3CA8` |
| `android-attack-mono` | `$3A7B` |
| `android-attack-mono-basic` | `$3C59` |
| `android-attack-sg6` | `$3A89` |
| `android-attack-sg6-basic` | `$3C67` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  alinha o herói com o androide mais próximo, encara e
  atira — limpa a cota de 6 ondas pelo teclado e uma onda
  pelo joystick 1, além de tiro inicial, Q inerte, pausa,
  cota 10 e derrota andando até os androides:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
