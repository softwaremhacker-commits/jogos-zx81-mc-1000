# The 'S-Cont' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 584 da frente ZX 81 - MC 1000.
A continuação da varredura de uma expressão dentro de SCANNING, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre os inícios de S-CONT-2 e S-CONT-3, o que S-CONT-2 busca, com o que S-CONT-3 compara e para onde vai cada caso do parêntese, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Camasmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'S-Cont' Section**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, dentro de **SCANNING**, **S-CONT-2** em **1087** (**RST 0018 GET-CH** busca o caractere atual) e **S-CONT-3** em **1088** compara com **+10**, o **'('**; se não é '(', vai a **S-OPERTR** (1098); se é '(' e o último valor é numérico (bit 6 de FLAGS), vai a **S-LOOP** (10BC); se é '(' e string, chama **SLICING** (1263), avança com NEXT-CH e volta a S-CONT-3. **S-CONT-1** (0FFB) salta para S-CONT-3;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-s-cont-section`, título e fonte livro+ano+parte+seção (S-CONT, S-CONT-2 início 1087, S-CONT-3 início 1088, Parte B) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thescontsection`, `s-cont`, `scont`, `s-cont-1`, `s-cont-2`, `s-cont-3`) e as pastas paralelas das sequências 583 e 584 — livres. A pasta reservada `cogitado-camasmen-apprentice-rat/` foi renomeada para o slug final imediatamente após confirmar que o destino não existia, como reserva contra colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **CONT-2?** (S-CONT-2 começa em 1087), **CONT-3?** (S-CONT-3 começa em 1088), **BUSCA?** (S-CONT-2 busca com GET-CH), **COMPARA?** (S-CONT-3 compara com +10, o '('), **NAO ( ?** (se não é '(', vai a OPERTR), **NUM ( ?** (se é '(' e numérico, vai a S-LOOP) e **STR ( ?** (se é '(' e string, chama SLICING).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1088/0FFB/1098, 1087/1098/10BC, NEXT-CH/FP-CALC/ERROR-1, +11 )/ +76 NL/+00 ESP, S-LOOP/SLICING/S-RND, SLICING/OPERTR/CONT-3, S-LOOP/OPERTR/GET-CH); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'S-Cont' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (S-CONT-2 1087 busca GET-CH, S-CONT-3 1088 compara +10 '(', não '(' vai a S-OPERTR 1098, '(' numérico vai a S-LOOP 10BC, '(' string chama SLICING 1263 e volta a S-CONT-3, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-s-cont-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-s-cont-section.wav` / `.cas` | `the-s-cont-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-s-cont-section-mono.wav` / `.cas` | `the-s-cont-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-s-cont-section-sg6.wav` / `.cas` | `the-s-cont-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-s-cont-section` | `$34A4` |
| `the-s-cont-section-basic` | `$3682` |
| `the-s-cont-section-mono` | `$34C7` |
| `the-s-cont-section-mono-basic` | `$36A5` |
| `the-s-cont-section-sg6` | `$3648` |
| `the-s-cont-section-sg6-basic` | `$3826` |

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
