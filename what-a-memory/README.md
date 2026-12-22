# What a Memory! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 397, item 2/4, da frente ZX 81 - MC 1000. Três
chips de memória enchem a cada acerto enquanto você conta
bytes e endereços — e uma faísca cruza o topo para roubar
seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Coppersmith
and the Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é conto/fábula clássica. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **What a Memory!**, capítulo **29** do ***ZX81 BASIC
  Book***, de **Robin Norman** (**Newnes**, **1982**),
  **pp. 104–107** (o sumário marca o capítulo 29 na p. 104
  e o capítulo 30, “Debugging your programs”, na p. 108);
- o tema do capítulo é a memória do ZX81: quantos bytes
  cabem nas máquinas de 1K e 16K e onde as coisas ficam.

Anti-duplicado: slug `what-a-memory`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen, com espaço e tudo junto — livres. A pasta reservada
`cogitado-coppersmith-rat/` foi primeiro renomeada para
`very-logical/` (capítulo 27 do mesmo livro, também livre
na conferência), mas outra conversora da sequência 397
reivindicou esse mesmo substituto em paralelo e começou a
escrever na pasta; pela regra da frente, `very-logical`
foi abandonado sem tocar no trabalho dela e esta conversão
seguiu em `what-a-memory/`, criada só após confirmar que o
destino não existia. As irmãs da 397 reivindicaram
`son-of-graphics` e `vital-variables` (e o cogitado
The Whitesmith and the Rat seguia em aberto na conferência).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do tema público
do capítulo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada pergunta mostra três **chips de memória** no centro,
  com um **pulso** viajando por cima, e **quatro cartões
  numéricos** embaixo: um certo e três errados. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo. A cada acerto, os chips **enchem** um pouco mais.
- **Nível fácil:** capacidade em bytes (1K, 16K, meio K,
  2K, 4K, 8K), 30 s por pergunta. **Normal:** contas de
  ocupação — número ocupa 5 bytes, letra ocupa 1 (ex.:
  “3 NUMEROS X5?”, “STRING 12 LET?”), 25 s. **Difícil:**
  endereços do mapa do ZX81 (ROM começa em 0, RAM em
  16384, último byte da RAM de 16K em 32767…), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  valor certo (“ERA …”).
- A **faísca** cruza o topo de tempos em tempos (aviso
  “FAISCA VEM!”); se chegar ao fim antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pergunta
  e o tempo com os acertos (`TEMPO 25 OK 2`).

## Adaptações declaradas

- As 18 perguntas (6 por nível) e os valores errados dos
  cartões são próprios, em pt-BR sem acentos. Do capítulo
  vêm o tema — memória do ZX81, bytes e endereços — e os
  fatos públicos usados: 1K = 1024 bytes, 16K = 16384,
  número de ponto flutuante do ZX81 ocupando 5 bytes, letra
  ocupando 1, ROM a partir do endereço 0 e RAM a partir de
  16384.
- Os chips que enchem, o pulso, a faísca que rouba tempo, o
  relógio por pergunta, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/what-a-memory.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `what-a-memory.wav` / `what-a-memory.cas` | `what-a-memory-basic.wav` / `what-a-memory-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `what-a-memory-mono.wav` / `what-a-memory-mono.cas` | `what-a-memory-mono-basic.wav` / `what-a-memory-mono-basic.cas` |
| SG6 em blocos | `what-a-memory-sg6.wav` / `what-a-memory-sg6.cas` | `what-a-memory-sg6-basic.wav` / `what-a-memory-sg6-basic.cas` |

Na CG6, fundo azul, chips amarelos com interior verde e
pinos verdes, cursor e pergunta vermelhos. Na RG6, chips
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `what-a-memory` | `$3582` |
| `what-a-memory-basic` | `$3760` |
| `what-a-memory-mono` | `$3511` |
| `what-a-memory-mono-basic` | `$36EF` |
| `what-a-memory-sg6` | `$3515` |
| `what-a-memory-sg6-basic` | `$36F3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a faísca cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
