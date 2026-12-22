# Aster-Dive — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 308 da frente ZX 81 - MC 1000. Uma linha de
asteriscos mergulha pela tela: desvie das manchas que
descem ao acaso e sobreviva até cumprir a distância —
quanto mais durar, maior o placar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and
the Boar”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Aster-Dive**, type-in ZX81 de 1K em ***49 Explosive
  Games for the ZX81***, edição de **Tim Hartnell**
  (Interface, 1981), segundo programa do livro,
  página 7;
- o corpo da edição confere a mecânica: controlar uma
  linha de asteriscos que balança, guiando-a (com “M” e
  “Z” no original) entre manchas que aparecem ao acaso;
  quanto mais durar, maior o placar, que aparece no fim
  — passar de 275 era a marca sugerida.

Anti-duplicado: slug `aster-dive`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
de grafia com e sem hífen — livres (Asteroids e
Asteroid Belt são outros jogos). O primeiro substituto
cogitado, Several Times Knightly (capítulo 14 de
*Computer Puzzles for Spectrum & ZX81*), já estava
reivindicado por outro conversor da mesma sequência e
foi abandonado, com a pasta alheia deixada intacta. A
pasta reservada `the-lion-and-the-boar/` foi renomeada
para `aster-dive/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 mergulhos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** desvia a linha de asteriscos para a esquerda e
  para a direita; **M** (ou fogo) mergulha já: avança um
  passo na hora e rende 5 pontos a mais, com o risco de
  cair numa mancha. No joystick 1, as direções laterais
  e o fogo fazem o mesmo.
- As manchas descem uma fileira por passo do relógio.
  Bater numa mancha — ela alcançar a cabeça da linha ou
  a cabeça entrar numa mancha — custa uma vida e o
  mergulho recomeça. A linha de informação mostra a
  distância (`DISTANCIA 11/40`) e as manchas desviadas.
- **Nível:** fácil 2 manchas por fileira, passo a cada
  18 quadros, meta de **40 passos**; normal 3 manchas,
  13 quadros, meta **55**; difícil 4 manchas, 9 quadros,
  meta **70**.
- Cada passo sobrevivido vale 10 pontos, cada marco de
  10 passos vale 20 a mais e cumprir a distância vale
  300. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **Cota:** 2 mergulhos (padrão) ou 3.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mergulhos/cota e vidas.

## Adaptações declaradas

- No original a linha rola continuamente pela tela até
  bater, sem meta nem vidas; aqui o mergulho avança em
  passos com relógio, há meta de distância por nível,
  mergulho rápido com bônus de risco, vidas, pontos,
  cota e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm a linha de
  asteriscos que balança, as manchas ao acaso, o desvio
  lateral e o placar por sobrevivência.
- As teclas “M”/“Z” do original viraram O/P (desvio) e
  M/fogo (mergulho rápido), no padrão de controles da
  frente, com joystick 1 alternativo.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/aster-dive.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `aster-dive.wav` / `aster-dive.cas` | `aster-dive-basic.wav` / `aster-dive-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `aster-dive-mono.wav` / `aster-dive-mono.cas` | `aster-dive-mono-basic.wav` / `aster-dive-mono-basic.cas` |
| SG6 em blocos | `aster-dive-sg6.wav` / `aster-dive-sg6.cas` | `aster-dive-sg6-basic.wav` / `aster-dive-sg6-basic.cas` |

Na CG6, céu azul, linha de asteriscos, estrelas e
textos amarelos, manchas vermelhas e solo verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é reconstruída
  quando um passo ou desvio a altera, e só as células
  mudadas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `aster-dive` | `$35E7` |
| `aster-dive-basic` | `$37C5` |
| `aster-dive-mono` | `$3521` |
| `aster-dive-mono-basic` | `$36FF` |
| `aster-dive-sg6` | `$340F` |
| `aster-dive-sg6-basic` | `$35ED` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  escolhe a coluna de perigo mais distante a partir das
  fileiras de manchas lidas da memória — fecha a cota de
  2 mergulhos pelo teclado e um mergulho pelo joystick
  1, além de parede, mergulho rápido, pausa, cota 3 e
  derrota por batidas no nível difícil:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
