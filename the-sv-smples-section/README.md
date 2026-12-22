# The 'SV-Smples' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 595 da frente ZX 81 - MC 1000.
O trecho da rotina STK-VAR da ROM do ZX81 que trata a
string simples vira quiz: diante de uma pergunta sobre o
endereço de início, a marca da string simples, para onde
vai o comprimento, para onde vai o ponteiro, que chamada
empilha os parâmetros, para onde salta depois e em que
parte do livro a seção fica, escolhe-se, entre quatro
cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Twinfallsmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **The 'SV-Smples' Section**, rótulo **SV-SMPLES** em
  **11B2**, na rotina **STK-VAR (11A7)**, **Parte B
  (0F55H–1DFFH)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan**
  e **Frank O'Hara** (Melbourne House, **1982**): no corpo
  da edição, a string simples (e a matriz de strings de
  uma dimensão, tratada como simples) é marcada com
  `INC A`, o comprimento é recolhido em BC (baixo em C,
  alto em B), o ponteiro de início passa para DE, os
  parâmetros vão à pilha com `CALL 12C3,STK-STORE`,
  busca-se o caractere atual e salta-se para
  `SV-SLICE?` em 125A, para ver se há fatia;
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-sv-smples-section`, título e
fonte livro+ano+parte+seção (SV-SMPLES, início 11B2,
Parte B, rotina STK-VAR) foram conferidos nos
3 catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`sv-smples`, `svsmples`, `the-sv-smples`, `sv-simple` —
nenhuma ocorrência como título/slug; SV-SMPLES/11B2 só
são citados dentro da entrada da seção vizinha
SV-Arrays, já convertida) e as pastas paralelas das
sequências 595 e 596 — livres. A pasta reservada
`cogitado-twinfallsmen-apprentice-rat/` foi renomeada
para o slug final logo ao decidir o substituto, como
reserva imediata, e as pastas de `sequencia-595/` e
`sequencia-596/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  com as 7 perguntas e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo,
  tiradas da seção: **INICIO?** (começa em 11B2),
  **MARCA?** (marca com `INC A`), **COMPRIM.?** (o
  comprimento vai para BC), **PONTEIRO?** (o ponteiro vai
  para DE), **CHAMA?** (chama `CALL 12C3`), **SALTA P/?**
  (salta para SV-SLICE) e **LIVRO?** (Parte B, cartão
  `PT-B`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (11A7/11BF/11D1, INC HL/DEC B/PUSH HL, HL/DE/AF,
  HL/BC/AF, 11F8/1231/125A, SV-COUNT/SV-CLOSE/SV-ARRAYS,
  Parte A/apêndice/índice); **M** (ou fogo) confirma. Erro
  ou tempo esgotado custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas PONTEIRO
  e SALTA). **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T17 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem
  da ROM; virou partida solo curta: quiz de 4 cartões sobre
  as 7 perguntas da seção The 'SV-Smples' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 11B2, `INC A`, comprimento em BC,
  ponteiro em DE, `CALL 12C3`, salto para SV-SLICE, Parte B
  do livro). Os cartões abreviam Parte A/B, para caberem na
  tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-sv-smples-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-sv-smples-section.wav` / `.cas` | `the-sv-smples-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-sv-smples-section-mono.wav` / `.cas` | `the-sv-smples-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-sv-smples-section-sg6.wav` / `.cas` | `the-sv-smples-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-sv-smples-section` | `$34F1` |
| `the-sv-smples-section-basic` | `$36CF` |
| `the-sv-smples-section-mono` | `$3514` |
| `the-sv-smples-section-mono-basic` | `$36F2` |
| `the-sv-smples-section-sg6` | `$3695` |
| `the-sv-smples-section-sg6-basic` | `$3873` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa da seção,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
