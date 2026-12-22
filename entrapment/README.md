# Entrapment — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 317 da frente ZX 81 - MC 1000. Você comanda a
corda de asteriscos e o computador a corda de sinais de
mais, num retângulo cercado: cada casa pisada vira parede
e vence a rodada quem encurralar a cabeça do outro sem
saída.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sailor and His
Son”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Entrapment**, type-in **ZX81/TS1000 8K**;
- revista ***SYNC***, edição de **agosto de 1982**, página
  **10**, catalogado no Timex/Sinclair Computers;
- a descrição pública confere a mecânica: o campo é um
  retângulo com dois pontos de partida, o computador
  controla o caractere **+** e o jogador o asterisco
  invertido; o computador nunca bate na borda, em si mesmo
  nem na corda do jogador enquanto houver direção livre;
  vence quem deixar a cabeça do outro sem direção livre, e
  o jogador perde se a corda dele for encurralada.

Anti-duplicado: slug `entrapment`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Death Trap,
Mouse Trap/Mousetrap, Speed Trap, Gobble Trap e Trap são
outros jogos, já convertidos). Candidatos descartados da
*Sinclair Programs* de julho/agosto de 1982: Fire Escape
(sumário dizia Fire Brigade; já convertido), Memory Test
(já convertido como Memory) e Knight's Move (perto demais
de Knight's Tour, já convertido). A pasta reservada
`cogitado-sailor-son/` foi renomeada para `entrapment/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 armadilhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A cabeça do jogador (**\***, amarela na CG6) anda sozinha;
  **O/P** vira para esquerda/direita e **A/Z** para
  cima/baixo. No joystick 1, as direções fazem o mesmo.
  Segurar **M** (ou o fogo) acelera o passo. Não há
  meia-volta: virar para trás é ignorado.
- Cada casa pisada vira parede permanente, sua ou do
  computador (**+**, vermelho na CG6). Bater em parede,
  rastro ou borda custa uma vida; deixar o computador sem
  saída fecha uma **armadilha** (+250 pontos, mais 2 pontos
  por passo sobrevivido).
- **Nível (A):** no fácil o passo é lento e o computador
  segue a ordem fixa do original (direita, esquerda, baixo,
  cima — a primeira direção livre); no normal ele escolhe a
  direção com mais saídas livres; no difícil ele mede a
  área livre alcançável de cada direção e o passo é rápido.
- **Cota:** 3 armadilhas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, armadilhas/cota e vidas; a linha
  de informação mostra rodada e passos (`ROD 1 PASSO 20`).

## Adaptações declaradas

- Arena de **20×10** casas com partidas fixas (jogador à
  esquerda andando para a direita, computador à direita),
  sem meia-volta, fogo que acelera, níveis com esperteza
  crescente do computador, cota de 3/5 armadilhas, vidas,
  pontos e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm as duas cordas
  (\* do jogador, + do computador), o retângulo cercado, o
  rastro que vira parede, o computador que só bate quando
  não há direção livre e, no fácil, a ordem fixa de
  tentativa dele.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/entrapment.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `entrapment.wav` / `entrapment.cas` | `entrapment-basic.wav` / `entrapment-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `entrapment-mono.wav` / `entrapment-mono.cas` | `entrapment-mono-basic.wav` / `entrapment-mono-basic.cas` |
| SG6 em blocos | `entrapment-sg6.wav` / `entrapment-sg6.cas` | `entrapment-sg6-basic.wav` / `entrapment-sg6-basic.cas` |

Na CG6, arena azul, corda do jogador amarela, corda do
computador vermelha e textos amarelos/vermelhos. Na RG6,
asteriscos e sinais de mais pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `entrapment` | `$31E8` |
| `entrapment-basic` | `$33C6` |
| `entrapment-mono` | `$31BB` |
| `entrapment-mono-basic` | `$3399` |
| `entrapment-sg6` | `$31B2` |
| `entrapment-sg6-basic` | `$3390` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e as cabeças e busca 5 passos contra a ordem fixa do
  computador no nível fácil — fecha a cota de 3 armadilhas
  pelo teclado e uma armadilha pelo joystick 1, além de Q
  inerte no teclado, pausa, cota 5, intervalos dos três
  níveis e derrota por batida até zerar as vidas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
