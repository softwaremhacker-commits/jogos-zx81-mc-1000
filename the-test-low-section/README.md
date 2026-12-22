# The 'Test-Low' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 547 da frente ZX 81 - MC 1000.
O trecho que testa se ainda há linhas
abaixo na tela antes de escrever um
caractere, dentro da subrotina PRINTING
na Parte A da desmontagem da ROM do
ZX81, vira quiz: diante de uma pergunta
sobre o endereço de início, o que
carrega em A, com o que compara, para
onde salta se igual, como testa A, para
onde volta se NZ e de onde vem, escolhe-se,
entre quatro cartões, a resposta certa,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"Daytonmen Apprentice Rat"** (série
Apprentice Rat). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — sem jogo ZX81 localizado com esse
título. Pela regra de troca da frente, ele
foi substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Test-Low' Section**, rótulo
  **TEST-LOW** em **082C**, item **iii)
  Testing S-POSN** da subrotina **PRINTING**
  (início 07DC), na **Parte A
  (0000H–0F54H)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de
  **Ian Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): no corpo da edição,
  TEST-LOW faz **LD A,B**, compara A com
  **(DF-SZ)** e, se igual, salta para
  **REPORT-5** (0835, sem espaço na tela);
  depois **AND A** e, se NZ, volta para
  **TEST-N/L** (0812); chega-se a ele de
  ENTER-CH quando C vale +21;
- o corpo da edição confere: é material do
  ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-test-low-section`,
título e fonte livro+ano+parte+seção
(TEST-LOW, início 082C, Parte A, item iii
Testing S-POSN da PRINTING) foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen (`test-low`, `testlow` — nenhuma
ocorrência como título convertido, só como
fato/distrator da seção ENTER-CH já
convertida) e as pastas paralelas da
sequência 547 — livres. A pasta reservada
`cogitado-daytonmen-apprentice-rat/` foi
renomeada para o slug final só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil), **B** alterna a cota (6 ou
  10 acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas da seção: **INICIO?**
  (começa em 082C), **CARREGA?** (LD A,B),
  **COMPARA?** (A com DF-SZ), **SE IGUAL?**
  (vai a REPORT-5), **TESTA?** (AND A),
  **SE NZ?** (volta a TEST-N/L) e
  **VEM DE?** (de ENTER-CH, C = HEX 21).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** em
  2×2, com a resposta embaralhada e distratores
  vizinhos da própria seção (0808/0835/0812,
  LD A,C/LD B,A/LD A,D, DF-CC/S-POSN/FLAGS,
  TESTNL/WRITECH/EXPAND1, OR A/XOR A/CP +21,
  REPORT5/WRITENL/WRITECH,
  PRINTSP/PRINTCH/LPRINTA);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem mostra
  o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante e 10 por acerto da sequência.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é
  inerte no teclado, pois é o "baixo" do
  joystick 1.
- O placar mostra pontos, acertos/cota e
  vidas; a linha de informação mostra rodada,
  tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da
  desmontagem da ROM; virou partida solo curta:
  quiz de 4 cartões sobre as 7 perguntas da
  seção The 'Test-Low' Section, com distratores
  vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o
  tema, o título e os fatos (início 082C,
  LD A,B, comparação com DF-SZ, salto a
  REPORT-5 se igual, AND A, volta a TEST-N/L
  se NZ, vinda de ENTER-CH, Parte A). Nos
  cartões, REPORT-5, TEST-N/L, WRITE-N/L,
  WRITE-CH, EXPAND-1, ENTER-CH, PRINT-SP,
  PRINT-CH e LPRINT-A aparecem como REPORT5,
  TESTNL, WRITENL, WRITECH, EXPAND1, ENTERCH,
  PRINTSP, PRINTCH e LPRINTA por largura do
  cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-test-low-section.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-test-low-section.wav` / `.cas` | `the-test-low-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-test-low-section-mono.wav` / `.cas` | `the-test-low-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-test-low-section-sg6.wav` / `.cas` | `the-test-low-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e
destaques vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com
  o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `the-test-low-section` | `$34F8` |
| `the-test-low-section-basic` | `$36D6` |
| `the-test-low-section-mono` | `$351B` |
| `the-test-low-section-mono-basic` | `$36F9` |
| `the-test-low-section-sg6` | `$369C` |
| `the-test-low-section-sg6-basic` | `$387A` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória, confere
  a resposta certa da seção, cartões distintos
  e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar
  vai em blocos. O EMU1000 não renderiza SG6;
  para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
