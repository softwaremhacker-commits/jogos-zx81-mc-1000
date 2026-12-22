# Finding Free RAM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 426 da frente ZX 81 - MC 1000. Achar
a RAM livre: antes de pôr um programa em código
de máquina na memória, é preciso saber onde há
espaço livre, sem atropelar o BASIC. O jogador
escolhe a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Squires Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Finding Free RAM**, capítulo de **Usborne
  Introduction to Machine Code for Beginners**,
  de **Lisa Watts** e **Mike Wharton**,
  **Usborne**, **1983**, páginas **20–22**;
- o sumário do livro foi conferido: o livro é
  para computadores Z80/6502, e o capítulo
  ensina a achar RAM livre para colocar o
  programa em código de máquina sem atropelar
  o BASIC nem as variáveis do sistema.

Anti-duplicado: slug `finding-free-ram`, título
e fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Os
capítulos vizinhos do mesmo livro não foram
reusados, e os substitutos dos outros
conversores da sequência não colidem com este.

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
  no quadro (linhas 10–40): quantos K ficam
  livres numa RAM de 16/32/48K com o BASIC
  usando parte; onde começa a RAM livre depois
  de um programa de tamanho dado; quantos bytes
  livres há de um endereço a outro, contando os
  dois extremos; quanto sobra depois de pôr o
  programa no espaço livre; quantos blocos de
  256 bytes cabem no livre; qual o maior
  programa com a pilha reservada; e qual o
  último endereço de um programa.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  16); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas dos blocos de 256 e do
  último endereço. **Cota:** 6 acertos (padrão)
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

- O original é um capítulo que ensina a achar
  RAM livre para o programa em código de
  máquina (com o ZX81 entre os computadores do
  livro); virou partida solo curta: quiz de 4
  cartões sobre o capítulo, 7 perguntas girando
  com valores sorteados, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original
  vêm o tema e o conteúdo perguntado (espaço
  livre, início e fim do programa na memória).
- As perguntas dos blocos de 256, da pilha
  reservada e do último endereço são exercícios
  sobre o mesmo conteúdo; os endereços ficam
  entre 8000 e cerca de 22000, e os tamanhos em
  bytes, dentro do que cabe numa RAM de 16K.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/finding-free-ram.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `finding-free-ram.wav` / `.cas` | `finding-free-ram-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `finding-free-ram-mono.wav` / `.cas` | `finding-free-ram-mono-basic.wav` / `.cas` |
| SG6 em blocos | `finding-free-ram-sg6.wav` / `.cas` | `finding-free-ram-sg6-basic.wav` / `.cas` |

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
| `finding-free-ram` | `$35A2` |
| `finding-free-ram-basic` | `$3780` |
| `finding-free-ram-mono` | `$35C5` |
| `finding-free-ram-mono-basic` | `$37A3` |
| `finding-free-ram-sg6` | `$3746` |
| `finding-free-ram-sg6-basic` | `$3924` |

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
