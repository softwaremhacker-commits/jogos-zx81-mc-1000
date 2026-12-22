# Writing Your Own Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 408 da frente ZX 81 - MC 1000. Rode de cabeça
mini-programas BASIC de três linhas e escolha, entre quatro
cartões, o número que o programa imprime, conta ou alcança.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Beggars
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
uma seção ZX81 confirmada ainda não convertida:

- **Writing your own programs**, seção de **Computer
  Spacegames**, de **Daniel Isaaman e Jenny Tyler**
  (Usborne, **1982**), página **38**;
- o sumário da edição confere título e página; o corpo diz
  que a listagem principal de cada programa roda no ZX81
  (muitos cabendo em 1K), com linhas de conversão para as
  outras máquinas, e a seção fecha o livro ensinando o
  leitor a escrever os próprios programas.

Anti-duplicado: slug `writing-your-own-programs`, título e
fonte livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes com e
sem hífen, com espaço e tudo junto — livres. Candidatos
descartados conferindo o corpo da edição: **Tourist Trap**
(ZX Computing, verão de 1982, pp. 38–41) é aventura ZX80 de
4K, e a homônima de agosto/setembro de 1983 é de Spectrum
48K; **Sketchpad** e **Shift** (idem) são ZX80; **Pinning
the Tail on a Donkey** já foi convertido como **Pin the
Tail**; **Bank Account** é o mesmo **Accounts** já
convertido (ZX Computing, outubro/novembro de 1983, p. 29);
**Space Rescue** já foi convertido de outra fonte. As irmãs
da sequência 408 reivindicaram `summary-of-basic`,
`puzzle-answers` e `conversion-chart`, sem colisão com este.
A pasta reservada `cogitado-beggars-apprentice-rat/` foi
renomeada para `writing-your-own-programs/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra um **mini-programa** numerado (10, 20,
  30) e **quatro cartões** com números: um é a saída certa e
  três são distratores. **O/P** e **A/Z** movem o cursor entre
  os cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- São **7 formas** em ciclo: LET e PRINT (`LET A=7`,
  `PRINT A+3` → 10), FOR/NEXT (voltas), variável que muda
  (`X=4`, `X VEZES 3` → 12), conta com A (`A=20`, `A=A-6` →
  14), RND de dado (máximo de `INT RND 6` + 1), PRINT de
  conta (`2X2X2` → 8) e GOTO que volta (C sobe de 2 em 2 até
  6). A ajuda resume: planeje antes, teste e corrija.
- **Nível fácil:** 20 s por rodada e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (as formas RND e GOTO dão 50 a mais); errar ou
  deixar o tempo acabar custa uma vida e mostra a saída certa
  (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número do
  programa, o tempo e a sequência (`PROG2 T19 SEQ1`).

## Adaptações declaradas

- Os sete mini-programas e as saídas são próprios, em pt-BR
  sem acentos; da seção original vêm o espírito de escrever
  o próprio programa em BASIC no ZX81 e os temas (LET/PRINT,
  FOR/NEXT, variável, IF/GOTO, RND). O sinal de vezes vai
  como “X”/“VEZES”, pois a fonte de blocos não tem “*”.
- Cartões de saída, relógio por rodada, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/writing-your-own-programs.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `writing-your-own-programs.wav` / `.cas` | `writing-your-own-programs-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `writing-your-own-programs-mono.wav` / `.cas` | `writing-your-own-programs-mono-basic.wav` / `.cas` |
| SG6 em blocos | `writing-your-own-programs-sg6.wav` / `.cas` | `writing-your-own-programs-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, programa e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `writing-your-own-programs` | `$3234` |
| `writing-your-own-programs-basic` | `$3412` |
| `writing-your-own-programs-mono` | `$3257` |
| `writing-your-own-programs-mono-basic` | `$3435` |
| `writing-your-own-programs-sg6` | `$33D8` |
| `writing-your-own-programs-sg6-basic` | `$35B6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência de cada forma,
  acerta até a cota de 6 pelo teclado, pausa/recomeça/título,
  cota 10, nível normal e derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
