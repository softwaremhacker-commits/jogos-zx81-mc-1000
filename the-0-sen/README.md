# THE 0-sen — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 324 da frente ZX 81 - MC 1000. Pilotando o
Caça Zero, derrube os mísseis inimigos que descem do céu
atirando para cima — acertar a ponta do míssel vale mais.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Axe and the
Trees”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **THE 0-sen** (THE 0-Fighter), de **Tatsuya Watanabe**,
  type-in **ZX81**;
- revista ***Micom BASIC***, edição de **novembro de
  1982** (a página não consta do registro público
  consultado);
- saiu ao lado de Kaitei Attack, do mesmo autor e edição,
  já convertido à parte nesta frente. A descrição pública
  confere: o Caça Zero se move nas quatro direções, atira
  nos mísseis inimigos mirando a ponta deles e não pode ser
  atingido pelo míssel.

Anti-duplicado: slug `the-0-sen` (e as variantes `0-sen`,
`zero-sen` e `the-zero-fighter`), título e fonte
revista+edição foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/` — livres. A pasta
reservada `cogitado-axe-trees/` foi renomeada para
`the-0-sen/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 14 mísseis), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem o Caça Zero pela grade 16×8 do
  céu (no joystick 1, as quatro direções). **M** (ou fogo)
  atira para cima; há 40 tiros por onda.
- Os **mísseis** descem do topo derivando de lado. Acertar
  a **ponta** (a cabeça do míssel) vale **80 pontos**;
  acertar o **corpo** vale **40**.
- O avião é **invulnerável** ao míssel, como no original:
  míssel que passa por ele não faz nada. Mas míssel que
  atinge o **chão/base** custa uma vida. Se o **tempo
  esgotar**, custa uma vida e a onda recomeça, mantendo os
  mísseis já derrubados.
- O **nível** muda o número e a velocidade dos mísseis e o
  tempo de cada onda: fácil **2 mísseis/120 s**, normal
  **3/105 s**, difícil **4/90 s**.
- **Cota:** 8 mísseis derrubados (padrão) ou 14. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mísseis/cota e vidas; as linhas
  de informação mostram mísseis, tempo, tiros restantes e
  acertos na ponta.

## Adaptações declaradas

- Do original vêm o Caça Zero que se move nas quatro
  direções, o tiro mirando a ponta do míssel inimigo e o
  avião invulnerável. A grade 16×8 com nuvens, base no
  chão, mísseis descendo em ondas e tiro vertical são a
  forma jogável curta no padrão da frente.
- Perder vida quando o míssel atinge a base, tempo por
  onda, 40 tiros por onda, cota de 8/14 mísseis, níveis,
  vidas, pontos (ponta 80/corpo 40) e bônus são acréscimos
  do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1), em vez
  das teclas 5/6/7/8 e A do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-0-sen.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-0-sen.wav` / `the-0-sen.cas` | `the-0-sen-basic.wav` / `the-0-sen-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-0-sen-mono.wav` / `the-0-sen-mono.cas` | `the-0-sen-mono-basic.wav` / `the-0-sen-mono-basic.cas` |
| SG6 em blocos | `the-0-sen-sg6.wav` / `the-0-sen-sg6.cas` | `the-0-sen-sg6-basic.wav` / `the-0-sen-sg6-basic.cas` |

Na CG6, céu azul, nuvens amarelas, avião e mísseis
vermelhos, chão verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade e
  as linhas de painel alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-0-sen` | `$315F` |
| `the-0-sen-basic` | `$333D` |
| `the-0-sen-mono` | `$3180` |
| `the-0-sen-mono-basic` | `$335E` |
| `the-0-sen-sg6` | `$31B1` |
| `the-0-sen-sg6-basic` | `$338F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade, alinha o avião sob o míssel mais baixo e atira
  — fecha a cota de 8 mísseis pelo teclado e derruba um
  pelo joystick 1, além de tiro, vida extra na metade da
  cota, pausa, cota 14 e derrota esperando os mísseis
  atingirem a base:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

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
