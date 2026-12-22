# Machine Language Storage in REM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 621 da frente ZX 81 - MC 1000, fila A.
O truque de guardar código de máquina em linhas REM duplicadas vira quiz: diante de uma pergunta sobre o terminador da linha, os bytes extras, o exemplo dos 500 espaços, a conferência com PEEK, a contagem com POKE, a linha do primeiro REM e a função EDIT, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Akron Men / Apprentice Rat"**. Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um artigo/type-in ZX81 confirmado ainda não convertido:

- **Machine Language Storage in REM**, artigo/type-in ZX81, revista ***SYNC***, **vol. 3, nº 2**, edição de **março/abril de 1983**, **p. 60**;
- o corpo da edição confere: é o método de reservar espaço para código de máquina duplicando linhas REM com a função **EDIT** e fundindo a contagem de bytes da primeira linha; cada linha termina com o byte decimal **118**, tem **6 bytes** extras (2 do número da linha, 2 da contagem, 1 do código do comando e 1 do terminador), o exemplo de **500 espaços** com 5 REMs de 94 caracteres falsos dá só **494**, a conferência é `PEEK` em **16514+N** (deve dar 118), a contagem vai com `POKE` em **16511/16512** e o primeiro REM fica na **linha 1** — não é de Spectrum nem de ZX80.

Anti-duplicado: slug `machine-language-storage-in-rem`, título, variante sem hífen (`machinelanguagestorageinrem`), variante curta (`storage-in-rem`) e fonte revista+edição+página (SYNC, vol. 3, nº 2, março/abril de 1983, p. 60) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas já reservadas nas sequências 621 e 622 do lote — livres. Outros títulos com REM já convertidos (REM Statements, REMLoader, The 'Rem' Token) são programas distintos, de outras fontes e páginas. A pasta reservada `cogitado-akronmen-apprentice-rat/` foi renomeada para `machine-language-storage-in-rem/` imediatamente após a escolha do substituto, e as sequências 621 e 622 foram reconferidas logo após renomear e antes de finalizar — sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre o REM: **TERM?** (a linha termina com o byte decimal 118), **BYTES?** (cada linha tem 6 bytes extras), **EXEMPLO?** (5 REMs de 94 dão 494 espaços), **PEEK?** (conferir em 16514+N), **POKE?** (a contagem vai em 16511 e 16512), **LINHA?** (o primeiro REM fica na linha 1) e **EDIT?** (duplicar a linha é com a função EDIT).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (13/76/255, 4/5/8 bytes, 500/495/470 espaços, +6/+2/X2, 16513/16514/16400, linha 0/10/100, COPY/LIST/SAVE); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo de técnica de programação; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do método, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do artigo (terminador decimal 118; 6 bytes extras por linha; 5 REMs de 94 dando 494 dos 500 espaços; conferência com PEEK em 16514+N; contagem com POKE em 16511/16512; primeiro REM na linha 1; duplicação com EDIT).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/machine-language-storage-in-rem.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `machine-language-storage-in-rem.wav` / `.cas` | `machine-language-storage-in-rem-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `machine-language-storage-in-rem-mono.wav` / `.cas` | `machine-language-storage-in-rem-mono-basic.wav` / `.cas` |
| SG6 em blocos | `machine-language-storage-in-rem-sg6.wav` / `.cas` | `machine-language-storage-in-rem-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `machine-language-storage-in-rem` | `$3535` |
| `machine-language-storage-in-rem-basic` | `$3713` |
| `machine-language-storage-in-rem-mono` | `$3558` |
| `machine-language-storage-in-rem-mono-basic` | `$3736` |
| `machine-language-storage-in-rem-sg6` | `$36D9` |
| `machine-language-storage-in-rem-sg6-basic` | `$38B7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa do método, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
