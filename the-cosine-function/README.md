# The 'Cosine' Function — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 508 da frente ZX 81 - MC 1000.
A função que devolve COS X como SIN (PI·W/2), na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço, a fórmula, a faixa de W, o teste em mem-0 e o salto para a SINE, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Lintelmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Cosine' Function** (offset **1D**, `cos`), na **Parte B (0F55H–1DFFH)**, **p. 70**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **cos** em **1D3E** devolve **COS X** como **SIN (PI·W/2)**, com **-1<=W<=1**; ao derivar W de X usa o resultado do teste da sub-rotina anterior, guardado em **mem-0**, e salta para a sub-rotina **SINE**, entrando em **C-ENT** (1D4B), para produzir o 'last value' de COS X;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-cosine-function`, título e fonte livro+ano+parte+página foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thecosinefunction`, `cosine-function`, `the-cos-function`, `cos-function`) e as pastas paralelas da sequência 508 — livres (`sine-cos`, da sequência 389, é outro jogo). A pasta reservada `cogitado-lintelmen-apprentice-rat/` foi renomeada para `the-cosine-function/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (cos é o offset 1D), **INICIO?** (começa em 1D3E), **FORMULA?** (COS X é SIN de PI W/2), **FAIXA W?** (W fica entre -1 e 1), **TESTE?** (o teste anterior fica em MEM-0), **SALTO?** (salta para a SINE em C-ENT) e **PARTE?** (a seção é da Parte B, p. 70).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1C/1E/27, 1D49/1D4B/1D6E, PI W/W/2/PI/2, 0 E 1/-1 E 0/0 E PI, MEM-1/LAST/STKEND, SIN/GET-ARG/ENDCALC, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de FAIXA e SALTO. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Cosine' Function, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 1D, início 1D3E, COS X = SIN (PI·W/2), -1<=W<=1, teste em mem-0, salto para a SINE em C-ENT, Parte B p. 70).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-cosine-function.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-cosine-function.wav` / `.cas` | `the-cosine-function-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-cosine-function-mono.wav` / `.cas` | `the-cosine-function-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-cosine-function-sg6.wav` / `.cas` | `the-cosine-function-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-cosine-function` | `$34D1` |
| `the-cosine-function-basic` | `$36AF` |
| `the-cosine-function-mono` | `$34F4` |
| `the-cosine-function-mono-basic` | `$36D2` |
| `the-cosine-function-sg6` | `$3675` |
| `the-cosine-function-sg6-basic` | `$3853` |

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
