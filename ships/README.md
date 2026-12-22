# Ships — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 331 da frente ZX 81 - MC 1000. O navio-alvo cruza
o mar a distâncias variadas do canhão: mire, calcule o
adiantamento e atire — acerto no meio do navio mostra
**BANG** e vale o dobro. Navio que foge custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Thorns”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Ships**, type-in **ZX81 1K** de **Ian Johnston**;
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, página **23**;
- o corpo da edição confere a mecânica: jogo de míssil em
  que o alvo se move a várias distâncias do canhão cruzando
  a tela e o objetivo é acertá-lo; dez navios passam e o
  placar é mostrado no fim; só um tiro de cada vez, e a
  habilidade é julgar quando atirar para míssil e navio
  coincidirem; acerto no meio do navio mostra **BANG**;
  **P** atirava o míssil; o revisor da revista fez no máximo
  quatro.

Anti-duplicado: slug `ships`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados da mesma edição: Fire Brigade (o corpo prova
que é Fire Escape, já convertido), Cover the Box (é o Shut
the Box, já convertido), Ol' Faithful (programa ZX80 no
corpo da edição) e Rainbow (Spectrum). A pasta reservada
`cogitado-fox-thorns/` foi renomeada para `ships/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 navios afundados), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o canhão pelo cais e **M** (ou fogo) atira o
  míssil. No joystick 1, esquerda/direita e fogo fazem o
  mesmo. Só **um míssil de cada vez**: errar só gasta o tiro.
- O navio, de **3 casas**, cruza da esquerda para a direita
  numa fileira que varia a cada navio — a **distância** do
  canhão. Quanto mais longe, mais pontos: acerto vale
  **50 + 10 por fileira de distância**, e acerto **no meio**
  vale o **dobro** (mensagem **BANG**).
- O míssil sobe mais devagar que o navio anda: é preciso
  atirar com **adiantamento**, como no original.
- **Nível A:** fácil, normal e difícil mudam a velocidade do
  navio; no difícil ele ainda **muda de fileira** no caminho.
- Navio que atravessa sem ser afundado **foge e custa uma
  vida**. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, afundados/cota e vidas; as linhas
  de informação mostram o número do navio e os afundados.

## Adaptações declaradas

- O canhão ganhou movimento **O/P** pelo cais (no original a
  coluna era fixa e **P** atirava); aqui **M** atira, no
  padrão da frente. O navio virou alvo de 3 casas, com o
  meio valendo o dobro — o **BANG** do original.
- Os dez navios por partida do original viraram a **cota de
  6 ou 10 afundados**; fuga custando vida, distância valendo
  mais pontos, níveis, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm o navio cruzando a distâncias variadas, um tiro de
  cada vez, o julgamento do momento do tiro e o BANG no
  meio.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/ships.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ships.wav` / `ships.cas` | `ships-basic.wav` / `ships-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ships-mono.wav` / `ships-mono.cas` | `ships-mono-basic.wav` / `ships-mono-basic.cas` |
| SG6 em blocos | `ships-sg6.wav` / `ships-sg6.cas` | `ships-sg6-basic.wav` / `ships-sg6-basic.cas` |

Na CG6, mar azul, casco vermelho, ponte, canhão, míssil e
textos amarelos, ondas e cais verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `ships` | `$308A` |
| `ships-basic` | `$3268` |
| `ships-mono` | `$3047` |
| `ships-mono-basic` | `$3225` |
| `ships-sg6` | `$2DFA` |
| `ships-sg6-basic` | `$2FD8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto artilheiro
  que mira com adiantamento calculado pela distância e pela
  velocidade do navio — afunda a cota de 6 pelo teclado
  (com BANG no primeiro navio) e um navio pelo joystick 1,
  além de mira O/P, tiro, fuga custando vida, pausa, cota 10,
  difícil mudando de fileira e derrota por fugas:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
