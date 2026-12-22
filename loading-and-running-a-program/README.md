# Loading and Running a Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 429 da frente ZX 81 - MC 1000. Carregar
e rodar um programa em código de máquina:
reservar a RAM, digitar os códigos hexadecimais
e chamar o endereço inicial. O jogador escolhe a
resposta certa entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Countesses Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **Loading and Running a Program**, capítulo de
  **Usborne Introduction to Machine Code for
  Beginners**, de **Lisa Watts** e **Mike
  Wharton**, **Usborne**, **1983**, páginas
  **23–26**;
- o sumário do livro foi conferido: o livro é
  para computadores Z80/6502 (ZX81 entre eles),
  e o capítulo trata de carregar e rodar o
  programa em código de máquina na memória.

Anti-duplicado: slug
`loading-and-running-a-program`, título e fonte
livro+ano+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço
e tudo junto — livres. Os capítulos vizinhos do
mesmo livro não foram reusados.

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
  no quadro (linhas 10–40): quantos dígitos
  hexadecimais escrevem o programa, a 2 por
  byte; qual é o último endereço de um programa
  de 50 bytes a partir do início dado (início +
  bytes − 1); quanta RAM reservar contando mais
  1 byte de retorno; quantos blocos de 16 bytes
  tem a fita; qual é o fim exclusivo de um
  programa de 80 bytes (início + bytes);
  quantos bytes formam os dígitos hexadecimais
  dados; e quanto falta para a soma de
  conferência chegar a 256.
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
  extras nas perguntas do fim exclusivo e da
  soma para 256. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o capítulo que ensina a carregar
  e rodar o código de máquina (com o ZX81 entre
  os computadores do livro); virou partida solo
  curta: quiz de 4 cartões sobre o capítulo,
  7 perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o tema e o conteúdo
  perguntado (reservar RAM, digitar hex, chamar
  o início).
- Os tamanhos 50 e 80 bytes, os blocos de 16 e
  a soma-alvo 256 são valores redondos de
  exercício sobre esse conteúdo, declarados no
  enunciado de cada pergunta.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/loading-and-running-a-program.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `loading-and-running-a-program.wav` / `.cas` | `loading-and-running-a-program-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `loading-and-running-a-program-mono.wav` / `.cas` | `loading-and-running-a-program-mono-basic.wav` / `.cas` |
| SG6 em blocos | `loading-and-running-a-program-sg6.wav` / `.cas` | `loading-and-running-a-program-sg6-basic.wav` / `.cas` |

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
| `loading-and-running-a-program` | `$340F` |
| `loading-and-running-a-program-basic` | `$35ED` |
| `loading-and-running-a-program-mono` | `$3432` |
| `loading-and-running-a-program-mono-basic` | `$3610` |
| `loading-and-running-a-program-sg6` | `$35B3` |
| `loading-and-running-a-program-sg6-basic` | `$3791` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa da forma e do valor
  perguntado, confere distratores distintos e
  na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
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
