# Knots — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 369 da frente ZX 81 - MC 1000. A corda do
navio está cheia de nós numerados e embaralhados:
desate os 10 na ordem pedida — de 1 a 10 ou de 10 a 1 —
antes que o relógio acabe e sem deixar o gato do convés
puxar a corda.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ant and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Knots**, de **Steve Simpson**, type-in ZX81 em
  BASIC da seção **The 1K Corral**;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1984**, página **105**;
- o índice de type-ins da revista registra o programa
  como `[G/1/B]` (jogo, ZX81, BASIC).

Anti-duplicado: slug `knots`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
a variante `knot` — livres. Candidatos descartados:
Ants (já convertido na sequência 283), Circle (já há
The Circle Game), Currency Conversion (já há Currency
Converter) e Getting Primed (já há Prime Numbers). A
pasta reservada `cogitado-ant-rat/` foi renomeada para
`knots/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 cordas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- A corda serpenteia pelo convés com **10 nós**
  numerados de 1 a 10, embaralhados em duas fileiras de
  cinco; os números ficam sob a cena, na mesma posição
  dos nós. O pedido aparece no topo (`DESATE 1 A 10` ou
  `DESATE 10 A 1`), com o tempo e o próximo número
  (`PROX`). **O/P** e **A/Z** movem o cursor entre os
  nós e **M** (ou fogo) desata. No joystick 1, as
  direções e o fogo fazem o mesmo. O nó do cursor fica
  vermelho e sublinhado; o próximo da ordem pisca na
  corda; nó desatado vira `X`.
- Nó certo vale 10 pontos. Soltar a corda inteira vale
  mais 50, mais 25 por nível, mais os segundos
  restantes. **Nó errado** aperta a corda e rouba 5 s.
  Tempo esgotado custa uma vida. O **gato** cruza o
  convés de tempos em tempos e, ao puxar a corda, rouba
  mais 5 s; o novelo rola no topo da cena.
- **Níveis:** fácil, ordem crescente de 1 a 10 e 40 s
  por corda; normal, ordem sorteada a cada corda e
  35 s; difícil, ordem decrescente de 10 a 1 e 25 s.
- **Cota:** 6 cordas soltas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, cordas/cota e vidas; as
  linhas de informação mostram o pedido, o tempo e o
  próximo número.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte. A corda
  de navio com 10 nós numerados para desatar na ordem
  pedida, o nó errado e o gato roubando 5 s, os níveis
  por ordem e tempo, vidas, pontos e cota de 6/10
  cordas são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/knots.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `knots.wav` / `knots.cas` | `knots-basic.wav` / `knots-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `knots-mono.wav` / `knots-mono.cas` | `knots-mono-basic.wav` / `knots-mono-basic.cas` |
| SG6 em blocos | `knots-sg6.wav` / `knots-sg6.cas` | `knots-sg6-basic.wav` / `knots-sg6-basic.cas` |

Na CG6, fundo azul de mar, corda e números amarelos,
nó do cursor e pedido vermelhos, convés e nós soltos
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `knots` | `$347F` |
| `knots-basic` | `$365D` |
| `knots-mono` | `$33FD` |
| `knots-mono-basic` | `$35DB` |
| `knots-sg6` | `$3380` |
| `knots-sg6-basic` | `$355E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o próximo nó, solta 6 cordas pelo teclado e desata
  pelo joystick 1, além de nó errado roubando 5 s, gato
  roubando 5 s, tempo esgotado, pausa, cota 10, nível
  difícil e derrota:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre
    branco);
  - SG6: **102/102**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
