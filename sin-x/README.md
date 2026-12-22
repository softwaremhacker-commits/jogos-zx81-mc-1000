# Sin X — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 511 da frente ZX 81 - MC 1000.
O programa BASIC de demonstração do SIN X, no apêndice da Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o BERG, o DIM das constantes, a entrada em graus, o Z da redução, o resultado T·W e a comparação com o SIN da ROM, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Gatehousemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Sin X**, seção do **Appendix (Basic Programs for the Main Series)**, na **Parte B (0F55H–1DFFH)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, é o programa BASIC de demonstração do **SIN X** pela série de Chebyshev, com **DIM A(6)** para as seis constantes, **BERG = 6** ao chamar o gerador de séries (**GOSUB 550**), entrada do valor inicial em **graus**, redução do ângulo com **W = 4Y** e **Z = 2WW-1**, e resultado **T·W** impresso ao lado do **SIN da ROM** para comparação (o programa pede mais de 1K de RAM);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `sin-x`, título e fonte livro+ano+parte+seção do apêndice foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`sinx`, `sin-x-program`, `demonstration-for-sin-x`) e as pastas paralelas da sequência 511 — livres (`basic-programs-for-the-main-series`, da sequência 501, é a seção introdutória do apêndice, e `the-sine-function` é outra seção). A pasta reservada `cogitado-gatehousemen-apprentice-rat/` foi renomeada para `sin-x/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **BERG?** (BERG vale 6), **DIM?** (DIM de A(6)), **ENTRADA?** (entrada em graus), **Z?** (Z vale 2WW-1), **SAIDA?** (resultado é T·W), **COMPARA?** (compara com o SIN da ROM) e **PARTE?** (a seção é do apêndice da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (8/12/4, A(8)/A(12)/A(4), RAD/VOLTAS/MINUTOS, 2W-1/WW-1/2WW+1, T+W/T/W/W/T, EXP ROM/LN ROM/ATN ROM, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de Z e COMPARA. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção Sin X, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (BERG 6, DIM A(6), entrada em graus, Z = 2WW-1, resultado T·W, comparação com o SIN da ROM, apêndice da Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sin-x.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sin-x.wav` / `.cas` | `sin-x-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sin-x-mono.wav` / `.cas` | `sin-x-mono-basic.wav` / `.cas` |
| SG6 em blocos | `sin-x-sg6.wav` / `.cas` | `sin-x-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sin-x` | `$34A9` |
| `sin-x-basic` | `$3687` |
| `sin-x-mono` | `$34CC` |
| `sin-x-mono-basic` | `$36AA` |
| `sin-x-sg6` | `$364D` |
| `sin-x-sg6-basic` | `$382B` |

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
