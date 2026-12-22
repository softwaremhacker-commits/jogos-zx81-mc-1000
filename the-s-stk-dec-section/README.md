# The 'S-Stk-Dec' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 568 da frente ZX 81 - MC 1000.
O ponto da varredura de expressões em que um número decimal já gravado na linha é copiado para a pilha da calculadora, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço, o marcador do número, a rotina que o move e o destino na pilha, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Halfwaymen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'S-Stk-Dec' Section**, na **Parte B (0F55H–1DFFH)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, dentro de **SCANNING**, **S-STK-DEC** em **106F** é o caminho de execução de **S-DECIMAL (1047)** — avança com **NEXT-CH** até achar o marcador de número **7E**, copia o número com **MOVE-FP (19F6)** para o topo **STKEND** e deixa **CH-ADD** apontando adiante (**HL**);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-s-stk-dec-section`, título e fonte livro+ano+parte+seção (S-STK-DEC, início 106F) foram conferidos no catálogo, nos catálogos das faixas B e C, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thes-stk-decsection`, `s-stk-dec-section`, `the-sstkdec-section`, `s-stk-dec`, `sstkdec`) e as pastas paralelas da sequência 568 — livres (as seções vizinhas S-ALPHNUM, S-QUOTE, S-STRING, S-FUNCT, S-LET-NUM, S-DECIMAL e S-NUMERIC já convertidas são outros jogos, com outros endereços; os demais títulos `stk-*` do catálogo são outras rotinas). A pasta reservada `cogitado-halfwaymen-apprentice-rat/` foi renomeada para `the-s-stk-dec-section/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 106F), **MARCA?** (procura o marcador 7E), **MOVE?** (move com MOVE-FP), **DESTINO?** (o destino é STKEND), **CH-ADD?** (CH-ADD recebe HL), **ORIGEM?** (vem de S-DECIMAL) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1047/1025/1083, 76/1B/0B, STK-VAR/DECODE/RESERVE, CH-ADD/FLAGS/SEED, DE/BC/SP, FUNCT/QUOTE/STRING, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de DESTINO e ORIGEM. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'S-Stk-Dec' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 106F, marcador 7E, MOVE-FP 19F6, destino STKEND, CH-ADD recebe HL, origem S-DECIMAL 1047, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-s-stk-dec-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-s-stk-dec-section.wav` / `.cas` | `the-s-stk-dec-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-s-stk-dec-section-mono.wav` / `.cas` | `the-s-stk-dec-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-s-stk-dec-section-sg6.wav` / `.cas` | `the-s-stk-dec-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-s-stk-dec-section` | `$349E` |
| `the-s-stk-dec-section-basic` | `$367C` |
| `the-s-stk-dec-section-mono` | `$34C1` |
| `the-s-stk-dec-section-mono-basic` | `$369F` |
| `the-s-stk-dec-section-sg6` | `$3642` |
| `the-s-stk-dec-section-sg6-basic` | `$3820` |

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
