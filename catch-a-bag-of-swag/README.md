# Catch-a-Bag-of-Swag — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 603 da frente ZX 81 - MC 1000, fila A. Sacos de
dinheiro caem do prédio com valor sorteado: mova o apanhador
na rua e pegue o máximo antes que caiam no chão.

## Origem e troca declarada

O cogitado reservado da sequência era **“Westminstermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Catch-a-Bag-of-Swag**, type-in **ZX81 1K** de
  **Julian Downes**;
- revista ***Computer and Video Games***, **nº 3, janeiro
  de 1982**, páginas **60–61**, na seção *Three Sinclair 1K
  Wonders* (com Android Attack e Mole);
- o corpo da edição confere a mecânica: os sacos são de
  **valor aleatório** e o jogador move o apanhador para a
  esquerda e a direita com as teclas **5** e **8**, pegando
  o máximo possível para somar o **swag**; são **15 sacos**
  por partida, com total de swag e recorde (hi-swag) na
  tela. Não é Spectrum nem ZX80. *Swag*, da Howard Software,
  é outro jogo, já convertido na sequência 187.

Anti-duplicado: slug `catch-a-bag-of-swag`, título, variantes
com e sem hífen e fonte revista+edição+página foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/` das três faixas, incluindo
as sequências 603 e 604 reconferidas antes de finalizar —
livres. A pasta reservada
`cogitado-westminstermen-apprentice-rat/` foi renomeada para
`catch-a-bag-of-swag/` logo após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o apanhador para a esquerda e a direita na
  rua (no joystick 1, esquerda/direita fazem o mesmo). Os
  sacos caem do prédio um de cada vez, em coluna sorteada,
  valendo **1 a 5** — a linha de mensagem anuncia o valor
  (`SACO VALE 5`). Pegar vale o valor em swag e **10 pontos
  por unidade**; deixar cair na rua perde o saco.
- **Rodada de 12 sacos:** bater a **meta de swag** da rodada
  vence a rodada (+200 mais 5 por unidade de swag); não
  bater custa uma vida. A meta e a velocidade da queda vão
  pelo nível: **fácil** meta 20 e queda lenta, **normal**
  meta 26, **difícil** meta 32 e queda rápida. Os sacos
  pegos ficam enfileirados na rua, e o recorde de swag da
  rodada fica guardado.
- **Cota:** 2 rodadas vencidas (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; as linhas
  de informação mostram sacos feitos e swag (`2/12 SWAG 8`)
  e meta/pegos (`META 20 PEGOS 2`).

## Adaptações declaradas

- A partida de 15 sacos do original virou **rodada de 12
  sacos**, com meta de swag por nível, cota de 2/3 rodadas,
  vidas, pontos e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm os sacos de valor
  aleatório caindo, o apanhador movido para os lados, a soma
  do swag e o recorde.
- Controles do MC-1000 (O/P ou joystick 1) no lugar das
  teclas 5/8 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/catch-a-bag-of-swag.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `catch-a-bag-of-swag.wav` / `.cas` | `catch-a-bag-of-swag-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `catch-a-bag-of-swag-mono.wav` / `.cas` | `catch-a-bag-of-swag-mono-basic.wav` / `.cas` |
| SG6 em blocos | `catch-a-bag-of-swag-sg6.wav` / `.cas` | `catch-a-bag-of-swag-sg6-basic.wav` / `.cas` |

Na CG6, céu azul, prédio vermelho com janelas amarelas,
sacos, apanhador, nuvens e textos amarelos, rua verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `catch-a-bag-of-swag` | `$2E35` |
| `catch-a-bag-of-swag-basic` | `$3013` |
| `catch-a-bag-of-swag-mono` | `$2DD8` |
| `catch-a-bag-of-swag-mono-basic` | `$2FB6` |
| `catch-a-bag-of-swag-sg6` | `$2E1D` |
| `catch-a-bag-of-swag-sg6-basic` | `$2FFB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto apanhador
  que persegue a coluna do saco caindo — fecha a cota de 2
  rodadas pelo teclado, uma rodada pelo joystick 1, além de
  pausa, cota 3 e derrota por metas perdidas:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
