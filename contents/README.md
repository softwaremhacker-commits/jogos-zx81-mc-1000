# Contents — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 459 da frente ZX 81 - MC 1000.
O sumário do livro de BASIC do ZX81 vira
quiz: diante do título de um capítulo, o
jogador escolhe, entre quatro cartões, o
número certo dele no sumário, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Stablemen Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Stablemen's" —
só conto/fábula clássica e resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Contents**, a lista inicial (sumário) de
  **ZX81 BASIC Book**, de **Robin Norman**
  (Newnes, **1982**), sem página numerada,
  antes da página 1;
- o corpo da edição confere a mecânica: o
  sumário lista os capítulos e as páginas —
  (1) What do computers do?, p. 1; (2) Talking
  to computers, p. 4; (3) Programming in
  BASIC, p. 7; (4) The hardware, p. 9;
  (5) Your first program, p. 12; (6) Tidy up
  your programs!, p. 15; (7) Sums? No
  problem!, p. 18 — e segue até o Index,
  p. 163. É material do ZX81, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug `contents`, título e
fonte livro+ano+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen — livres. Candidatos descartados:
**Pinning the Tail on a Donkey** (The ZX81
Pocket Book, p. 9 — já convertido como
Pin the Tail, mesma fonte e página),
**Hints and Tips** (já convertido como
Hints 'n' Tips, mesma fonte e página) e
**Index** do mesmo livro (slug já convertido
de outra fonte). A pasta reservada
`cogitado-stablemen-apprentice-rat/` foi
renomeada para `contents/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com os
  7 capítulos e suas páginas e **ENTER**
  começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com o título do capítulo:
  o que os computadores fazem (**1**, p. 1);
  falando com os computadores (**2**, p. 4);
  programando em BASIC (**3**, p. 7);
  o hardware (**4**, p. 9); seu primeiro
  programa (**5**, p. 12); arrume seus
  programas (**6**, p. 15); e contas sem
  problema (**7**, p. 18).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e
  distratores vizinhos no sumário; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o número certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nos capítulos 5 (primeiro programa)
  e 7 (contas). **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O sumário original é a lista inicial do
  livro; virou partida solo curta: quiz de
  4 cartões sobre os capítulos 1 a 7 e a
  ordem deles no sumário, com distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Do sumário vêm o tema,
  os títulos, as páginas da ajuda e o título.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/contents.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `contents.wav` / `.cas` | `contents-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `contents-mono.wav` / `.cas` | `contents-mono-basic.wav` / `.cas` |
| SG6 em blocos | `contents-sg6.wav` / `.cas` | `contents-sg6-basic.wav` / `.cas` |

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
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `contents` | `$3216` |
| `contents-basic` | `$33F4` |
| `contents-mono` | `$3239` |
| `contents-mono-basic` | `$3417` |
| `contents-sg6` | `$33BA` |
| `contents-sg6-basic` | `$3598` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o número
  certo do capítulo, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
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
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
