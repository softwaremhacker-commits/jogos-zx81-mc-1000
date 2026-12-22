# Functions — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 450 da frente ZX 81 - MC 1000.
O capítulo das funções do manual do ZX81:
`SQR`, `ABS`, `INT`, `SGN`, `LEN`, `VAL` e
companhia devolvem um número a partir de
outro. O jogador escolhe o resultado certo
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Curators Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Functions**, capítulo **5**, página
  **29**, de **ZX81 BASIC Programming**, de
  **Steven Vickers** (Sinclair Research,
  2ª edição, **1981**);
- é o capítulo das funções do ZX81 — o
  sumário lista `RAND` e `ABS`, `SGN`, `SIN`,
  `COS`, `TAN`, `ASN`, `ACS`, `ATN`, `LN`,
  `EXP`, `SQR`, `INT`, `PI`, `RND` — não
  type-in só de Spectrum nem de ZX80.

Anti-duplicado: slug `functions`, título e
fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres (solving-implicit-functions-on-
the-zx81 e variables são outros títulos e
outras fontes). Um primeiro substituto cogitado
nesta tarefa, o capítulo 4 do mesmo manual,
foi abandonado porque a pasta dele surgiu na
sequência por outro conversor; a pasta
reservada só foi renomeada para `functions/`
após confirmar o destino livre.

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
  listagem BASIC: raiz `SQR n`; módulo
  `ABS -n`; parte inteira `INT x.y`; sinal
  `SGN n` (−1, 0 ou 1); tamanho `LEN palavra`;
  número `VAL n`; e combinada `SQR n + ABS -m`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de LEN e da combinada.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina as funções do
  BASIC; virou partida solo curta: quiz de
  4 cartões sobre SQR, ABS, INT, SGN, LEN, VAL
  e SQR+ABS, com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do
  capítulo vêm o tema e os nomes das funções;
  LEN e VAL, do capítulo de textos do mesmo
  manual, entram como perguntas de apoio.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/functions.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `functions.wav` / `.cas` | `functions-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `functions-mono.wav` / `.cas` | `functions-mono-basic.wav` / `.cas` |
| SG6 em blocos | `functions-sg6.wav` / `.cas` | `functions-sg6-basic.wav` / `.cas` |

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
| `functions` | `$3428` |
| `functions-basic` | `$3606` |
| `functions-mono` | `$344B` |
| `functions-mono-basic` | `$3629` |
| `functions-sg6` | `$35CC` |
| `functions-sg6-basic` | `$37AA` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa da função, confere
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
