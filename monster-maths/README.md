# Monster Maths — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 321 da frente ZX 81 - MC 1000. Vinte contas por
rodada e um monstro faminto do outro lado do abismo: cada
erro coloca uma tábua na ponte, e com dez tábuas ele
atravessa e devora você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Travellers
and the Plane-Tree”** (fábula de Esopo). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só a fábula. Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Monster Maths**, de **Russell Newby**, type-in para o
  **ZX81 de 1K** em ***Sinclair Programs***,
  **janeiro/fevereiro de 1983, p. 42**. O corpo da edição
  foi conferido: jogo educativo que põe **20 problemas**
  de soma (parcelas de 10 a 59); cada resposta errada
  estende uma ponte em direção ao monstro faminto, e
  **10 erros** permitem que ele atravesse e devore o
  aluno.

Anti-duplicado: slug `monster-maths`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com
e sem hífen — livres (distinto de *3D Monster Maze*,
*Monster Muncher*, *Monster Mine*, *Monsters of
Galacticon* e *Monster Pit*, já convertidos). Na mesma
edição, *Rabbit Run* é programa de **Spectrum**, e
*Tiddlywink* e *Death Run* já foram convertidos;
*Music Machine* e *Lineal Regression*, da mesma
sequência 321, são de outros conversores. A pasta
reservada `cogitado-travellers-plane/` foi renomeada
para `monster-maths/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada conta mostra **4 cartas** com respostas possíveis;
  **só uma** está certa. **O/P** e **A/Z** movem o cursor
  entre as cartas e **M** (ou fogo) **escolhe** a carta.
- Carta errada é **riscada**, coloca uma **tábua na
  ponte** e o monstro avança um passo; dá para tentar
  outra carta da mesma conta. **Tempo esgotado** também
  coloca tábua e passa à conta seguinte. Com **10
  tábuas** o monstro cruza a ponte e perde-se uma vida.
- Acertar as **20 contas** da rodada com a ponte
  incompleta vence a rodada.
- **Nível fácil:** só soma, parcelas de 10 a 59 (como o
  original), 20 s por conta. **Normal:** soma, subtração
  e multiplicação, 15 s. **Difícil:** contas maiores,
  12 s.
- Conta certa vale **50 + 25 por nível + segundos
  restantes**.
- **Cota:** 2 rodadas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Do original vêm as 20 contas por rodada, a soma com
  parcelas de 10 a 59 no nível fácil, a ponte que cresce
  a cada erro e os 10 erros que deixam o monstro cruzar.
- Recriação declarada desta conversão, no padrão da
  frente: responder escolhendo entre 4 cartas (em vez de
  digitar o resultado), os níveis normal e difícil com
  subtração e multiplicação, tempo por conta contando
  como erro, pontos, vidas e cota de 2 ou 3 rodadas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/monster-maths.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `monster-maths.wav` / `monster-maths.cas` | `monster-maths-basic.wav` / `monster-maths-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `monster-maths-mono.wav` / `monster-maths-mono.cas` | `monster-maths-mono-basic.wav` / `monster-maths-mono-basic.cas` |
| SG6 em blocos | `monster-maths-sg6.wav` / `monster-maths-sg6.cas` | `monster-maths-sg6-basic.wav` / `monster-maths-sg6-basic.cas` |

Na CG6, fundo azul, penhascos verdes, ponte amarela,
monstro vermelho e cartas amarelas com cursor verde e
carta riscada vermelha. Na RG6, tudo preto sobre branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as cartas cujo estado muda e a
  cena quando a ponte ganha tábua são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `monster-maths` | `$31C6` |
| `monster-maths-basic` | `$33A4` |
| `monster-maths-mono` | `$327C` |
| `monster-maths-mono-basic` | `$345A` |
| `monster-maths-sg6` | `$32AB` |
| `monster-maths-sg6-basic` | `$3489` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o índice da carta certa, erra de propósito colocando
  tábua e riscando a carta, resolve as 20 contas de duas
  rodadas pelo teclado até cumprir a cota, deixa o tempo
  esgotar colocando tábua, além de pausa, cota 3, nível
  difícil, conta pelo joystick 1 e derrota com o monstro
  cruzando a ponte até zerar as vidas:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
