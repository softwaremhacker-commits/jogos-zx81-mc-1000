# The 'SV-Rpt-C' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 525 da frente ZX 81 - MC 1000.
A seção que separa matrizes de strings e numéricas ao fim dos subscritos, dentro de STK-VAR na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o salto ao checar a sintaxe, o que é guardado na pilha, o destino das matrizes de strings, o destino das numéricas com fecha-parênteses, o erro sem ele e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Bananamen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'SV-Rpt-C' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro de **STK-VAR**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, em **1223**, **SV-RPT-C** testa a flag de sintaxe e, checando a sintaxe, salta para **SL-RPT-C** (128B); guarda **HL** (o contador de elementos) na pilha; matriz de strings salta para **SV-ELEMS** (123D, no cartão abreviado SV-ELEM); matriz numérica com o fecha-parênteses salta para **SV-NUMBER** (1233) e, sem ele, cai em **REPORT-3** (1231, subscrito fora da faixa);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-sv-rpt-c-section`, título e fonte livro+ano+parte+seção (SV-RPT-C, início 1223, dentro de STK-VAR) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thesvrptcsection`, `sv-rpt-c`, `svrptc`) e as pastas paralelas da sequência 525 — livres (a única menção no catálogo é o salto para SV-RPT-C dentro da descrição de The 'SV-Close' Section; The 'SV-Arrays' Section, The 'SV-Count' Section e The 'SV-Mult' Section são outras seções; The 'Stk-Var' Subroutine é a subrotina inteira). A pasta reservada `cogitado-bananamen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1223), **SINTAXE?** (checando a sintaxe salta para SL-RPTC), **GUARDA?** (guarda HL, o contador, na pilha), **STRINGS?** (matriz de strings salta para SV-ELEM), **FECHA )?** (matriz numérica fechando salta para 1233), **ERRO?** (sem o fecha-parênteses dá REPORT3) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (120C/1231/1233, SV-DIM/SV-PTR/SLICE, BC/DE/AF, SV-DIM/SLICE/SV-PTR, 1231/1259/123D, REPORTC/REPORT2/REPORT1, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'SV-Rpt-C' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1223, sintaxe salta SL-RPTC, guarda HL, strings salta SV-ELEMS, numérica fechando salta 1233, sem fechar REPORT3, Parte B). No cartão e na ajuda, SV-ELEMS aparece abreviado SV-ELEM e REPORT-3 como REPORT3, para caber no cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-sv-rpt-c-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-sv-rpt-c-section.wav` / `.cas` | `the-sv-rpt-c-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-sv-rpt-c-section-mono.wav` / `.cas` | `the-sv-rpt-c-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-sv-rpt-c-section-sg6.wav` / `.cas` | `the-sv-rpt-c-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-sv-rpt-c-section` | `$34E7` |
| `the-sv-rpt-c-section-basic` | `$36C5` |
| `the-sv-rpt-c-section-mono` | `$350A` |
| `the-sv-rpt-c-section-mono-basic` | `$36E8` |
| `the-sv-rpt-c-section-sg6` | `$368B` |
| `the-sv-rpt-c-section-sg6-basic` | `$3869` |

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
