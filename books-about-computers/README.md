# Books About Computers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 418 da frente ZX 81 - MC 1000. Na
estante, a lista de livros recomendados sobre
computadores: quem escreveu o guia da Usborne, e
por quem saiu The Computer Book? O jogador escolhe
a resposta certa entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Trolls Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
confirmada ainda não convertida:

- **Books About Computers**, seção de **Usborne
  Guide to Computer and Video Games**, de **Ian
  Graham** (Usborne, **1982**), páginas **46–47**
  (no sumário a seção não tem página própria: fica
  entre “Why Computers Are Good at Games”, p. 46, e
  “Computer Words”, p. 47);
- a seção é a lista de sugestões de leitura sobre
  computadores e programação que fecha o livro.

Anti-duplicado: slug `books-about-computers`,
título e fonte livro+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. A pasta
reservada `cogitado-trolls-apprentice-rat/` foi
renomeada para `books-about-computers/` só após
confirmar que o destino estava livre. Nota: um
primeiro substituto cogitado por este conversor,
`playing-games-with-a-microcomputer`, surgiu como
pasta de outro conversor da mesma sequência e foi
abandonado, conforme a regra.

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
  o guia da Usborne é de `SMITH`, The Computer Book
  saiu pela `BBC`, Illustrating Computers é de
  `DAY`, Introducing Computers, de Condon, é de
  `1981`, The Mighty Micro é de `EVANS`, Challenge
  of the Chip saiu pela `HMSO` e a coautora de
  Computer Spacegames é `TYLER`.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas e distratores entre os
  próprios nomes, editoras e anos da lista; **M**
  (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas perguntas do ano de Condon e da coautora de
  Computer Spacegames. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma lista explicativa de leitura;
  virou partida solo curta: quiz de 4 cartões sobre
  o tema, 7 perguntas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o tema — os
  livros sobre computadores — e o espírito de
  estante de recomendações.
- As perguntas foram abreviadas para caber no
  quadro e nos cartões (`SMITH`, `BBC`, `DAY`,
  `1981`, `EVANS`, `HMSO`, `TYLER`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/books-about-computers.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `books-about-computers.wav` / `.cas` | `books-about-computers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `books-about-computers-mono.wav` / `.cas` | `books-about-computers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `books-about-computers-sg6.wav` / `.cas` | `books-about-computers-sg6-basic.wav` / `.cas` |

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
| `books-about-computers` | `$2FA3` |
| `books-about-computers-basic` | `$3181` |
| `books-about-computers-mono` | `$2FC6` |
| `books-about-computers-mono-basic` | `$31A4` |
| `books-about-computers-sg6` | `$3147` |
| `books-about-computers-sg6-basic` | `$3325` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê pergunta e cartões, confere que o cartão
  certo é a resposta da lista, move o cursor 2×2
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
