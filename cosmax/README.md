# Cosmax — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 591 da frente ZX 81 - MC 1000. Um alien por vez
desce vagando pelo céu em direção à sua base laser. A base
tem dois canhões, um em cada extremidade, e o tiro só acerta
quando um canhão está diretamente abaixo do centro do alien.
Acerte cedo, ainda no topo, para valer mais.

## Origem e troca declarada

O cogitado reservado da sequência era **“Philomathmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Cosmax**, type-in **ZX81 1K** de **Tim Bull**;
- revista ***Computer and Video Games***, **nº 2, dezembro
  de 1981**, páginas **58–59** (sumário: “COSMAX — Space
  Invaders in 1K”);
- o corpo da edição confere a mecânica: um alien por vez
  desce vagando lateralmente, em posição e altura iniciais
  aleatórias; há 4 variedades conforme o placar — acima de
  1.000 pontos vem a segunda geração, outra mutação aos
  2.000, e a quarta variedade pode cair a qualquer momento,
  é semi-invisível e vale bônus de 50 pontos; o acerto
  precoce vale 100 pontos no topo e só 5 no fim da descida;
  a base laser tem dois canhões, um em cada extremidade, e
  só acerta com um canhão diretamente abaixo do centro do
  alien; as teclas originais são 1 (esquerda), 3 (direita)
  e 0 (fogo, raios invisíveis); há uma só vida — o primeiro
  alien que atinge a base encerra a partida, e o que passa
  longe apenas recomeça o ciclo.

Anti-duplicado: slug `cosmax`, título e fonte
revista+edição+página foram conferidos nos três catálogos
da frente, em `repo/` e em todas as pastas `sequencia-*/`
das três faixas paralelas, incluindo variantes de grafia —
livres. Vizinhos distintos já convertidos (cosmos-landing,
swag, castle-colditz, gladiators, androids) não são este
jogo. A pasta reservada
`cogitado-philomathmen-apprentice-rat/` foi renomeada para
`cosmax/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil —
  velocidade de descida do alien), **B** alterna a cota (2
  ou 3 esquadrões), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- **O/P** move a base para a esquerda/direita e **M** (ou o
  fogo do joystick 1) atira. No joystick 1, esquerda/direita
  e fogo fazem o mesmo. A tecla **Q** é inerte no teclado
  (é o “baixo” do joystick 1).
- O tiro só acerta se um dos dois canhões — a 2 células do
  centro da base — estiver diretamente abaixo do centro do
  alien. Alinhe um canhão, não o centro da base.
- Pontos do abate: **100** no topo, caindo 5 por meio-passo
  de descida até **15** embaixo; a variedade semi-invisível
  (pisca na tela) vale **+50** de bônus.
- Variedades: tipo 1 no início; acima de **1.000** pontos
  vem a geração 2 (mais rápida); aos **2.000**, a mutação 3
  (mais rápida e vagante); a semi-invisível pode vir a
  qualquer momento.
- Se o alien chegar ao solo perto da base, você perde uma
  vida; se passar longe, o ciclo recomeça sem custo.
- Cada **10 abates** derrubam um esquadrão. Cumpra a cota
  de 2 ou 3 esquadrões para vencer: na metade da cota ganha
  uma vida extra, e ao cumprir recebe bônus de **300** mais
  **100 por vida** restante. São 3 vidas.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T volta ao
  título).

Adaptações declaradas em relação ao original: O/P + M no
lugar das teclas 1/3/0; grade 20×10 com descida em 18
meios-passos e pontos 100−5 por meio-passo (100 no topo,
15 embaixo, em vez de 100 a 5); canhões a 2 células do
centro; variedades mais rápidas/vagantes; 3 vidas (o
original tem 1); esquadrões de 10 abates com cota 2/3 (B),
velocidade por nível (A), vida extra na metade da cota e
bônus 300 + 100/vida, no padrão da frente.

## Fitas

| Arquivo | Variante | Carga |
|---|---|---|
| `cosmax.wav` / `cosmax.cas` | CG6 colorida | TLOAD (gaming) |
| `cosmax-basic.wav` / `cosmax-basic.cas` | CG6 colorida | BASIC (LOAD+RUN) |
| `cosmax-mono.wav` / `cosmax-mono.cas` | RG6 preto sobre branco | TLOAD (gaming) |
| `cosmax-mono-basic.wav` / `cosmax-mono-basic.cas` | RG6 preto sobre branco | BASIC (LOAD+RUN) |
| `cosmax-sg6.wav` / `cosmax-sg6.cas` | SG6 blocos, placar em blocos | TLOAD (gaming) |
| `cosmax-sg6-basic.wav` / `cosmax-sg6-basic.cas` | SG6 blocos, placar em blocos | BASIC (LOAD+RUN) |

Os `.bin` e `.map` de cada build acompanham as fitas.
`./build.sh` recompila os seis builds (z88dk `+mc1000`
local do projeto do Freeway, se existir) e confere
`BSS_END < $4000` em todos.

## Técnica e testes

Mesmo fonte C (`src/cosmax.c`) nas três variantes: CG6
colorida, RG6 fiel preto sobre branco (`-DMONO`) e SG6 em
blocos com placar em blocos (`-DSG6`). Modo de jogo
(gaming) com IRQ própria e matriz de teclado direta via
AY-3-8910 com reg7 reescrito; desenho incremental, sem
redesenhar a cena toda. Textos em pt-BR sem acentos.

`BSS_END` dos seis builds (conferidos no `build.sh`):

| Build | BSS_END |
|---|---|
| cosmax (gaming) | $2EE9 |
| cosmax-basic | $30C7 |
| cosmax-mono (gaming) | $2E8A |
| cosmax-mono-basic | $3068 |
| cosmax-sg6 (gaming) | $2ED6 |
| cosmax-sg6-basic | $30B4 |

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
alinha um canhão sob o centro do alien e atira até cumprir
a cota, e depois fica sob o alien sem atirar até perder as
vidas: **CG6 75/75, RG6 76/76** (checagem extra preto
sobre branco) e **SG6 75/75**, verdes. Os seis previews
(título e jogo nas três variantes) foram gerados pelo
smoke e conferidos visualmente.

Ressalvas: o smoke roda em emulador de CPU e não prova
fita, som nem hardware real; a SG6 é tela cheia em blocos
(não mistura texto e blocos célula a célula) e o EMU1000
não renderiza SG6 — usar MAME/MAME4droid; as fitas usam
`-Cz--fast`, que pode exigir recompilar sem a opção em
hardware real.
