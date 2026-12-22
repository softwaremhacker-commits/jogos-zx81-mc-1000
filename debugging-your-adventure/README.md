# Debugging Your Adventure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 420 da frente ZX 81 - MC 1000. No quadro,
a pergunta de quem depura a aventura: o erro se
tira do jogo testando, achando a linha e usando o
PRINT. O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Griffins Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica. Pela
regra de troca da frente, ele foi substituído por
uma seção confirmada ainda não convertida:

- **Debugging Your Adventure**, seção de **Write
  Your Own Adventure Programs for Your
  Microcomputer**, de **Jenny Tyler e Les Howarth**
  (Usborne, **1983**), página **32**;
- o sumário da edição confere título e página;
- o livro traz a versão ZX81 de *Haunted House*
  (pp. 39–45, de Chris Oxlade), já convertida na
  sequência 104 — por isso o substituto é a seção,
  não o jogo do livro.

Anti-duplicado: slug `debugging-your-adventure`,
título e fonte livro+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres. A pasta reservada
`cogitado-griffins-apprentice-rat/` foi renomeada
para `debugging-your-adventure/` só após confirmar
que o destino estava livre.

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
- Cada rodada gira por uma das **7 perguntas**, em
  ciclo, com o enunciado no quadro (linhas 10–40):
  debugging é tirar o `ERRO`; para achar o erro
  faz-se o `TESTE`; o erro mora numa `LINHA` do
  BASIC; o comando que mostra valor na tela é o
  `PRINT`; depois do conserto é para `JOGAR`;
  debug é tirar o `BUG`; e a aventura sem erro
  vale `OURO`.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e
  mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas perguntas de jogar e do valor. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é a seção que ensina a depurar a
  aventura; virou partida solo curta: quiz de 4
  cartões sobre o tema, 7 perguntas girando,
  distratores, níveis, tempo, vidas, cota, pontos
  e bônus são acréscimos do padrão da frente. Do
  original vêm o tema — tirar os erros da aventura
  — e o espírito de quadro de aula.
- As perguntas foram abreviadas para caber no
  quadro e nos cartões (`ERRO`, `TESTE`, `LINHA`,
  `PRINT`, `JOGAR`, `BUG`, `OURO`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/debugging-your-adventure.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `debugging-your-adventure.wav` / `debugging-your-adventure.cas` | `debugging-your-adventure-basic.wav` / `debugging-your-adventure-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `debugging-your-adventure-mono.wav` / `debugging-your-adventure-mono.cas` | `debugging-your-adventure-mono-basic.wav` / `debugging-your-adventure-mono-basic.cas` |
| SG6 em blocos | `debugging-your-adventure-sg6.wav` / `debugging-your-adventure-sg6.cas` | `debugging-your-adventure-sg6-basic.wav` / `debugging-your-adventure-sg6-basic.cas` |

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
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `debugging-your-adventure` | `$2FAF` |
| `debugging-your-adventure-basic` | `$318D` |
| `debugging-your-adventure-mono` | `$2FD2` |
| `debugging-your-adventure-mono-basic` | `$31B0` |
| `debugging-your-adventure-sg6` | `$3153` |
| `debugging-your-adventure-sg6-basic` | `$3331` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê pergunta e cartões, confere que o cartão
  certo é a resposta do tema, move o cursor 2×2
  nos quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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
