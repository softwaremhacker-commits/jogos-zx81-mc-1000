# The 'S-Tighter' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 521 da frente ZX 81 - MC 1000.
A seção em que a operação presente liga mais forte dentro de SCANNING, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o que é empilhado, o salto para operando numérico, a máscara que limpa os bits, o valor somado ao código, o bit setado para o AND e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Applemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'S-Tighter' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro de **SCANNING**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, em **10ED**, quando a operação presente liga mais forte, **PUSH DE** devolve os valores "últimos" à pilha; se o operando é numérico (bit 6 de FLAGS), o fluxo salta para **S-NEXT** em **110A** sem modificar o código; se é string, **AND 3F** limpa os bits 6 e 7 e soma **08 hex** ao código; se a operação é **AND** (CP 10), **SET 6,C** exige operando numérico;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-s-tighter-section`, título e fonte livro+ano+parte+seção (S-TIGHTER, início 10ED, dentro de SCANNING) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thes-tightersection`, `s-tighter`, `stighter`) e as pastas paralelas da sequência 521 — livres (nas paralelas da 521, S-Funct e S-Opertr são outros trechos de SCANNING). A pasta reservada `cogitado-applemen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 10ED), **EMPILHA?** (empilha PUSH DE), **NUMERO?** (operando numérico salta para 110A), **LIMPA?** (string limpa os bits com AND 3F), **SOMA?** (depois soma 08 hex), **AND?** (se é AND, seta o bit 6) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (10BC/1102/110A, PUSH BC/POP DE/PUSH HL, 10ED/1102/10BC, AND 40/AND 7F/XOR 3F, 04 HEX/10 HEX/01 HEX, BIT 7/BIT 5/BIT 0, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'S-Tighter' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 10ED, empilha PUSH DE, numérico salta para 110A, limpa com AND 3F, soma 08 hex, AND seta o bit 6, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-s-tighter-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-s-tighter-section.wav` / `.cas` | `the-s-tighter-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-s-tighter-section-mono.wav` / `.cas` | `the-s-tighter-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-s-tighter-section-sg6.wav` / `.cas` | `the-s-tighter-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-s-tighter-section` | `$34B8` |
| `the-s-tighter-section-basic` | `$3696` |
| `the-s-tighter-section-mono` | `$34DB` |
| `the-s-tighter-section-mono-basic` | `$36B9` |
| `the-s-tighter-section-sg6` | `$365C` |
| `the-s-tighter-section-sg6-basic` | `$383A` |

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
