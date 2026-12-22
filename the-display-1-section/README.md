# The 'Display-1' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 576 da frente ZX 81 - MC 1000.
A rotina principal de exibição da ROM do ZX81, que coleta e
decrementa o contador de quadros FRAMES e só segue para ler
o teclado quando ele não zerou, vira quiz: diante de uma
pergunta sobre o endereço de início, a rotina que a contém,
o que coleta, o que faz com o contador, a máscara do teste,
a volta quando zera e para onde segue, escolhe-se, entre
quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Yoncallamen
Apprentice Rat"** (série Apprentice Rat). Não foi localizada
edição ZX81/TS1000 confirmada desse título nas buscas — sem
jogo ZX81 localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Display-1' Section**, rótulo **DISPLAY-1** em
  **0229**, na seção **DISPLAY ROUTINES ii** (a rotina
  principal de exibição), **Parte A (0000H–0F54H)** de
  **The Complete Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan** e **Frank O'Hara**
  (Melbourne House, **1982**): no corpo da edição,
  DISPLAY-1 coleta o contador **FRAMES**, decrementa **HL**,
  testa H com máscara **+7F** junto a L, guarda o contador
  de volta em FRAMES e volta com **RET NC** se ele zerou;
  se não zerou, segue em **DISPLAY-2 (023E)**, que lê o
  teclado;
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-display-1-section`, título e fonte
livro+ano+parte+seção (DISPLAY-1, início 0229, Parte A,
DISPLAY ROUTINES ii) foram conferidos nos 3 catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`display-1`, `display1` — nenhuma ocorrência como título
convertido) e as pastas paralelas das sequências 575 e 576
— livres. A pasta reservada
`cogitado-yoncallamen-apprentice-rat/` foi renomeada para o
slug final logo ao decidir o substituto, só após confirmar
que o destino não existia, e reconferida antes de finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  com as 7 perguntas e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo,
  tiradas da seção: **INICIO?** (começa em 0229),
  **DENTRO?** (dentro das rotinas DISPLAY), **COLETA?**
  (coleta FRAMES), **FAZ?** (decrementa com DEC HL),
  **MASCARA?** (testa H com +7F), **ZERO?** (zerou, volta
  com RET NC) e **DEPOIS?** (segue para 023E).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (0207/0226/023E, KEYTBL/NMI/ERROR2, MARGIN/LAST-K/CDFLAG,
  INC HL/DEC BC/INC BC, +FF/+1F/+DD, RET Z/RET C/JP(IX),
  0229/02BB/0292); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem mostra o valor
  certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem
  da ROM; virou partida solo curta: quiz de 4 cartões sobre
  as 7 perguntas da seção The 'Display-1' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 0229, dentro das rotinas DISPLAY,
  coleta de FRAMES, DEC HL, máscara +7F, RET NC ao zerar,
  sequência em 023E, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-display-1-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-display-1-section.wav` / `.cas` | `the-display-1-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-display-1-section-mono.wav` / `.cas` | `the-display-1-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-display-1-section-sg6.wav` / `.cas` | `the-display-1-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-display-1-section` | `$34C4` |
| `the-display-1-section-basic` | `$36A2` |
| `the-display-1-section-mono` | `$34E7` |
| `the-display-1-section-mono-basic` | `$36C5` |
| `the-display-1-section-sg6` | `$3668` |
| `the-display-1-section-sg6-basic` | `$3846` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa da seção,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
