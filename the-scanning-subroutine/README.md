# The 'Scanning' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 500 da frente ZX 81 - MC 1000.
A sub-rotina que avalia expressões na ROM do ZX81 vira quiz: diante de uma pergunta sobre a seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Visemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Scanning' Subroutine**, seção da **Parte B (0F55H–1DFFH)**, p. 2, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): **SCANNING** começa em **0F55** e avalia a "próxima expressão", devolvendo o "último valor" na pilha da calculadora; testa **RND** (código **40**), **PI** (código **42**) e **INKEY$** (código **41**); o bit 6 de **FLAGS** set indica resultado numérico e reset indica texto, cujo resultado são **5 bytes** de parâmetros; a prioridade inicial empilhada é **00**;
- o sumário e o corpo da edição conferem: o sumário da Parte B lista "SCANNING" na p. 2, primeira seção da listagem, e o corpo abre com "THE 'SCANNING' SUBROUTINE", 0F55 SCANNING, os testes CP +40 (RND), CP +42 (PI) e CP +41 (INKEY$) e a regra do bit 6 de FLAGS. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-scanning-subroutine`, título e fonte livro+ano+parte+página+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`scanning-subroutine`, `the-scanning`, `scanning-routine`, `the-scanning-routine`) e as pastas paralelas da sequência 500 — livres (distinto de Scanning the Keyboard, The 'Keyboard Scanning' Routine e The 'Line Scanning' Routine, já convertidos). A pasta reservada `cogitado-visemen-apprentice-rat/` foi renomeada para `the-scanning-subroutine/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (SCANNING começa em 0F55), **RND?** (código 40), **PI?** (código 42), **INKEY$?** (código 41), **FLAGS?** (bit 6 set = NUMERO), **PRIORID?** (prioridade inicial 00) e **TEXTO?** (resultado texto tem 5 BYTES).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0F59/0F8C/0F9D, 42/41/C4, 40/41/43, 40/42/43, TEXTO/ERRO/SINTAXE, 04/09/10, 2/3/4 BYTES); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de INKEY$ e PRIORIDADE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Scanning' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (0F55, códigos 40/42/41, bit 6 de FLAGS, prioridade 00, 5 bytes do resultado texto).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-scanning-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-scanning-subroutine.wav` / `.cas` | `the-scanning-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-scanning-subroutine-mono.wav` / `.cas` | `the-scanning-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-scanning-subroutine-sg6.wav` / `.cas` | `the-scanning-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-scanning-subroutine` | `$34B5` |
| `the-scanning-subroutine-basic` | `$3693` |
| `the-scanning-subroutine-mono` | `$34D8` |
| `the-scanning-subroutine-mono-basic` | `$36B6` |
| `the-scanning-subroutine-sg6` | `$3659` |
| `the-scanning-subroutine-sg6-basic` | `$3837` |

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
