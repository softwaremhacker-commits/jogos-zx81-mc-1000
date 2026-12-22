# Summary of BASIC — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 408 da frente ZX 81 - MC 1000. No quadro,
uma listagem curta com um comando faltando: mostrar,
ler, saltar, repetir, sub-rotina, limpar ou sorte?
O jogador escolhe o comando certo entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Merchants Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
ZX81 confirmada ainda não convertida:

- **Summary of BASIC**, seção de **Computer
  Spacegames**, de **Daniel Isaaman e Jenny Tyler**
  (Usborne, **1982**), página **40** (o sumário da
  edição confere título e página; a seção vai até a
  página 45, antes de *Conversion chart*, p. 46);
- o livro traz as listagens principais para o ZX81
  (muitas cabendo em 1K) e a seção resume os
  comandos do BASIC para consulta rápida.

Anti-duplicado: slug `summary-of-basic`, título e
fonte livro+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres (outros programas do mesmo
livro já convertidos são programas distintos, de
outras páginas). As irmãs da 408 (cogitados The
Bankers Apprentice, The Pedlars Apprentice e The
Beggars Apprentice and the Rat) reivindicam em
paralelo — *Conversion chart* e *Puzzle Answers*
já reivindicados por elas —, sem colisão com este
substituto. A pasta reservada
`cogitado-merchants-apprentice-rat/` foi renomeada
para `summary-of-basic/` só após confirmar que o
destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 tarefas**, em
  ciclo, com a listagem curta no quadro (linhas
  10–40) e o comando que falta: **mostrar**
  (`PRINT`), **ler dado** (`INPUT`), **saltar**
  (`GOTO`), **repetir** (`FOR`), **sub-rotina**
  (`GOSUB`), **limpar** (`CLS`) e **sorte** (`RND`).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os comandos embaralhados e distratores comuns
  (`GOTO`, `REM`, `CLS`, `PRINT`); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e
  mostra o comando certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas tarefas sub-rotina e sorte. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma seção de consulta que resume os
  comandos do BASIC; virou partida solo curta: quiz
  de 4 cartões sobre o comando certo para cada
  tarefa, 7 tarefas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o tema — o
  resumo dos comandos — e o espírito de quadro de
  aula.
- Os comandos foram abreviados para caber nos
  cartões quando preciso (`GOSUB`, `RND`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/summary-of-basic.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `summary-of-basic.wav` / `.cas` | `summary-of-basic-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `summary-of-basic-mono.wav` / `.cas` | `summary-of-basic-mono-basic.wav` / `.cas` |
| SG6 em blocos | `summary-of-basic-sg6.wav` / `.cas` | `summary-of-basic-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (listagem, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `summary-of-basic` | `$2FAD` |
| `summary-of-basic-basic` | `$318B` |
| `summary-of-basic-mono` | `$2FD0` |
| `summary-of-basic-mono-basic` | `$31AE` |
| `summary-of-basic-sg6` | `$3151` |
| `summary-of-basic-sg6-basic` | `$332F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tarefa e cartões, confere que o cartão
  certo é o comando da tarefa, move o cursor 2×2
  nos quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
