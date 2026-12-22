# Utility Subroutines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 501 da frente ZX 81 - MC 1000.
As sub-rotinas utilitárias da Parte B da desmontagem da ROM do ZX81 viram quiz: diante de uma pergunta sobre a página e os endereços da seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Malletmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido. O candidato The 'Flow Diagram' for Part B foi abandonado por colisão com pasta paralela na sequência 501:

- **Utility Subroutines**, página **24** da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): o sumário da Parte B lista "'utility subroutines'" na página 24, depois de **DIM** (página 22) e antes de **PRINT-FP** (página 31); no corpo da edição, a região traz **RESERVE** em **1488**, **CLEAR** em **149A**, **X-TEMP** em **14A3**, **SET-STK-B** em 14A6, **CURSOR-IN** em 14AD, **SET-MEM** em 14BC, **RECLAIM-3** em 14C7, **ALPHA** em **14CE**, **ALPHANUM** em 14D2, a conversão decimal para ponto flutuante em 14D9, **STACK-A** em 151D e **STACK-BC** em **1520**;
- o sumário e o corpo da edição conferem: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `utility-subroutines`, título e fonte livro+ano+parte+página+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`utilitysubroutines`, `the-utility-subroutines`) e as pastas paralelas da sequência 501 — livres (distinto das sub-rotinas individuais já convertidas, como RESERVE, CLEAR e X-TEMP, e da seção agregada aqui convertida). A pasta reservada `cogitado-malletmen-apprentice-rat/` foi renomeada para `utility-subroutines/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **PAGINA?** (a seção fica na página 24), **RESERVE?** (começa em 1488), **CLEAR?** (149A), **X-TEMP?** (14A3), **ALPHA?** (14CE), **STACK-BC?** (1520) e **PARTE?** (fica na Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (PAG 22/PAG 31/PAG 49, 149A/14A3/1520, 1488/14A3/14CE, 149A/14A6/14CE, 14D2/14C7/14D9, 151D/1514/1548, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de X-TEMP e STACK-BC. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção Utility Subroutines, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (página 24 da Parte B, RESERVE 1488, CLEAR 149A, X-TEMP 14A3, ALPHA 14CE, STACK-BC 1520).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/utility-subroutines.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `utility-subroutines.wav` / `.cas` | `utility-subroutines-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `utility-subroutines-mono.wav` / `.cas` | `utility-subroutines-mono-basic.wav` / `.cas` |
| SG6 em blocos | `utility-subroutines-sg6.wav` / `.cas` | `utility-subroutines-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `utility-subroutines` | `$3497` |
| `utility-subroutines-basic` | `$3675` |
| `utility-subroutines-mono` | `$34BA` |
| `utility-subroutines-mono-basic` | `$3698` |
| `utility-subroutines-sg6` | `$363B` |
| `utility-subroutines-sg6-basic` | `$3819` |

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
