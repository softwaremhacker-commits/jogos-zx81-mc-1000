# The 'Near-Zero' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 536 da frente ZX 81 - MC 1000.
A seção NEAR-ZERO da normalização comum das rotinas aritméticas, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o valor carregado, para onde salta, o caso que produz, o que chama, o expoente final e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"McKenzymen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Near-Zero' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro da normalização comum que fecha as rotinas aritméticas, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **TEST-NORM** em **1828** salta para NORMALIZE sem carry e, com carry, trata underflow ou near underflow; **NEAR-ZERO** em **182C** faz **LD A,+80** e **JR Z,SKIP-ZERO** (1831) quando o expoente era zero, produzindo **2^-128** se o número for normal — senão **ZERO-RSLT** (1830) produz zero; chama **ZEROS-4/5** em **1738** e o expoente final fica **0 ou 1** (zero ou 2^-128);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-near-zero-section`, título e fonte livro+ano+parte+seção (NEAR-ZERO, início 182C, Parte B) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`near-zero`, `nearzero`, `near zero`, `182C` — nenhuma menção a título convertido) e as pastas paralelas da sequência 536 — livres. A pasta reservada `cogitado-mckenzymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 182C), **CARGA?** (LD A carrega +80), **SALTA?** (JR Z salta para SKIP-ZERO), **RESULT?** (o caso do expoente zero produz 2^-128), **CHAMA?** (chama ZEROS-4/5 em 1738), **EXPOEN?** (o expoente final fica 0 ou 1) e **PARTE?** (Parte B do livro).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1828/1830/183F, +00/+FF/+81, ZERORSL/OFLOWCL/NORMALZ, ZERO/2^127/2^-129, 1741/1828/183F, +80/+FF/128, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Near-Zero' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 182C, LD A,+80, JR Z para SKIP-ZERO, caso 2^-128, chamada a ZEROS-4/5 em 1738, expoente final 0 ou 1, Parte B). Nos cartões, SKIP-ZERO, ZERO-RSLT, OFLOW-CLR e NORMALIZE aparecem como SKIPZRO, ZERORSL, OFLOWCL e NORMALZ por largura do cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-near-zero-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-near-zero-section.wav` / `.cas` | `the-near-zero-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-near-zero-section-mono.wav` / `.cas` | `the-near-zero-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-near-zero-section-sg6.wav` / `.cas` | `the-near-zero-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-near-zero-section` | `$3490` |
| `the-near-zero-section-basic` | `$366E` |
| `the-near-zero-section-mono` | `$34B3` |
| `the-near-zero-section-mono-basic` | `$3691` |
| `the-near-zero-section-sg6` | `$3634` |
| `the-near-zero-section-sg6-basic` | `$3812` |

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
