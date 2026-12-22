# The 'SV-Ptr' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 594 da frente ZX 81 - MC 1000.
O trecho da rotina STK-VAR da ROM do ZX81 que passa o
ponteiro da variável para DE vira quiz: diante de uma
pergunta sobre o endereço de início, a instrução
executada, para onde ela salta, o que vem depois, para
onde vai o ponteiro, a quais matrizes serve e em que
parte do livro a seção fica, escolhe-se, entre quatro
cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Idahofallsmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **The 'SV-Ptr' Section**, rótulo **SV-PTR** em
  **11D1**, na rotina **STK-VAR (11A7)**, **Parte B
  (0F55H–1DFFH)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan**
  e **Frank O'Hara** (Melbourne House, **1982**): no corpo
  da edição, para matrizes de números e de textos o
  ponteiro da variável é transferido para DE antes de o
  índice ser avaliado; SV-PTR é `EX DE,HL` seguido de
  `JR 11F8,SV-COUNT`;
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-sv-ptr-section`, título e
fonte livro+ano+parte+seção (SV-PTR, início 11D1,
Parte B, rotina STK-VAR) foram conferidos nos
3 catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`sv-ptr`, `svptr`, `the-sv-ptr` — nenhuma ocorrência
como título/slug; SV-PTR só é citado dentro da entrada
da seção vizinha SV-Arrays, já convertida) e as pastas
paralelas das sequências 593 e 594 — livres. A pasta
reservada `cogitado-idahofallsmen-apprentice-rat/` foi
renomeada para o slug final logo ao decidir o
substituto, como reserva imediata, e as pastas de
`sequencia-593/` e `sequencia-594/` foram reconferidas
antes de finalizar, sem slug igual de outro conversor.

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
  tiradas da seção: **INICIO?** (começa em 11D1),
  **EXECUTA?** (executa `EX DE,HL`), **SALTA P/?** (salta
  para SV-COUNT), **DEPOIS?** (vem `JR 11F8`),
  **PONTEIRO?** (o ponteiro vai para DE), **MATRIZES?**
  (serve às duas, número e texto, cartão `AMBAS`) e
  **LIVRO?** (Parte B, cartão `PT-B`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (11A7/11BF/11F8, PUSH HL/INC HL/DEC B,
  SV-ARRAYS/SV-CLOSE/SV-ELEMS, JR 11BF/JR 1231/JR 1259,
  HL/BC/AF, NUMERO/TEXTO/NENHUMA, Parte A/apêndice/índice);
  **M** (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas DEPOIS e
  MATRIZES). **Cota:** 6 acertos (padrão) ou 10. São 3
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
  as 7 perguntas da seção The 'SV-Ptr' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 11D1, `EX DE,HL`, salto para SV-COUNT,
  `JR 11F8` depois, ponteiro em DE, matrizes de número e
  de texto, Parte B do livro). Os cartões abreviam
  Parte A/B, para caberem na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-sv-ptr-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-sv-ptr-section.wav` / `.cas` | `the-sv-ptr-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-sv-ptr-section-mono.wav` / `.cas` | `the-sv-ptr-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-sv-ptr-section-sg6.wav` / `.cas` | `the-sv-ptr-section-sg6-basic.wav` / `.cas` |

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
| `the-sv-ptr-section` | `$3521` |
| `the-sv-ptr-section-basic` | `$36FF` |
| `the-sv-ptr-section-mono` | `$3544` |
| `the-sv-ptr-section-mono-basic` | `$3722` |
| `the-sv-ptr-section-sg6` | `$36C5` |
| `the-sv-ptr-section-sg6-basic` | `$38A3` |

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
