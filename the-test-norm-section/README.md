# The 'Test-Norm' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 540 da frente ZX 81 - MC 1000.
A seção TEST-NORM da ROM do ZX81 vira quiz: diante de uma pergunta sobre o início da seção, o salto sem carry, os rótulos NEAR-ZERO, ZERO-RSLT e SKIP-ZERO, os deslocamentos da normalização e o underflow, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Brookingsmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por uma seção ZX81 confirmada ainda não convertida:

- **The 'Test-Norm' Section**, seção **TEST-NORM** (início **1828**) de ***The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly***, de **Ian Logan e Frank O'Hara** (Melbourne House, **1982**), **Parte B** (0F55H-1DFFH), **p. 43**;
- o corpo da edição confere: é a normalização comum a todas as rotinas aritméticas da ROM do ZX81/TS1000, após a multiplicação/divisão — sem carry salta a NORMALIZE (183F); com carry testa o expoente e trata near-zero/underflow (NEAR-ZERO 182C carrega A com +80, ZERO-RSLT 1830 faz XOR A, SKIP-ZERO 1831 chama ZEROS-4/5 em 1738); NORMALIZE desloca até 32 vezes (B = +20) e o underflow dá zero ou 2^-128. Não é Spectrum nem ZX80.

Anti-duplicado: slug `the-test-norm-section`, título e fonte+edição+página/seção (Logan e O'Hara, Melbourne House, 1982, Parte B, p. 43, seção TEST-NORM, início 1828) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes test-norm/test norm e as pastas paralelas da sequência 540 — livres. TEST-NORM só aparece citado no corpo de outras seções já convertidas (Addition e End-Compl), nunca como título/slug. A pasta reservada `cogitado-brookingsmen-apprentice-rat/` foi renomeada para `the-test-norm-section/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre a seção: **INICIO?** (TEST-NORM começa em 1828), **CARRY?** (sem carry salta para 183F, NORMALIZE), **NEAR-Z?** (NEAR-ZERO carrega A com +80), **ZERO-R?** (ZERO-RSLT executa XOR A), **SKIP-Z?** (SKIP-ZERO chama ZEROS-4/5), **DESLOCA?** (NORMALIZE desloca até 32 vezes) e **UNDERF?** (underflow dá zero ou 2^-128).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (182C/1830/183F, 182C/1831/1868, +00/+20/+FF, AND A/OR A/CPL, 2/3, 1/2 e 6/7, 8/16/64 vezes, 2^-127/2^127/2^-64); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma seção da ROM dissecada em livro; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os da seção (início 1828; sem carry salta a NORMALIZE 183F; NEAR-ZERO 182C carrega A com +80; ZERO-RSLT 1830 faz XOR A; SKIP-ZERO 1831 chama ZEROS-4/5 em 1738; NORMALIZE desloca até 32 vezes, B = +20; underflow dá zero ou 2^-128).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-test-norm-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-test-norm-section.wav` / `.cas` | `the-test-norm-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-test-norm-section-mono.wav` / `.cas` | `the-test-norm-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-test-norm-section-sg6.wav` / `.cas` | `the-test-norm-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-test-norm-section` | `$3520` |
| `the-test-norm-section-basic` | `$36FE` |
| `the-test-norm-section-mono` | `$3543` |
| `the-test-norm-section-mono-basic` | `$3721` |
| `the-test-norm-section-sg6` | `$36C4` |
| `the-test-norm-section-sg6-basic` | `$38A2` |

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
