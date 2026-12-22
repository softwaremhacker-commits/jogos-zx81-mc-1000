# The 'Store in Memory Area' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 505 da frente ZX 81 - MC 1000.
A sub-rotina que guarda o último valor da calculadora na área de memória, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre os offsets, o endereço e a cópia da seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Pumpmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Store in Memory Area' Subroutine** (offsets **C0 a C5**, `st-mem-0` a `st-mem-5`), na **Parte B (0F55H–1DFFH)**, **pp. 53-54**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **st-mem-0** em **1A63** guarda o "último valor" da pilha da calculadora na área de memória; o parâmetro derivado do literal fica em **A**, a base da área sai de **LOC-MEM** (**1A3C**) e os **cinco bytes** são movidos por **MOV-FP** (**19F6**); os ponteiros HL e DE voltam como estavam, de modo que o valor **continua na pilha** e só é retirado depois com **delete**, se preciso;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-store-in-memory-area-subroutine`, título e fonte livro+ano+parte+seção+páginas foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thestoreinmemoryareasubroutine`, `store-in-memory`, `st-mem`) e as pastas paralelas da sequência 505 — livres (distinto de `the-stk-store-subroutine/`, que guarda parâmetros de string, e das paralelas `the-exchange-subroutine/`, `the-stack-a-subroutine/` e `the-decrease-the-counter-subroutine/`; a primeira escolha, Exchange, foi abandonada por colisão com uma paralela). A pasta reservada `cogitado-pumpmen-apprentice-rat/` foi renomeada para `the-store-in-memory-area-subroutine/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSETS?** (st-mem-0 a st-mem-5 são os offsets C0-C5), **INICIO?** (começa em 1A63), **BASE?** (a base da área vem de LOC-MEM), **MOVE?** (os cinco bytes são movidos por MOV-FP), **FICA?** (o valor fica na pilha), **TIRA?** (tira-se depois com delete) e **PARTE?** (a seção é da Parte B, pp. 53-54).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (E0-E5/A0-A5/00-05, 1A45/1A72/1A51, MOV-FP/DELETE/GET-MEM, LOC-MEM/DELETE/JUMP, MEM-0/TELA/TOKEN, JUMP/NOT/OR, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de MOVE e TIRA. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Store in Memory Area' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offsets C0-C5, início 1A63, base LOC-MEM, cópia MOV-FP de cinco bytes, valor fica na pilha, delete tira depois, Parte B pp. 53-54).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-store-in-memory-area-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-store-in-memory-area-subroutine.wav` / `.cas` | `the-store-in-memory-area-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-store-in-memory-area-subroutine-mono.wav` / `.cas` | `the-store-in-memory-area-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-store-in-memory-area-subroutine-sg6.wav` / `.cas` | `the-store-in-memory-area-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-store-in-memory-area-subroutine` | `$34E8` |
| `the-store-in-memory-area-subroutine-basic` | `$36C6` |
| `the-store-in-memory-area-subroutine-mono` | `$350B` |
| `the-store-in-memory-area-subroutine-mono-basic` | `$36E9` |
| `the-store-in-memory-area-subroutine-sg6` | `$368C` |
| `the-store-in-memory-area-subroutine-sg6-basic` | `$386A` |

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
