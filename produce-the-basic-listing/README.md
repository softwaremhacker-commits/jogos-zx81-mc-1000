# Produce the BASIC Listing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 497 da frente ZX 81 - MC 1000.
A seção da listagem BASIC da ROM do ZX81 vira quiz: diante de uma pergunta sobre como a parte superior da tela é produzida, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Drillmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Produce the BASIC Listing**, seção da **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): a rotina **UPPER** começa em **0419**, chama primeiro a **CLS (0A2A)** e lista o programa BASIC a partir de **S-TOP**, depois de comparar **E-PPC** com S-TOP e achar a linha com **LINE-ADDR (09D8)**, chamando **LIST-PROG (073E)**; a tecla cursor para baixo entra em **DOWN-KEY (0454)** e refaz a parte superior da tela;
- o sumário e o corpo da edição conferem: a Parte A lista "PRODUCE THE BASIC LISTING" depois da rotina de inicialização e antes de "COPY THE EDIT-LINE", e o corpo traz UPPER em 0419, a chamada da CLS, a listagem desde S-TOP e a entrada DOWN-KEY em 0454. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `produce-the-basic-listing`, título e fonte livro+ano+parte+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas paralelas da sequência 497 — livres (distinto de `the-list-command-routine` e das demais seções do Logan já convertidas). Candidato abandonado por colisão: Report-1 — pasta com a mesma seção (`report-1-next-without-for/`) surgiu em paralelo na sequência 497, então o substituto foi trocado por esta seção. A pasta reservada `cogitado-drillmen-apprentice-rat/` foi renomeada para `produce-the-basic-listing/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (UPPER em 0419), **CHAMA?** (chama primeiro a CLS), **DESDE?** (lista o BASIC desde S-TOP), **COMPARA?** (compara S-TOP com E-PPC), **LISTA?** (chama LIST-PROG em 073E), **TECLA?** (cursor para baixo em 0454) e **PARTE?** (a seção fica na Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (03E5/046F/0472, COPY/SCROLL/PRINT, E-PPC/D-FILE/VARS, CH-ADD/RAMTOP/SEED, 072C/09D8/0A2A, 059F/0576/057F, PARTE B/PARTE C/TABELA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de COMPARA e TECLA. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção Produce the BASIC Listing, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (UPPER 0419, chamada da CLS 0A2A, listagem desde S-TOP, comparação com E-PPC, LIST-PROG 073E, DOWN-KEY 0454, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/produce-the-basic-listing.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `produce-the-basic-listing.wav` / `.cas` | `produce-the-basic-listing-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `produce-the-basic-listing-mono.wav` / `.cas` | `produce-the-basic-listing-mono-basic.wav` / `.cas` |
| SG6 em blocos | `produce-the-basic-listing-sg6.wav` / `.cas` | `produce-the-basic-listing-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `produce-the-basic-listing` | `$34D4` |
| `produce-the-basic-listing-basic` | `$36B2` |
| `produce-the-basic-listing-mono` | `$34F7` |
| `produce-the-basic-listing-mono-basic` | `$36D5` |
| `produce-the-basic-listing-sg6` | `$3678` |
| `produce-the-basic-listing-sg6-basic` | `$3856` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da seção, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
