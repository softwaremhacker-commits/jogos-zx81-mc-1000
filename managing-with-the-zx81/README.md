# Managing with the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 612 da frente ZX 81 - MC 1000, fila A.
A suíte de cinco testes estatísticos para gerentes vira quiz: diante de uma pergunta sobre os testes, o nível de significância, os mínimos de amostra, a razão do estrangeiro e a RAM exigida, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Georgetownmen Apprentice Rat"**. Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Managing with the ZX81**, type-in ZX81 de **C E Coffin** (programa de 1981), revista ***SYNC***, **vol. 3, nº 2**, edição de **março/abril de 1983**, **pp. 18, 20**;
- o corpo da edição confere: é uma suíte de **cinco programas** ligados por um menu inicial, escrita para um **ZX81 com 16K de RAM**, baseada nos testes estatísticos rápidos de **Eric Duckworth** — significância de uma média, diferença entre duas médias, teste de tendência, teste de associação e procura do estrangeiro —, não de Spectrum nem de ZX80. "Significativo" é o evento que só raramente, **uma vez em vinte**, ocorreria por acaso.

Anti-duplicado: slug `managing-with-the-zx81`, título, variante sem hífen (`managingwiththezx81`), variante sem o artigo (`managing-with-zx81`), o nome interno da suíte (`statistical-tests`) e fonte revista+edição+página (SYNC, vol. 3, nº 2, março/abril de 1983, pp. 18, 20) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas já reservadas nas sequências 611 e 612 do lote — livres. O outro programa da mesma edição já convertido é **ZX Maze** (pp. 76 e 78), título e página distintos. A pasta reservada `cogitado-georgetownmen-apprentice-rat/` foi renomeada para `managing-with-the-zx81/` imediatamente após a escolha do substituto, e as sequências 611 e 612 foram reconferidas logo após renomear e antes de finalizar — sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre os testes: **TESTES?** (o menu tem 5 testes), **NIVEL?** (significância é 1 em 20), **MEDIA?** (no teste 1, a diferença tem de ser maior que 2 vezes a raiz da soma), **DOIS?** (no teste 2, mínimo de 5 itens por grupo), **TENDENC?** (no teste 3, tendência pede no mínimo 15 itens), **ESTRAN?** (o estrangeiro tem razão de amplitudes maior que 2) e **RAM?** (o programa pede um ZX81 com 16K de RAM).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (3/4/6 testes, 1 em 5/10/50, 1 raiz/3 raiz/raiz, 3/10/15 por grupo, 5/10/20 de tendência, razão >1/>3/>10, RAM de 1K/8K/32K); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de estatística para gerentes; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas dos testes, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do artigo (5 testes no menu; significância 1 em 20; diferença maior que 2 raiz da soma no teste 1; mínimo de 5 por grupo no teste 2; mínimo de 15 no teste de tendência; razão maior que 2 para o estrangeiro; ZX81 com 16K de RAM).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/managing-with-the-zx81.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `managing-with-the-zx81.wav` / `.cas` | `managing-with-the-zx81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `managing-with-the-zx81-mono.wav` / `.cas` | `managing-with-the-zx81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `managing-with-the-zx81-sg6.wav` / `.cas` | `managing-with-the-zx81-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `managing-with-the-zx81` | `$34BB` |
| `managing-with-the-zx81-basic` | `$3699` |
| `managing-with-the-zx81-mono` | `$34DE` |
| `managing-with-the-zx81-mono-basic` | `$36BC` |
| `managing-with-the-zx81-sg6` | `$365F` |
| `managing-with-the-zx81-sg6-basic` | `$383D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa dos testes, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
