# The 'Zplus' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 539 da frente ZX 81 - MC 1000.
O trecho ZPLUS da redução de argumento de SIN/COS na ROM do ZX81 vira quiz: diante de uma pergunta sobre o endereço de início, dentro de que rotina ele fica, quando se chega a ele, o primeiro passo, a conta que forma, de quem testa o sinal e o que vale V se 4Y é negativo, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Elkmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Zplus' Section** (rótulo **ZPLUS** em **1D35**, dentro de **REDUCE ARGUMENT** — `get-argt.`, offset 35, início 1D18), na **Parte B (0F55H–1DFFH)**, **p. 70**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, com **Z = ABS(4Y) − 1**, o salto verdadeiro (`+00` jump-true) com Z positivo cai em **ZPLUS 1D35**; empilha-se `stk-one` (`+A1`), subtrai-se e forma-se **Z − 1**, `exchange` (`+01`) põe 4Y no topo e `less-0` (`+32`) testa o sinal de 4Y; se 4Y é negativo, salta-se a **YNEG 1D3C** e **V = Z − 1** (caso iii), senão `negate` (`+16`) dá **V = 1 − Z** (caso ii); fecha com `end-calc` (`+34`) em YNEG;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-zplus-section`, título e fonte livro+ano+parte+página/seção (Zplus, início 1D35, trecho de REDUCE ARGUMENT/get-argt., Parte B, p. 70) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`zplus`, `z-plus` — nenhuma ocorrência como título convertido; a menção ao rótulo dentro de `The 'Reduce Argument' Subroutine`, já convertida, é seção distinta, e ZPLUS é o rótulo próprio em 1D35) e as pastas paralelas da sequência 539 — livres. A pasta reservada `cogitado-elkmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1D35), **DENTRO?** (dentro de REDUCE ARGUMENT), **CHEGA?** (chega-se com Z positivo), **PASSO1?** (primeiro passo stk-one), **CONTA?** (forma Z−1), **SINAL?** (testa o sinal de 4Y) e **4Y NEG?** (se 4Y negativo, V = Z−1).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1D18/1D3C/1D3E, COSINE/SINE/TAN, Z NEG/Z ZERO/SEMPRE, DELETE/NEGATE/EXCHANG, Z+1/2Z/−Z, Z/X/V, 1−Z/4Y/ZERO); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Zplus' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1D35, dentro de REDUCE ARGUMENT/get-argt. 1D18, chegada com Z positivo, stk-one, conta Z−1, sinal de 4Y, V = Z−1 se 4Y negativo, Parte B p. 70).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-zplus-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-zplus-section.wav` / `.cas` | `the-zplus-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-zplus-section-mono.wav` / `.cas` | `the-zplus-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-zplus-section-sg6.wav` / `.cas` | `the-zplus-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-zplus-section` | `$34B2` |
| `the-zplus-section-basic` | `$3690` |
| `the-zplus-section-mono` | `$34D5` |
| `the-zplus-section-mono-basic` | `$36B3` |
| `the-zplus-section-sg6` | `$3656` |
| `the-zplus-section-sg6-basic` | `$3834` |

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
