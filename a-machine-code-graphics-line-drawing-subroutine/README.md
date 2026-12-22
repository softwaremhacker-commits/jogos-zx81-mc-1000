# A Machine Code Graphics Line-Drawing Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 583 da frente ZX 81 - MC 1000. Seis estrelas no
céu e uma sub-rotina rápida: leve o cursor até a estrela
alvo que pisca e trace a linha entre os dois pontos,
fechando a figura segmento a segmento.

## Origem e troca declarada

O cogitado reservado da sequência era **“Woodlandmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **A Machine Code Graphics Line-Drawing Subroutine**,
  type-in **ZX81/TS1000** de **Daniel Kopyc**;
- revista ***SYNC***, vol. 2, n. 6, **novembro/dezembro
  de 1982**, páginas **41–46**;
- o corpo da edição confere a mecânica: uma sub-rotina
  em código de máquina Z80 que desenha depressa a linha
  entre dois pontos quaisquer, no lugar da sub-rotina
  BASIC lenta do manual do ZX81, chamando a rotina
  PLOT/UNPLOT da ROM de 8K.

Anti-duplicado: slug
`a-machine-code-graphics-line-drawing-subroutine`,
título, variantes com e sem hífen, autor e fonte
revista+edição+páginas foram conferidos nos três
catálogos, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados:
A Keyboard Learning Game (é o Keygame, já convertido),
Renumbering Basic Statements (equivalente ao Renumber
já convertido) e Mousetrap (Mouse Trap já convertido).
A pasta reservada
`cogitado-woodlandmen-apprentice-rat/` foi renomeada
para o slug final só após confirmar que o destino não
existia, e as pastas das sequências 583/584 foram
reconferidas antes de finalizar, sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 figuras),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** move o cursor para esquerda/direita, **A/Z**
  para cima/baixo (no joystick 1, as direções fazem o
  mesmo) e **M** (ou fogo) traça a linha.
- São **6 estrelas** sorteadas a cada figura. O cursor
  começa na primeira e a **estrela alvo pisca**: leve o
  cursor até ela e aperte **M** para traçar o segmento
  entre o ponto anterior e ela, por Bresenham — a
  linha entre dois pontos da sub-rotina original. Cada
  segmento vale **50 pontos mais 5 por célula** da
  linha. Fechar a figura (6 segmentos, voltando à
  primeira estrela) vale **300 pontos mais 2 por
  segundo restante**.
- Apertar **M fora do alvo** é erro (−10 pontos, sem
  ficar negativo). Estourar o limite de erros ou o
  tempo da figura custa uma vida.
- **Nível:** fácil 120 s e 5 erros, normal 90 s e 4
  erros, difícil 60 s e 3 erros por figura.
- **Cota:** 2 figuras (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, figuras/cota e vidas; as
  linhas de informação mostram figura e segmentos
  (`FIG 1 SEG 2/6`) e tempo e erros (`T118 ERRO 1/5`).

## Adaptações declaradas

- A sub-rotina utilitária do original virou jogo: as
  estrelas, a ordem de ligação, o cursor, os erros, o
  tempo e os limites por nível, a cota de 2/3 figuras,
  as vidas, os pontos e os bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vem a ideia central: desenhar depressa a linha entre
  dois pontos, aqui pelo algoritmo de Bresenham sobre
  a grade 20×10.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C
(`src/a-machine-code-graphics-line-drawing-subroutine.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-machine-code-graphics-line-drawing-subroutine.wav` / `.cas` | `a-machine-code-graphics-line-drawing-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-machine-code-graphics-line-drawing-subroutine-mono.wav` / `.cas` | `a-machine-code-graphics-line-drawing-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-machine-code-graphics-line-drawing-subroutine-sg6.wav` / `.cas` | `a-machine-code-graphics-line-drawing-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, céu azul, estrelas e linhas amarelas, alvo e
cursor vermelhos, estrelas ligadas verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e
  IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-machine-code-graphics-line-drawing-subroutine` | `$367D` |
| `a-machine-code-graphics-line-drawing-subroutine-basic` | `$385B` |
| `a-machine-code-graphics-line-drawing-subroutine-mono` | `$3621` |
| `a-machine-code-graphics-line-drawing-subroutine-mono-basic` | `$37FF` |
| `a-machine-code-graphics-line-drawing-subroutine-sg6` | `$35FB` |
| `a-machine-code-graphics-line-drawing-subroutine-sg6-basic` | `$37D9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê cursor e alvo, move o cursor até a estrela que
  pisca e traça os 6 segmentos de cada figura — fecha
  a cota de 2 figuras pelo teclado e uma figura pelo
  joystick 1, além de erro fora do alvo, pausa, cota 3
  e derrota por erros demais:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
