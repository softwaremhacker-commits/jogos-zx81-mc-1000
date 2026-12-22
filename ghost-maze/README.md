# Ghost Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 318 da frente ZX 81 - MC 1000. No labirinto do
fantasma, você só vê as casas à frente e aos lados: vire,
ande e ache a saída em cruz antes que o tempo acabe — e
cuidado, o fantasma teleporta quem encosta nele.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Satyr and the
Traveller”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (a grafia
“Traveler” já entrou como troca em sequência anterior, com
outro substituto). Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Ghost Maze**, de **Colin Reynolds**, type-in para o
  **ZX81** em ***Creepy Computer Games*** (**Usborne,
  1983**), página não localizada nas fontes consultadas. O
  livro saiu para ZX81, BBC Micro, Oric, TRS-80, Apple e
  Dragon 32, com a listagem do ZX81 como base e linhas de
  conversão para as outras máquinas.

Anti-duplicado: slug `ghost-maze`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. **Ghost Chase**, **Ghost Guzzler**, **Ghost
Hunt**, **Ghost Trekker**, **Ghostbusters** e **One Little
Ghost** já convertidos são outros títulos, de outras fontes.
A pasta reservada `cogitado-satyr-traveller/` foi renomeada
para `ghost-maze/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do jogo, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Você está num **labirinto 12×9** (três desenhos que se
  alternam) e só enxerga **4 casas à frente** e as casas
  dos lados, como no original. O placar mostra o **rumo**
  (norte/leste/sul/oeste) e o tempo.
- **O/P** viram à esquerda/direita, **A** anda para a
  frente e **Z** recua; no joystick 1, esquerda/direita
  viram, cima anda e baixo recua.
- A **saída em cruz** fica no canto oposto à entrada.
  Chegar nela vence o labirinto.
- O **fantasma** anda pelo labirinto. Se ele encostar em
  você (ou você nele), ele **teleporta** você para longe
  da saída e tira **15 segundos** do relógio. O aviso
  “FANTASMA PERTO!” aparece quando ele está a até 3 casas.
- **M** (ou fogo) **marca giz** no chão da casa atual, para
  não andar em círculos; apertar de novo na mesma casa
  apaga a marca e devolve o giz.
- **Nível fácil:** 90 s, fantasma lento, 15 gizes.
  **Normal:** 70 s, 12 gizes. **Difícil:** 50 s, fantasma
  rápido, 9 gizes. A cada fuga o fantasma anda um pouco
  mais rápido.
- Deixar o **tempo acabar** custa uma vida. Fugir vale
  **100 + 25 por nível + segundos restantes**.
- **Cota:** 3 fugas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Do original vêm o labirinto de corredores iguais, a vista
  só para a frente (4 casas e os lados), virar à
  esquerda/direita e andar para a frente, a saída em cruz e
  o fantasma que teleporta o jogador ao encostar.
- Recriação declarada desta conversão, no padrão da frente:
  desenho dos três labirintos 12×9, recuar com Z/baixo,
  custo de 15 s no teleporte, aviso de fantasma perto,
  giz para marcar o chão, tempo por labirinto, pontos,
  vidas e cota 3/5.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/ghost-maze.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ghost-maze.wav` / `ghost-maze.cas` | `ghost-maze-basic.wav` / `ghost-maze-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ghost-maze-mono.wav` / `ghost-maze-mono.cas` | `ghost-maze-mono-basic.wav` / `ghost-maze-mono-basic.cas` |
| SG6 em blocos | `ghost-maze-sg6.wav` / `ghost-maze-sg6.cas` | `ghost-maze-sg6-basic.wav` / `ghost-maze-sg6-basic.cas` |

Na CG6, corredor azul, paredes verdes, jogador e saída em
cruz amarelos, fantasma e marcas de giz vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da vista
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ghost-maze` | `$3903` |
| `ghost-maze-basic` | `$3AE1` |
| `ghost-maze-mono` | `$38DF` |
| `ghost-maze-mono-basic` | `$3ABD` |
| `ghost-maze-sg6` | `$38E6` |
| `ghost-maze-sg6-basic` | `$3AC4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição, rumo e desenho do labirinto, marca e apaga giz,
  resolve os 3 labirintos da cota pelo teclado virando e
  andando (replanejando se o fantasma teleportar), deixa o
  tempo esgotar, além de pausa, cota 5, nível difícil,
  fuga pelo joystick 1 e derrota por tempo:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
