# Converting Other Basics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 447 da frente ZX 81 - MC 1000.
Converter programas de outros BASICs para o
ZX81: fatia de string no lugar do MID, PRINT
AT nas 32 colunas, RIGHT como fatia, MOD como
resto com INT, potência de 2, CODE da letra e
soma de LEN. O jogador escolhe a resposta
certa entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Masters Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Converting Other Basics**, capítulo **18**,
  página **161** de **Mastering Your Timex
  Sinclair 1000 Personal Computer**, de **Tim
  Hartnell e Dilwyn Jones** (Bantam Books,
  **1983**);
- é o capítulo sobre converter programas de
  outros BASICs para o ZX81/TS1000 — não
  type-in só de Spectrum nem de ZX80.

Anti-duplicado: slug `converting-other-basics`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres
(`converting-programs`, de Getting Acquainted
With Your ZX81, 1982, é outro título e outra
fonte).

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40), no estilo de
  listagem BASIC: o comprimento da fatia
  A(I TO J), que substitui o MID de outros
  BASICs; quantas colunas restam após um
  PRINT AT na tela de 32 colunas; a posição
  inicial da fatia que substitui o RIGHT; o
  resto de A por B, que no ZX81 se faz com
  A menos INT(A/B) vezes B; o valor de 2
  elevado a N; o CODE da letra no conjunto do
  ZX81 (A vale 38); e a soma LEN A + LEN B. Na
  tela, a fonte 3×5 não tem cifrão nem
  parênteses: vai MID A I J, LEN A+B.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas da potência e da soma
  de LEN. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina a converter
  programas de outros BASICs; virou partida
  solo curta: quiz de 4 cartões sobre fatia
  MID, PRINT AT, fatia RIGHT, resto MOD,
  potência, CODE e soma de LEN, 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente. Do
  capítulo vêm o tema e as equivalências.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/converting-other-basics.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `converting-other-basics.wav` / `.cas` | `converting-other-basics-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `converting-other-basics-mono.wav` / `.cas` | `converting-other-basics-mono-basic.wav` / `.cas` |
| SG6 em blocos | `converting-other-basics-sg6.wav` / `.cas` | `converting-other-basics-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `converting-other-basics` | `$34C2` |
| `converting-other-basics-basic` | `$36A0` |
| `converting-other-basics-mono` | `$34E5` |
| `converting-other-basics-mono-basic` | `$36C3` |
| `converting-other-basics-sg6` | `$3666` |
| `converting-other-basics-sg6-basic` | `$3844` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa da conversão, confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
