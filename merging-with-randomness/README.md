# Merging With Randomness — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 435 da frente ZX 81 - MC 1000.
Semear o RND para maior acaso: RND, RAND,
SEED, FRAMES, PAUSE e o sorteio repetido
inibido. O jogador escolhe a resposta certa
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Judokas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **Merging With Randomness**, artigo type-in
  ZX81 na revista **SYNC**, vol. 3, n. 1,
  **janeiro/fevereiro de 1983**, pp. **56–62**;
- o sumário da edição e o texto do artigo foram
  conferidos: semear a função RND para maior
  acaso, com RAND, SEED nos endereços
  16434/16435, FRAMES em 16436/16437, PAUSE
  (60 contagens por segundo) e a inibição do
  sorteio que repete o número anterior — os
  temas das perguntas.

Anti-duplicado: slug `merging-with-randomness`,
título e fonte revista+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres.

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
  no quadro (linhas 10–40): o maior número de
  `INT(RND*A)+1` (o próprio A); o menor (1); os
  segundos de `PAUSE N` a 60 por segundo (N/60);
  o MSB de FRAMES (16437, após o LSB 16436); o
  MSB de SEED (16435, após o LSB 16434); o valor
  que SEED guarda com `RAND A` (o próprio A); e
  quantos sorteios iguais ao último são aceitos
  com a inibição ligada (zero — sorteia de novo).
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
  extras nas perguntas do MSB de SEED e do
  sorteio repetido. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo sobre semear o RND;
  virou partida solo curta: quiz de 4 cartões
  sobre maior/menor sorteio, segundos do PAUSE,
  MSB de FRAMES e de SEED, SEED guardado pelo
  RAND e sorteio repetido inibido, 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema e os endereços/valores do artigo.
- As regras de cada conta (maior sorteio igual a
  A, menor igual a 1, PAUSE a 60 por segundo,
  MSB um endereço após o LSB, RAND A fixa SEED
  em A, repetido inibido aceita zero) são as do
  artigo, declaradas no enunciado de cada
  pergunta e na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/merging-with-randomness.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `merging-with-randomness.wav` / `.cas` | `merging-with-randomness-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `merging-with-randomness-mono.wav` / `.cas` | `merging-with-randomness-mono-basic.wav` / `.cas` |
| SG6 em blocos | `merging-with-randomness-sg6.wav` / `.cas` | `merging-with-randomness-sg6-basic.wav` / `.cas` |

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
| `merging-with-randomness` | `$32F3` |
| `merging-with-randomness-basic` | `$34D1` |
| `merging-with-randomness-mono` | `$3316` |
| `merging-with-randomness-mono-basic` | `$34F4` |
| `merging-with-randomness-sg6` | `$3497` |
| `merging-with-randomness-sg6-basic` | `$3675` |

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
