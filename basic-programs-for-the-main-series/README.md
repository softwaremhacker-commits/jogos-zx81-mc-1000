# BASIC Programs for the Main Series — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 501 da frente ZX 81 - MC 1000.
Os programas BASIC do apêndice da desmontagem da ROM do ZX81 viram quiz: diante de uma pergunta sobre a série principal de Chebyshev, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Wedgemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **BASIC Programs for the Main Series**, **Appendix**, p. **76** da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): programas BASIC que ilustram como os polinômios de Chebyshev produzem as aproximações de **SIN**, **EXP**, **LN** e **ATN**, todos chamando o gerador de séries comum — **BERG** vale **6** no SIN, **8** no EXP, **12** no LN e **12** no ATN; o gerador recebe o valor de entrada em **Z**, devolve o valor de saída em **T** e começa com **M0 = 2*Z**;
- o sumário e o corpo da edição conferem: a Parte B lista "The Appendix — BASIC programs for the main series" na p. 76, após a seção CALCULATOR (p. 49) e antes do índice (p. 82), e o corpo traz os quatro programas de demonstração com o gerador de séries. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `basic-programs-for-the-main-series`, título e fonte livro+ano+parte+página+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`main-series`, `mainseries`) e as pastas paralelas da sequência 501 — livres (distinto dos demais apêndices e das demais seções do Logan já convertidas). A pasta reservada `cogitado-wedgemen-apprentice-rat/` foi renomeada para `basic-programs-for-the-main-series/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **SIN BERG?** (6), **EXP BERG?** (8), **LN BERG?** (12), **ATN BERG?** (12), **ENTRADA?** (Z), **SAIDA?** (T) e **M0 VALE?** (2Z, isto é, 2*Z).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (4/8/12, 6/10/12, 8/10/14, 6/8/10, T/M0/U, Z/M0/M1, Z/2T/Z/2); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de ATN e SAIDA. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção BASIC Programs for the Main Series, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (BERG 6/8/12/12 em SIN/EXP/LN/ATN, entrada em Z, saída em T, M0 = 2*Z). Nos cartões, 2*Z e 2*T aparecem como `2Z` e `2T`, pois o glifo do asterisco não se lê na fonte do jogo.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/basic-programs-for-the-main-series.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `basic-programs-for-the-main-series.wav` / `.cas` | `basic-programs-for-the-main-series-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `basic-programs-for-the-main-series-mono.wav` / `.cas` | `basic-programs-for-the-main-series-mono-basic.wav` / `.cas` |
| SG6 em blocos | `basic-programs-for-the-main-series-sg6.wav` / `.cas` | `basic-programs-for-the-main-series-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `basic-programs-for-the-main-series` | `$3431` |
| `basic-programs-for-the-main-series-basic` | `$360F` |
| `basic-programs-for-the-main-series-mono` | `$3454` |
| `basic-programs-for-the-main-series-mono-basic` | `$3632` |
| `basic-programs-for-the-main-series-sg6` | `$35D5` |
| `basic-programs-for-the-main-series-sg6-basic` | `$37B3` |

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
