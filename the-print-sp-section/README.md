# The 'Print-Sp' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 548 da frente ZX 81 - MC 1000.
O trecho que imprime um espaço (e por onde
passa todo caractere impresso), dentro da
subrotina PRINTING na Parte A da desmontagem
da ROM do ZX81, vira quiz: diante de uma
pergunta sobre o endereço de início, o que
PRINT-CH faz antes, qual a primeira instrução,
qual bit de FLAGS é testado, para onde vai
sem impressora, para onde vai com impressora
e por onde sai, escolhe-se, entre quatro
cartões, a resposta certa, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"Amitymen Apprentice Rat"** (série
Apprentice Rat). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — sem jogo ZX81 localizado com esse
título. Pela regra de troca da frente, ele
foi substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Print-Sp' Section**, rótulo
  **PRINT-SP** em **07F5**, item **ii)
  Printing characters** da subrotina
  **PRINTING** (início 07DC), na **Parte A
  (0000H–0F54H)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de
  **Ian Logan** e **Frank O'Hara** (Melbourne
  House, **1982**): no corpo da edição,
  **PRINT-CH** (07F1) faz **RES 0,(FLAGS)** e
  cai em PRINT-SP, que faz **EXX**, **PUSH HL**
  e testa **BIT 1,(FLAGS)**; sem impressora
  chama **ENTER-CH** (0808), com impressora
  vai a **LPRINT-A** (0802, que chama
  LPRINT-CH, 0851) e sai por **PRINT-EXX**
  (0805: POP HL, EXX, RET);
- o corpo da edição confere: é material do
  ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-print-sp-section`,
título e fonte livro+ano+parte+seção
(PRINT-SP, início 07F5, Parte A, item ii
Printing characters da PRINTING) foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen (`print-sp`, `printsp` —
nenhuma ocorrência como título convertido, só
como fato/distrator das seções ENTER-CH e
TEST-LOW já convertidas) e as pastas paralelas
da sequência 548 (Dundeemen, Gastonmen,
Forestgrovemen) — livres. A pasta reservada
`cogitado-amitymen-apprentice-rat/` foi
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
  (começa em 07F5), **ANTES?** (PRINT-CH faz
  RES 0,(FLAGS)), **PRIMEIRO?** (EXX, antes do
  PUSH HL), **TESTA?** (BIT 1 de FLAGS),
  **SE TELA?** (chama ENTER-CH), **SE IMP?**
  (vai a LPRINT-A) e **SAI POR?** (PRINT-EXX,
  0805).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** em
  2×2, com a resposta embaralhada e distratores
  vizinhos da própria seção (07F1/0808/0851,
  SET0FLG/RES1FLG/SET1FLG, PUSH HL/POP HL/
  BIT 1, BIT 0/BIT 7/BIT 6,
  LPRINTA/WRITECH/PRINTCH,
  ENTERCH/PRNTEXX/WRITECH,
  ENTERCH/LPRINTA/TESTLOW);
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
  seção The 'Print-Sp' Section, com
  distratores vizinhos, níveis, tempo, vidas,
  cota, pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (início 07F5, RES 0,(FLAGS) em PRINT-CH,
  EXX e PUSH HL, BIT 1,(FLAGS), ENTER-CH sem
  impressora, LPRINT-A com impressora, saída
  por PRINT-EXX, Parte A). Nos cartões,
  ENTER-CH, LPRINT-A, WRITE-CH, PRINT-CH,
  PRINT-EXX e TEST-LOW aparecem como ENTERCH,
  LPRINTA, WRITECH, PRINTCH, PRNTEXX e
  TESTLOW, e RES/SET de FLAGS como
  RES0FLG/SET0FLG/RES1FLG/SET1FLG, por largura
  do cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-print-sp-section.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-print-sp-section.wav` / `.cas` | `the-print-sp-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-print-sp-section-mono.wav` / `.cas` | `the-print-sp-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-print-sp-section-sg6.wav` / `.cas` | `the-print-sp-section-sg6-basic.wav` / `.cas` |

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
| `the-print-sp-section` | `$34DC` |
| `the-print-sp-section-basic` | `$36BA` |
| `the-print-sp-section-mono` | `$34FF` |
| `the-print-sp-section-mono-basic` | `$36DD` |
| `the-print-sp-section-sg6` | `$3680` |
| `the-print-sp-section-sg6-basic` | `$385E` |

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
