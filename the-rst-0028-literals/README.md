# The RST 0028 Literals — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 499 da frente ZX 81 - MC 1000.
A tabela dos literais da calculadora da ROM do ZX81 vira quiz: diante de uma pergunta sobre os códigos que seguem o RST 0028, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Planemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The RST 0028 Literals**, seção da **Parte A (0000H–0F54H)**, **p. 27**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): os bytes literais que seguem a instrução **RST 0028** são os códigos de operação da linguagem da calculadora de ponto flutuante; o restart em **0028** (FP-CALC) salta para a rotina **CALCULATE** em **199D**, o literal **+34** encerra a sequência (END-CALC em **002B**), **+01** troca os dois valores do topo da pilha, **+02** apaga o topo, **+2D** copia o topo e **+E0** pega o valor de **MEM-0**;
- o sumário e o corpo da edição conferem: o sumário da Parte A lista "The RST 0028 literals" na p. 27, e o corpo traz o restart FP-CALC em 0028 com o salto para CALCULATE em 199D e o END-CALC em 002B acionado pelo byte 34. É material do ZX81/TS1000, não de Spectrum nem de ZX80 (no Spectrum o literal de fim é outro, +38 — usado aqui só como distrator).

Anti-duplicado: slug `the-rst-0028-literals`, título e fonte livro+ano+parte+página+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas paralelas da sequência 499 — livres. A pasta reservada `cogitado-planemen-apprentice-rat/` foi renomeada para `the-rst-0028-literals/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **FIM?** (literal que encerra, +34), **SALTO?** (0028 salta para CALCULATE, 199D), **APAGA?** (+02 apaga o topo), **TROCA?** (+01 troca o topo), **COPIA?** (+2D copia o topo), **MEM0?** (+E0 pega MEM-0) e **PARTE?** (a seção fica na Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (+38/+02/+01, 199C/002B/1D6D, TROCA/COPIA/SOMA, APAGA/COPIA/SOMA, TROCA/APAGA/SOMA, MEM-1/MEM-2/MEM-3, PARTE B/PARTE C/TABELA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de TROCA e MEM0. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The RST 0028 Literals, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (literais após RST 0028, salto para CALCULATE 199D, +34 encerra, +01 troca, +02 apaga, +2D copia, +E0 MEM-0, Parte A p. 27).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-rst-0028-literals.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-rst-0028-literals.wav` / `.cas` | `the-rst-0028-literals-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-rst-0028-literals-mono.wav` / `.cas` | `the-rst-0028-literals-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-rst-0028-literals-sg6.wav` / `.cas` | `the-rst-0028-literals-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-rst-0028-literals` | `$3493` |
| `the-rst-0028-literals-basic` | `$3671` |
| `the-rst-0028-literals-mono` | `$34B6` |
| `the-rst-0028-literals-mono-basic` | `$3694` |
| `the-rst-0028-literals-sg6` | `$3637` |
| `the-rst-0028-literals-sg6-basic` | `$3815` |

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
