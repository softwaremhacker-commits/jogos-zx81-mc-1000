# The ZX81 Printer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 449 da frente ZX 81 - MC 1000.
O capítulo da impressora do manual do
ZX81: a ZX Printer obedece a LPRINT (como
PRINT, mas no papel), LLIST (a listagem
impressa) e COPY (a tela impressa). O
jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Printers Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **The ZX81 Printer**, capítulo **20**,
  página **131**, de **ZX81 BASIC Programming**,
  de **Steven Vickers** (Sinclair Research,
  2ª edição, **1981**);
- é o capítulo dos comandos da impressora
  ZX Printer no ZX81 — LPRINT, LLIST e COPY
  — não type-in só de Spectrum nem de ZX80.
  Substituto temático: o aprendiz do
  cogitado era o do impressor.

Anti-duplicado: slug `the-zx81-printer`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (label-printer,
print-at, print-shop e the-print-statement
são outros títulos e outras fontes).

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
  listagem BASIC: LPRINT A+B; LPRINT A*B;
  LLIST de linhas 10 até N0 passo 10 (quantas
  linhas); COPY da tela de 22 linhas em
  várias cópias (linhas no total); rolo de
  papel que resta após usar parte; laço
  FOR N=1 TO A com LPRINT N (soma impressa);
  e espaços que restam na linha de 32
  colunas com um texto dado.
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
  extras nas perguntas do papel e dos
  espaços. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina os comandos da
  impressora; virou partida solo curta: quiz
  de 4 cartões sobre LPRINT, LLIST, COPY,
  papel e largura da linha, 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente. Do
  capítulo vêm o tema e os comandos citados;
  a tela de 22 linhas e a linha de 32
  colunas são as medidas do ZX81.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-zx81-printer.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-zx81-printer.wav` / `.cas` | `the-zx81-printer-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-zx81-printer-mono.wav` / `.cas` | `the-zx81-printer-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-zx81-printer-sg6.wav` / `.cas` | `the-zx81-printer-sg6-basic.wav` / `.cas` |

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
| `the-zx81-printer` | `$34BB` |
| `the-zx81-printer-basic` | `$3699` |
| `the-zx81-printer-mono` | `$34DE` |
| `the-zx81-printer-mono-basic` | `$36BC` |
| `the-zx81-printer-sg6` | `$365F` |
| `the-zx81-printer-sg6-basic` | `$383D` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa da impressora, confere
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
