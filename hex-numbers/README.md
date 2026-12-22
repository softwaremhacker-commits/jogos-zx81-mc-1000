# Hex Numbers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 424 da frente ZX 81 - MC 1000. Os
números hexadecimais: dígitos 0–9 e A–F,
casas de 1, 16 e 256, conversão entre decimal
e hex. O jogador escolhe a resposta certa
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Nuns Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Hex Numbers**, capítulo de **Usborne
  Introduction to Machine Code for Beginners**,
  de **Lisa Watts** e **Mike Wharton**,
  **Usborne**, **1983**, página **11**;
- o sumário e o corpo do livro foram conferidos:
  o livro é para computadores Z80/6502 e cita o
  Spectrum e o ZX81 (Timex 2000 e 1000); o
  capítulo ensina a converter decimal para hex
  e vice-versa, com os dígitos 0–9 e A–F e as
  casas de 1, 16 e 256.

Anti-duplicado: slug `hex-numbers`, título e
fonte livro+ano+página foram conferidos no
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
  no quadro (linhas 10–40): decimal para hex;
  hex para decimal; quanto vale o dígito A–F;
  qual hex vem depois; soma de dois dígitos
  hex em decimal; binário de 4 bits para o
  dígito hex; e quanto vale a casa dos 16
  (em hex 67, o 6 vale 96).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  16, conforme a pergunta); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas da soma hex e da casa
  dos 16. **Cota:** 6 acertos (padrão) ou 10.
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

- O original é um capítulo que ensina números
  hexadecimais para programar em código de
  máquina (com o ZX81 entre os computadores do
  livro); virou partida solo curta: quiz de 4
  cartões sobre o capítulo, 7 perguntas girando
  com valores sorteados, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original
  vêm o tema e o conteúdo perguntado (conversão
  decimal/hex, dígitos A–F, casas de 16).
- As perguntas de soma de dígitos hex e de
  binário de 4 bits são exercícios sobre o
  mesmo conteúdo; os valores ficam entre 0 e
  255 (um byte), como nos endereços e dados
  do capítulo.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hex-numbers.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hex-numbers.wav` / `.cas` | `hex-numbers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hex-numbers-mono.wav` / `.cas` | `hex-numbers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `hex-numbers-sg6.wav` / `.cas` | `hex-numbers-sg6-basic.wav` / `.cas` |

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
| `hex-numbers` | `$358C` |
| `hex-numbers-basic` | `$376A` |
| `hex-numbers-mono` | `$35AF` |
| `hex-numbers-mono-basic` | `$378D` |
| `hex-numbers-sg6` | `$3730` |
| `hex-numbers-sg6-basic` | `$390E` |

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
