# The 'S-Syntest' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 522 da frente ZX 81 - MC 1000.
A seção do teste de sintaxe dentro de SCANNING, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, onde está o código da última operação, com o que ele é comparado, a máscara usada, para onde salta se a sintaxe falha, o que é testado e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Cherrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'S-Syntest' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro de **SCANNING**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, em **10D5**, o teste de sintaxe da operação só entra quando **SYNTAX-Z** indica checagem de sintaxe; **LD A,E** pega o código da última operação, **XOR (FLAGS)** e **AND 40** conferem o tipo do último valor contra o exigido pela operação, e se diferem o fluxo salta para **REPORT-C**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-s-syntest-section`, título e fonte livro+ano+parte+seção (S-SYNTEST, início 10D5, dentro de SCANNING) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thesyntestsection`, `s-syntest`, `ssyntest`) e as pastas paralelas da sequência 522 — livres. A pasta reservada `cogitado-cherrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia. (Nota: um primeiro substituto cogitado nesta conversão, The Priority Table, já estava sendo tomado por uma pasta paralela da 522 quando a renomeação foi tentada; a tentativa foi desfeita sem deixar arquivos na pasta alheia e o substituto passou a ser esta seção.)

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 10D5), **CODIGO?** (o código da última operação está em E), **COMPARA?** (XOR com FLAGS), **MASCARA?** (AND 40), **FALHA?** (se a sintaxe falha, salta para REPORTC), **TESTA?** (testa o TIPO do último valor) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (10BC/10DE/10ED, D/B/C, CH-ADD/VARS/STKEND, 3F/80/07, REPORTB/S-NEXT/S-LOOP, VALOR/SINAL/TAMANHO, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'S-Syntest' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 10D5, código em E, XOR FLAGS, máscara AND 40, falha salta para REPORT-C, testa o tipo, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-s-syntest-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-s-syntest-section.wav` / `.cas` | `the-s-syntest-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-s-syntest-section-mono.wav` / `.cas` | `the-s-syntest-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-s-syntest-section-sg6.wav` / `.cas` | `the-s-syntest-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-s-syntest-section` | `$34A5` |
| `the-s-syntest-section-basic` | `$3683` |
| `the-s-syntest-section-mono` | `$34C8` |
| `the-s-syntest-section-mono-basic` | `$36A6` |
| `the-s-syntest-section-sg6` | `$3649` |
| `the-s-syntest-section-sg6-basic` | `$3827` |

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
