# The 'FIND-ADDR' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 573 da frente ZX 81 - MC 1000.
O rótulo que acha o endereço da célula do PLOT/UNPLOT na desmontagem da ROM do ZX81 vira quiz: diante de uma pergunta sobre o endereço, o comando a que serve, o que vem antes, o que faz no rótulo, o que chama depois e por onde se chega a ele, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Buttefallsmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'FIND-ADDR' Section**, o rótulo **FIND-ADDR** em **0BCA**, na **Parte A (0000H–0F54H)**, p. 19, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, FIND-ADDR fica nas rotinas de comando **PLOT e UNPLOT** (0BAF); antes do rótulo vem **RLCA** (em COLUMNS, 0BC5), no rótulo faz **PUSH AF** e depois chama **PRINT-AT** (08F5), chegando-se por **JR NC** quando a coluna é par;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-find-addr-section`, título e fonte livro+ano+parte+seção (FIND-ADDR, início 0BCA) foram conferidos no catálogo, nos catálogos das faixas B e C, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thefind-addrsection`, `find-addr-section`, `find-addr`, `findaddr`) e as pastas paralelas das sequências 573/574 — livres (as seções vizinhas PLOT/UNPLOT, COLUMNS, SQ-SAVED e TABLE-PTR não foram convertidas como este rótulo; `the-plot-and-unplot-command-routines` já convertida é outro jogo, de outra seção). A pasta reservada `cogitado-buttefallsmen-apprentice-rat/` foi renomeada para `the-find-addr-section/` logo ao decidir o substituto, só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 0BCA), **SERVE?** (serve ao comando PLOT), **ANTES?** (antes vem RLCA), **ACAO?** (no rótulo faz PUSH AF), **CHAMA?** (depois chama PRINT-AT), **VEM DE?** (chega por JR NC) e **PARTE?** (a seção é da Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0BAF/0BC5/0BD9, SCROLL/COPY/LIST, SRA C/SRA B/LD A,04, POP AF/LD B,A/XOR 8F, LOC-ADDR/ONE-SPACE/STK-TO-BC, JR C/JP M/CALL, B/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de ACAO e VEM DE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'FIND-ADDR' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 0BCA, serve ao PLOT/UNPLOT 0BAF, RLCA antes, PUSH AF no rótulo, PRINT-AT 08F5 depois, chegada por JR NC, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-find-addr-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-find-addr-section.wav` / `.cas` | `the-find-addr-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-find-addr-section-mono.wav` / `.cas` | `the-find-addr-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-find-addr-section-sg6.wav` / `.cas` | `the-find-addr-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-find-addr-section` | `$34C1` |
| `the-find-addr-section-basic` | `$369F` |
| `the-find-addr-section-mono` | `$34E4` |
| `the-find-addr-section-mono-basic` | `$36C2` |
| `the-find-addr-section-sg6` | `$3665` |
| `the-find-addr-section-sg6-basic` | `$3843` |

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
