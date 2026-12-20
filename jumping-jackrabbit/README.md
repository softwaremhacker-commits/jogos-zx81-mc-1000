# Jumping Jackrabbit — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 295 da frente ZX 81 - MC 1000. Um coelho salta
numa grade 5×5 desenhada na superfície de um cilindro:
as bordas laterais se encontram, mas em cima e embaixo
esperam os coiotes.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Swallow and
the Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Jumping Jackrabbit** (no sumário, “Jumping Jack
  Rabbit”), listagem **ZX81** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982; copyright UK 1981), páginas
  **20–21**;
- o corpo do livro confere a mecânica: o coelho (um espaço
  invertido) começa na casa central de uma grade 5×5
  desenhada por fora de um cilindro, de modo que as bordas
  esquerda e direita se encontram, mas o topo e o fundo
  não; um coiote espera em cima e outro embaixo; o coelho
  salta ao acaso, uma casa por vez, e raramente sobrevive
  a mais de 15 saltos antes de cair para um coiote.

Anti-duplicado: slug `jumping-jackrabbit`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (Pac Rabbit, já convertido,
é outro jogo). A pasta reservada
`the-swallow-and-the-snake/` foi renomeada para
`jumping-jackrabbit/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 cenouras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou direções do joystick 1) faz o coelho
  saltar uma casa. A grade é um **cilindro**: sair pela
  esquerda entra pela direita e vice-versa (**giro, +2
  pontos**); sair por **cima ou por baixo** é cair direto
  no coiote e custa uma vida.
- **Cenouras** surgem na grade: pegá-las vale **50 pontos**
  (+10 por nível acima do fácil). Cenoura esquecida murcha
  em 20 segundos e outra nasce. A cada 4 cenouras o campo
  sobe um nível no placar.
- Os **coiotes patrulham** os barrancos de cima e de baixo,
  tendendo a acompanhar o coelho. Se o coelho ficar na
  fileira da borda alinhado com o coiote, vem o aviso
  **“COIOTE DE OLHO!”** — saia dali antes do bote (2 s no
  fácil, menos nos outros níveis), senão perde uma vida.
- O salto aleatório do original virou o **susto**: a cada
  **12/9/6 segundos** conforme o nível, a orelha treme
  (**“ORELHA TREME!”**) e o coelho salta sozinho para uma
  direção ao acaso — inclusive para fora da grade. Apertar
  **M** (ou fogo) durante o aviso acalma o coelho (**+10**)
  e reinicia a contagem.
- **Cota:** 8 cenouras (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cenouras/cota e vidas; as linhas
  de informação mostram cenouras e campo e a contagem do
  susto (ou o aviso do coiote); os quadros mostram pulos,
  distância até a cenoura, susto e nível.

## Adaptações declaradas

- No original o coelho salta **sozinho, ao acaso**, e o
  programa é uma simulação que termina quando ele cai. Aqui
  o jogador guia o coelho atrás de cenouras (acréscimo do
  padrão da frente para partida jogável), e o salto
  aleatório sobrevive como o **susto periódico com aviso**,
  que pode ser acalmado com M.
- Do original vêm a grade 5×5 cilíndrica com giro lateral,
  a casa central de partida, os coiotes esperando em cima
  e embaixo e a morte ao sair pelo topo ou pelo fundo.
  São acréscimos: cenouras e murcha, patrulha e bote dos
  coiotes, giro pontuado, campo, níveis, cota, vidas,
  pontos e bônus.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/jumping-jackrabbit.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jumping-jackrabbit.wav` / `jumping-jackrabbit.cas` | `jumping-jackrabbit-basic.wav` / `jumping-jackrabbit-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jumping-jackrabbit-mono.wav` / `jumping-jackrabbit-mono.cas` | `jumping-jackrabbit-mono-basic.wav` / `jumping-jackrabbit-mono-basic.cas` |
| SG6 em blocos | `jumping-jackrabbit-sg6.wav` / `jumping-jackrabbit-sg6.cas` | `jumping-jackrabbit-sg6-basic.wav` / `jumping-jackrabbit-sg6-basic.cas` |

Na CG6, céu azul, grama verde com flores vermelhas,
coelho e coiotes amarelos, cenoura vermelha, barrancos
vermelhos e setas de giro amarelas nas laterais. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, o campo vai
em blocos verdes sobre fundo preto, com coelho e coiotes
amarelos, cenoura vermelha e o placar também em blocos
(uma cor por bloco 2×3, limitação do modo).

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
| `jumping-jackrabbit` | `$3C3F` |
| `jumping-jackrabbit-basic` | `$3E1D` |
| `jumping-jackrabbit-mono` | `$3C0D` |
| `jumping-jackrabbit-mono-basic` | `$3DEB` |
| `jumping-jackrabbit-sg6` | `$37F1` |
| `jumping-jackrabbit-sg6-basic` | `$39CF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  coelho/cenoura/coiotes, gira o cilindro, acalma o susto,
  foge do bote e colhe cenouras — fecha a cota de 8 pelo
  teclado e colhe pelo joystick 1, além de queda no coiote,
  susto sem acalmar, pausa, cota 12 e derrota por vidas:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
