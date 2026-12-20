# Become an Artist! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 289 da frente ZX 81 - MC 1000. Um modelo surge
no cavalete da esquerda e a tela em branco espera à
direita: pinte célula a célula até igualar o desenho,
sem desperdiçar a tinta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hawk and the
Pigeons”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Become an Artist!**, programa ZX81 de *The ZX81
  Pocket Book*, de **Trevor Toms**, Phipps Associates,
  **1981**, página **62** (o sumário do livro confere
  título e página; é o programa de desenho do capítulo
  de dicas, entre o Digital Clock, p. 59, e o capítulo
  de justificação decimal, p. 65).

Anti-duplicado: slug `become-an-artist`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. O **Artist** da J.K. Greye
(sequência 13) e o **Mini Artist** da *Sinclair Programs*
são outros programas, já convertidos; os demais
programas do Pocket Book (Pinning the Tail, Ski Run,
Ball & Bucket, Pro-Am Golf Putting, Etch-a-Sketch,
Jaws, Fruit Machine etc.) também já foram convertidos.
A pasta reservada `the-hawk-and-the-pigeons/` foi
renomeada para `become-an-artist/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da posição do
programa no livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 desenhos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o cursor para esquerda/direita, **A/Z**
  para cima/baixo (com volta nas bordas) e **M** (ou
  fogo) **pinta ou apaga** a célula sob o cursor. No
  joystick 1, as direções e o fogo fazem o mesmo.
- O **modelo** fica à esquerda (células cheias amarelas,
  vazias em moldura) e a **tela** à direita (pintadas
  vermelhas, vazias em anel). A linha de informação
  mostra tempo, tinta restante e quantas células ainda
  diferem (`TINTA 11 F7`).
- **Níveis:** fácil modelo 4×3, 75 segundos e tinta =
  células pintadas do modelo + 6; normal 4×4, 60
  segundos e folga de 4; difícil 4×5, 45 segundos e
  folga de 2. Cada pincelada — pintar ou apagar —
  gasta 1 de tinta, então corrigir borrão custa caro.
- **8 motivos** sorteados (casa, flor, barco, peixe,
  árvore, sol, gato e estrela), às vezes espelhados; o
  nome do motivo aparece ao começar a rodada.
- Igualar o modelo fecha o desenho: **100 pontos + 2 por
  segundo restante + 10 por tinta que sobrou**. Ficar
  **sem tinta** ou deixar o **tempo esgotar** perde uma
  vida e revela em moldura vermelha as células que
  diferiam.
- **Cota:** 6 desenhos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.

## Adaptações declaradas

- O original é um programa de desenho livre; aqui ele
  vira jogo de copiar o modelo com tinta e tempo
  limitados, motivos sorteados, níveis, vidas, cota,
  pontos e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm o cavalete, a
  tela em branco e o pintar célula a célula.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/become-an-artist.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `become-an-artist.wav` / `become-an-artist.cas` | `become-an-artist-basic.wav` / `become-an-artist-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `become-an-artist-mono.wav` / `become-an-artist-mono.cas` | `become-an-artist-mono-basic.wav` / `become-an-artist-mono-basic.cas` |
| SG6 em blocos | `become-an-artist-sg6.wav` / `become-an-artist-sg6.cas` | `become-an-artist-sg6-basic.wav` / `become-an-artist-sg6-basic.cas` |

Na CG6, fundo azul, modelo e textos amarelos, tela
pintada e destaques vermelhos, células vazias verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `become-an-artist` | `$3291` |
| `become-an-artist-basic` | `$346F` |
| `become-an-artist-mono` | `$32B4` |
| `become-an-artist-mono-basic` | `$3492` |
| `become-an-artist-sg6` | `$306B` |
| `become-an-artist-sg6-basic` | `$3249` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  pintor que lê modelo e tela, pinta e apaga uma célula
  errada gastando tinta, copia os desenhos célula a
  célula até fechar a cota de 6 pelo teclado e um
  desenho pelo joystick 1, além de derrota gastando a
  tinta, pausa, cota 10 e timeout no difícil:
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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
