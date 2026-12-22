# The 'Int' Function — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 512 da frente ZX 81 - MC 1000.
A função que devolve a parte inteira arredondando para baixo, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço, o retorno, o caso negativo e a truncagem, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Donjonmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Int' Function** (offset **24**, `int`), na **Parte B (0F55H–1DFFH)**, **p. 64**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **int** em **1C46** trata **INT X** e devolve a **parte inteira** de X, sempre arredondando para baixo — INT 2.4 dá 2, mas INT -2.4 dá **-3**; usa a sub-rotina de **truncagem para zero** em **18E4** para obter I(X) e, para X negativo não inteiro, devolve **I(X)-1**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-int-function`, título e fonte livro+ano+parte+página foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theintfunction`, `int-function`, `the-int`, `int`) e as pastas paralelas da sequência 512 — livres (`the-interrupt-restart` e `the-integer-truncation-towards-zero-subroutine` são outras seções). A primeira escolha de substituto, The 'Len' Function, colidiu com pasta paralela da mesma sequência e foi abandonada, conforme a regra da frente. A pasta reservada `cogitado-donjonmen-apprentice-rat/` foi renomeada para `the-int-function/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (int é o offset 24), **INICIO?** (começa em 1C46), **DEVOLVE?** (a parte inteira, INTEIR), **P BAIXO?** (INT -2.4 vale -3), **TRUNCA?** (truncagem para zero em 18E4), **AJUSTE?** (negativo não inteiro: I(X) menos 1) e **PARTE?** (a seção é da Parte B, p. 64).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (18/19/25, 1C11/1C37/1C5B, TAMANH/ULTIMO/SOMA, -2/2/3, 13FB/1520/1C11, 0/2/3, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas P BAIXO e AJUSTE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Int' Function, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 24, início 1C46, parte inteira para baixo, INT -2.4 = -3, truncagem em 18E4, ajuste I(X)-1, Parte B p. 64).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-int-function.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-int-function.wav` / `.cas` | `the-int-function-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-int-function-mono.wav` / `.cas` | `the-int-function-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-int-function-sg6.wav` / `.cas` | `the-int-function-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-int-function` | `$34B2` |
| `the-int-function-basic` | `$3690` |
| `the-int-function-mono` | `$34D5` |
| `the-int-function-mono-basic` | `$36B3` |
| `the-int-function-sg6` | `$3656` |
| `the-int-function-sg6-basic` | `$3834` |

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
