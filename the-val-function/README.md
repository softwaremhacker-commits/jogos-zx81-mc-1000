# The 'Val' Function — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 513 da frente ZX 81 - MC 1000.
A seção da função VAL, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço de início, o que a função devolve, a busca dos parâmetros da string, o byte extra, a conferência de sintaxe e a execução da expressão, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Bastionmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Val' Function**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, é a função **VAL A$** (offset **1A**, `val` em **1BA4**), que avalia a string como expressão aritmética e devolve um número; preserva **CH-ADD**, busca os parâmetros da string com **STK-FETCH (13F8)**, copia a string mais um byte para a área de trabalho, o byte extra vira **NEWLINE (76)**, confere a sintaxe com **CLASS-6 (0D82)** e **CHECK-2 (0D22)**, executa com **SCANNING (0F55)**, restaura **CH-ADD** e sai por **STK-PNTRS (1B85)**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-val-function`, título e fonte livro+ano+parte+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thevalfunction`, `val-function`) e as pastas paralelas da sequência 513 — livres. A primeira escolha, The 'Usr' Function, foi abandonada por colisão com um conversor paralelo da mesma sequência (a pasta dele foi aninhada na minha por renomeação concorrente para o mesmo slug) e substituída por esta seção, também livre; a pasta reservada `cogitado-bastionmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (offset 1A), **INICIO?** (val em 1BA4), **DEVOLVE?** (VAL A$ devolve número), **BUSCA?** (busca os parâmetros com CALL 13F8), **EXTRA?** (o byte extra vira NEWLINE), **SINTAXE?** (confere a sintaxe com CLASS-6) e **EXECUTA?** (executa via 0F55, o SCANNING).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (19/1B/2A, 1BD5/1C06/1C11, STRING/CODIGO/TAMANHO, 13FB/12C3/1520, ESPACO/ZERO/PONTO, CHECK-2/CLASS-0/CLASS-3, 0D82/0D22/1B85); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de BUSCA e SINTAXE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Val' Function, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 1A, início 1BA4, devolve número, busca 13F8, byte extra NEWLINE, sintaxe CLASS-6, execução 0F55).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-val-function.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-val-function.wav` / `.cas` | `the-val-function-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-val-function-mono.wav` / `.cas` | `the-val-function-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-val-function-sg6.wav` / `.cas` | `the-val-function-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-val-function` | `$34E2` |
| `the-val-function-basic` | `$36C0` |
| `the-val-function-mono` | `$3505` |
| `the-val-function-mono-basic` | `$36E3` |
| `the-val-function-sg6` | `$3686` |
| `the-val-function-sg6-basic` | `$3864` |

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
