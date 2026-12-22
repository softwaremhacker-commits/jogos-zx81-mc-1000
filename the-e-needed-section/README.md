# The 'E-Needed' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 535 da frente ZX 81 - MC 1000.
A seção do formato E dentro de PRINT-FP, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o formato, o que se imprime primeiro, com o que se testa, o código da letra E, o código do sinal de mais e o laço das dezenas, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Crookedmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'E-Needed' Section**, seção da **Parte B (0F55H–1DFFH)**, dentro de PRINT-FP, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **E-NEEDED** em **1682** é o formato E, necessário quando o número de dígitos antes do ponto sai da faixa simples — **LD B,E** guarda o expoente que seguirá o E, **CALL 16D0,OUT-NEXT** imprime o primeiro dígito, **CALL 16C2,TEST-INT** testa se há mais dígitos não nulos (e se o ponto é preciso), **LD A,+2A** e **RST 0010,PRINT-A** imprimem a letra E, **PLUS-SIGN** em **1698** usa o código **+15** para o sinal de mais (o de menos é +16, via OUT-SIGN em 169A) e o laço **TEN-MORE** em **169E** separa as dezenas e a unidade do expoente, impressas via OUT-CODE, com a unidade em BYTE-TWO (16AD);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-e-needed-section`, título e fonte livro+ano+parte+seção (E-NEEDED, início 1682, Parte B) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`e-needed`, `eneeded`, `e needed`, `1682` — só menção à seção em verbete de outra seção, nenhum título convertido) e as pastas paralelas da sequência 535 — livres. Um primeiro substituto cogitado nesta pasta, a sub-rotina TEST-INT (16C2), foi abandonado ao surgir pasta paralela da mesma seção (`the-test-int-subroutine/`), conforme o brief, e este substituto foi escolhido em seu lugar. A pasta reservada `cogitado-crookedmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1682), **FORMATO?** (formato E), **PRIMEIRO?** (imprime o primeiro dígito), **TESTA?** (testa com TEST-INT), **CODIGO?** (a letra E tem código +2A), **PLUS?** (PLUS-SIGN usa +15) e **DEZENAS?** (o laço TEN-MORE separa as dezenas).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (167B/16B2/16BF, DECIMAL/INTEIRO/HEXA, PONTO/SINAL/ZERO, OUTNEXT/PRINT-A/PRINTCH, +15/+16/+1B, +16/+2A/+1B, BYTETWO/OUTSIGN/TESTINT); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'E-Needed' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1682, formato E, primeiro dígito impresso por OUT-NEXT, teste com TEST-INT, letra E com código +2A, PLUS-SIGN com +15, laço TEN-MORE das dezenas, Parte B). Nos cartões, TEST-INT, OUT-NEXT, TEN-MORE e BYTE-TWO aparecem como TESTINT, OUTNEXT, TENMORE e BYTETWO por largura do cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-e-needed-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-e-needed-section.wav` / `.cas` | `the-e-needed-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-e-needed-section-mono.wav` / `.cas` | `the-e-needed-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-e-needed-section-sg6.wav` / `.cas` | `the-e-needed-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-e-needed-section` | `$34DD` |
| `the-e-needed-section-basic` | `$36BB` |
| `the-e-needed-section-mono` | `$3500` |
| `the-e-needed-section-mono-basic` | `$36DE` |
| `the-e-needed-section-sg6` | `$3681` |
| `the-e-needed-section-sg6-basic` | `$385F` |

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
