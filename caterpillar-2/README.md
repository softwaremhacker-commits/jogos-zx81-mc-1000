# Caterpillar 2 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 347 da frente ZX 81 - MC 1000. Você é a
lagarta que anda sozinha pelo jardim: guie-a, coma as
folhas para crescer, apanhe a flor bônus e fuja pelo
portão que se abre antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Grasshopper
and the Ant”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Caterpillar 2**, de **Derek Scott**, type-in para
  **ZX81** (BASIC);
- publicado na ***ZX Computing***, **outubro/novembro de
  1983**, **p. 139**, conforme o índice de type-ins da
  revista (código G/1/B: jogo, ZX81, BASIC); o sumário
  da edição (grafia “Caterpiller 2”) convida o leitor a
  se contorcer para sair do programa (*wriggle your way
  out of this program if you can*).

É título distinto do **Caterpillar** já convertido na
frente (type-in da *Sinclair Programs*, fevereiro de
1984, p. 63, canhão contra lagarta de segmentos):
autor, fonte e mecânica são outros.

Anti-duplicado: slug `caterpillar-2` (e variantes
`caterpiller-2`, `caterpillar2`), título, autor e fonte
(revista+edição+página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
A pasta reservada `cogitado-grasshopper-ant/` foi
renomeada para `caterpillar-2/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
do sumário, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 fugas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **lagarta anda sozinha**; **O/P** e **A/Z** guiam
  (sem inverter de uma vez) e **M** (ou fogo) faz
  **correr**. No joystick 1, as direções e o fogo fazem
  o mesmo.
- Coma as **folhas** (+30 cada): a lagarta **cresce um
  segmento** por folha. Ao completar as folhas da
  rodada, o **portão** da direita abre — fuja por ele
  para completar a fuga (100 + segundos restantes).
- A **flor bônus** que aparece no jardim vale **50**.
- Bater em **pedra**, no **próprio corpo**, na **cerca**
  ou no **portão ainda fechado**, ou deixar o tempo
  acabar, custa uma vida.
- **Nível fácil:** 3 folhas, 45 s, passo lento.
  **Normal:** 4 folhas, 35 s. **Difícil:** 5 folhas,
  25 s, passo rápido. As pedras mudam de lugar a cada
  rodada.
- **Cota:** 3 fugas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas, o tempo
  restante, as folhas da rodada e mensagens do jardim
  (“FOLHA! +30”, “PORTAO ABERTO!”).

## Adaptações declaradas

- Do título e do sumário vêm a lagarta e o contorcer-se
  para sair; o resto é desenho próprio: jardim com
  pedras, folhas que fazem crescer, flor bônus, portão
  que abre, relógio por rodada, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/caterpillar-2.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `caterpillar-2.wav` / `caterpillar-2.cas` | `caterpillar-2-basic.wav` / `caterpillar-2-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `caterpillar-2-mono.wav` / `caterpillar-2-mono.cas` | `caterpillar-2-mono-basic.wav` / `caterpillar-2-mono-basic.cas` |
| SG6 em blocos | `caterpillar-2-sg6.wav` / `caterpillar-2-sg6.cas` | `caterpillar-2-sg6-basic.wav` / `caterpillar-2-sg6-basic.cas` |

Na CG6, jardim verde, corpo, folhas e textos amarelos,
cabeça, flor e portão vermelhos, pedras azuis. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `caterpillar-2` | `$396B` |
| `caterpillar-2-basic` | `$3B49` |
| `caterpillar-2-mono` | `$38F4` |
| `caterpillar-2-mono-basic` | `$3AD2` |
| `caterpillar-2-sg6` | `$35D5` |
| `caterpillar-2-sg6-basic` | `$37B3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê cabeça, folha, portão e direção, escolhe passo
  seguro por busca em largura e completa as 3 fugas da
  cota pelo teclado, bate na cerca, além de pausa, cota
  5, nível difícil, fuga e derrota pelo joystick 1:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
