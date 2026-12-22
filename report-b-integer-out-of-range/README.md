# Report-B — Integer Out of Range — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 498 da frente ZX 81 - MC 1000.
A seção do report de inteiro fora da faixa da ROM do ZX81 vira quiz: diante de uma pergunta sobre o Report-B, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Pliermen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Report-B — Integer Out of Range**, seção da **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): a seção fica em **0EAD**, entre **FIND-INT (0EA7)** e **RUN (0EAF)**, e só faz **RST 0008 (ERROR-1)** seguido do byte **+0A**; é o report dado quando o inteiro passa de **65535** (FIND-INT), o valor do POKE sai da faixa ou a linha do GOTO passa do limite;
- o sumário e o corpo da edição conferem: a Parte A lista "REPORT-B - integer out of range" depois de "THE 'FIND-INT.' SUBROUTINE" e antes de "THE 'RUN' COMMAND ROUTINE", e o corpo traz REPORT-B em 0EAD com RST 0008 e DEFB +0A. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `report-b-integer-out-of-range`, título e fonte livro+ano+parte+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas paralelas da sequência 498 — livres (distinto de `report-1-next-without-for`, `report-4-out-of-ram`, `report-8-input-as-direct-command` e `report-codes`; o Report-B só aparecia citado dentro de outras seções). A pasta reservada `cogitado-pliermen-apprentice-rat/` foi renomeada para `report-b-integer-out-of-range/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (REPORT-B em 0EAD), **SALTO?** (salta com RST 0008), **CODIGO?** (byte DEFB +0A), **LIMITE?** (inteiro até 65535), **ANTES?** (rotina antes em 0EA7), **DEPOIS?** (depois vem RUN) e **PARTE?** (a seção fica na Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0EA7/0EAF/0EE5, 0010/0018/0028, +06/+07/+03, 32767/16383/9999, 0E92/0E81/0EB5, GOSUB/RETURN/INPUT, PARTE B/PARTE C/TABELA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de LIMITE e DEPOIS. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção Report-B — Integer Out of Range, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (REPORT-B 0EAD, RST 0008, byte +0A, limite 65535, FIND-INT 0EA7 antes, RUN depois, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/report-b-integer-out-of-range.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `report-b-integer-out-of-range.wav` / `.cas` | `report-b-integer-out-of-range-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `report-b-integer-out-of-range-mono.wav` / `.cas` | `report-b-integer-out-of-range-mono-basic.wav` / `.cas` |
| SG6 em blocos | `report-b-integer-out-of-range-sg6.wav` / `.cas` | `report-b-integer-out-of-range-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `report-b-integer-out-of-range` | `$34D0` |
| `report-b-integer-out-of-range-basic` | `$36AE` |
| `report-b-integer-out-of-range-mono` | `$34F3` |
| `report-b-integer-out-of-range-mono-basic` | `$36D1` |
| `report-b-integer-out-of-range-sg6` | `$3674` |
| `report-b-integer-out-of-range-sg6-basic` | `$3852` |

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
