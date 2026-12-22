# Island Kingdom — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 590 da frente ZX 81 - MC 1000. Governe o feudo
insular de Pyromania por mandatos de 8 anos: plante para
alimentar os camponeses, compre e venda terra, invista em
escola e limpeza e não deixe a fome, a poluição ou a
falência derrubarem o reino.

## Origem e troca declarada

O cogitado reservado da sequência era **“Creswellmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81/TS1000
confirmado ainda não convertido:

- **Island Kingdom**, fita **TS1000/ZX81 16K** da
  **American Micro Products**, **1983**;
- a descrição pública confere a mecânica: governar o feudo
  insular de Pyromania por um mandato de oito anos,
  decidindo a cada ano quanta terra comprar ou vender,
  quanto pagar aos camponeses, quanto plantar e quanto
  gastar com educação e controle de poluição; terra
  desenvolvida traz dinheiro de turismo, mas a poluição
  corta colheitas e mata camponeses; fome, revolta,
  assassinato, impeachment e maremoto são riscos; 1.000
  milhas quadradas de floresta devem ser sempre mantidas,
  pois são caras demais para desenvolver; o tesouro é
  contado em Gellers e o mapa da ilha é desenhado em
  blocos.

Anti-duplicado: slug `island-kingdom`, título e
fonte+edição foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados por já convertidos
ou por não serem ZX81 no corpo da edição: Codebreaker
(= Code Breaker já convertido), One-Armed Bandit (variante
já convertida), Jam Search e Shipwreck (Spectrum no corpo
da Sinclair Programs de agosto de 1984), Anti-Missile
Defence (Spectrum no sumário/corpo de dezembro de 1983),
Starblasters e Brick Buster (já convertidos). A pasta
reservada `cogitado-creswellmen-apprentice-rat/` foi
renomeada para `island-kingdom/` imediatamente após
confirmar que o destino estava livre, e as pastas de
`sequencia-589/` e `sequencia-590/` foram reconferidas
antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 mandatos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** escolhe a ação (**PLANTA**, **COMPRA**, **VENDE**,
  **ESCOLA**, **LIMPA**, **ANO**), **A/Z** escolhe o lote
  (10, 50, 100, 200 ou 500) e **M** (ou fogo) executa. No
  joystick 1, as direções e o fogo fazem o mesmo. A linha
  de mensagem mostra ação, lote e o recurso em jogo (ex.:
  `PLANTA 100 G800`, `COMPRA 100 $2`).
- **PLANTA** gasta 1 grão de semente por acre; o plantio é
  limitado pela terra fora da floresta e pela mão de obra
  (10 acres por camponês). **COMPRA/VENDE** negociam terra
  ao preço do ano (1 a 3 Gellers por acre); a floresta de
  1.000 acres nunca é vendida. **ESCOLA** e **LIMPA**
  gastam Gellers do tesouro: cada 10 gastos sobem a
  educação em 1 ou baixam a poluição em 1.
- **ANO** fecha o ano: colheita de 2 a 5 grãos por acre
  conforme nível, sorte e poluição; cada camponês come 3
  grãos — faltando, há fome e a população cai. Sobrando,
  a população cresce com a educação. O tesouro recebe
  impostos e turismo (população e educação) e paga o
  trabalho do plantio; a poluição sobe com o plantio e cai
  com a educação. Seca/maremoto pode levar metade dos
  grãos (chance 8/14/20% conforme o nível).
- Começa com terra de 3.000 acres, 100 camponeses,
  educação 10 e, conforme o nível, tesouro de
  1.500/1.000/700 Gellers, grãos de 1.000/800/600 e
  poluição de 10/20/30. A poluição inicial sobe 5 a cada
  mandato cumprido.
- **Meta:** fechar os **8 anos** do mandato (+500 pontos,
  mais população e tesouro/20). População abaixo de 50,
  poluição em 100 ou tesouro negativo é colapso e custa
  uma vida.
- **Cota:** 2 mandatos (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mandatos/cota e vidas; as linhas
  de informação mostram ano e população (`ANO 2/8 POP103`)
  e tesouro/terra (`G1706 T3000`).

## Adaptações declaradas

- As decisões anuais digitadas do original viraram ações
  em lotes de 10/50/100/200/500; o salário dos camponeses
  virou ração de grãos (3 por pessoa ao ano) e a semente
  custa 1 grão por acre; turismo e impostos foram
  resumidos numa receita anual por população e educação.
- Cota de 2/3 mandatos de 8 anos, níveis, vidas, pontos,
  bônus, colapso por fome/poluição/falência e seca/maremoto
  que leva metade dos grãos são acréscimos do padrão da
  frente para partida solo curta. Do original vêm
  Pyromania, o mandato de 8 anos, as decisões de terra,
  plantio, educação e poluição, a floresta intocável de
  1.000 acres, os Gellers e o mapa da ilha em blocos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/island-kingdom.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `island-kingdom.wav` / `island-kingdom.cas` | `island-kingdom-basic.wav` / `island-kingdom-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `island-kingdom-mono.wav` / `island-kingdom-mono.cas` | `island-kingdom-mono-basic.wav` / `island-kingdom-mono-basic.cas` |
| SG6 em blocos | `island-kingdom-sg6.wav` / `island-kingdom-sg6.cas` | `island-kingdom-sg6-basic.wav` / `island-kingdom-sg6-basic.cas` |

Na CG6, mar azul, ilha e floresta verdes, vila, plantação
e textos amarelos, informações vermelhas. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `island-kingdom` | `$3B12` |
| `island-kingdom-basic` | `$3CF0` |
| `island-kingdom-mono` | `$3AB5` |
| `island-kingdom-mono-basic` | `$3C93` |
| `island-kingdom-sg6` | `$3AA4` |
| `island-kingdom-sg6-basic` | `$3C82` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  governante que planta 500 acres por ano, limpa quando a
  poluição passa de 45, investe em escola e fecha o ano —
  cumpre a cota de 2 mandatos pelo teclado e um mandato
  pelo joystick 1, além de plantar/comprar/vender/escola/
  limpeza em lote de 10, pausa, cota 3 e derrota por fome
  ao fechar anos sem plantar:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
