# The Sinclair Grade Book — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 620 da frente ZX 81 - MC 1000, fila A.
A caderneta eletrônica de notas do professor vira quiz: diante de uma pergunta sobre o menu, os limites da turma, das notas e do nome, o aluno "possível", o arredondamento do percentual e a ordem da distribuição, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Ovid Men / Apprentice Rat"**. Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **The Sinclair Grade Book**, type-in ZX81/TS1000 de **Jim Brown**, revista ***SYNC***, **vol. 3, nº 2**, edição de **março/abril de 1983**, **pp. 36, 38-39**;
- o corpo da edição confere: é uma **caderneta eletrônica de notas** para o Sinclair, com menu de **7 opções** (nova turma, novo aluno, nova nota, listar todos, listar um aluno, distribuição e sair/salvar), espaço para **40 alunos** por turma, **20 notas** por aluno e nome de até **15 letras**; o total "possível" fica guardado como o **aluno número 1**, o percentual é arredondado somando **0,5** antes do inteiro e a distribuição ordena as notas da **maior para a menor** — não é de Spectrum nem de ZX80.

Anti-duplicado: slug `the-sinclair-grade-book`, título, variante sem hífen (`thesinclairgradebook`), variante sem o artigo (`sinclair-grade-book`), variante sem espaço (`gradebook`) e fonte revista+edição+página (SYNC, vol. 3, nº 2, março/abril de 1983, pp. 36, 38-39) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas já reservadas nas sequências 619 e 620 do lote — livres. O outro programa da mesma edição já convertido é **Managing with the ZX81** (pp. 18, 20), título e página distintos. A pasta reservada `cogitado-ovidmen-apprentice-rat/` foi renomeada para `the-sinclair-grade-book/` imediatamente após a escolha do substituto, e as sequências 619 e 620 foram reconferidas logo após renomear e antes de finalizar — sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre a caderneta: **MENU?** (o menu tem 7 opções), **ALUNOS?** (a turma tem até 40 alunos), **NOTAS?** (até 20 notas por aluno), **NOME?** (o nome tem até 15 letras), **POSSIV?** (o "possível" é o aluno número 1), **PERCENT?** (o percentual arredonda somando +0.5) e **ORDEM?** (a distribuição ordena em ordem decrescente, DESC).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (5/6/8 opções, 30/35/50 alunos, 10/15/25 notas, 10/20/25 letras, aluno 0/2/40, +1/+0.1/+5, CRESC/NOME/NUMERO); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de caderneta de notas para professores; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da caderneta, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do artigo (menu de 7 opções; 40 alunos por turma; 20 notas por aluno; nome de até 15 letras; "possível" como aluno número 1; percentual arredondado com +0,5; distribuição da maior para a menor nota).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-sinclair-grade-book.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-sinclair-grade-book.wav` / `.cas` | `the-sinclair-grade-book-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-sinclair-grade-book-mono.wav` / `.cas` | `the-sinclair-grade-book-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-sinclair-grade-book-sg6.wav` / `.cas` | `the-sinclair-grade-book-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-sinclair-grade-book` | `$34C6` |
| `the-sinclair-grade-book-basic` | `$36A4` |
| `the-sinclair-grade-book-mono` | `$34E9` |
| `the-sinclair-grade-book-mono-basic` | `$36C7` |
| `the-sinclair-grade-book-sg6` | `$366A` |
| `the-sinclair-grade-book-sg6-basic` | `$3848` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da caderneta, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
