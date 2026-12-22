# The Structure of this Book — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 464 da frente ZX 81 - MC 1000.
A seção que explica as convenções do
livro vira quiz: diante de uma
pergunta sobre a estrutura, o jogador
escolhe, entre quatro cartões, o termo
certo, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Puntmen Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas, nem com a grafia
"Puntman's" — só conto/fábula clássica
e resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The Structure of this Book**, seção
  1.2, p. 7, de **The ZX81 Pocket Book**,
  de **Trevor Toms** (**Phipps
  Associates, 1981**);
- o corpo da edição confere: a seção 1.2
  explica as convenções do livro
  (listagens, nome da fita, comandos de
  uma tecla, negrito, colunas, notas e
  exemplos). É material do ZX81, não de
  Spectrum. Um primeiro substituto,
  Draughts Part Two, foi abandonado por
  colisão de slug com outro conversor da
  mesma sequência, conforme o brief.

Anti-duplicado: slug
`the-structure-of-this-book`, título e
fonte livro+ano+seção+página foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. Distinto dos
demais itens do livro já convertidos.
A pasta reservada
`cogitado-puntmen-apprentice-rat/`
foi renomeada para
`the-structure-of-this-book/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com os
  7 termos e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, sobre a estrutura do livro:
  o nome ao lado da listagem é o da
  **FITA**; comando numa só é a **TECLA**;
  função impressa em **NEGRITO**; texto
  na tela vai em **COLUNA**; comentário
  à direita é a **NOTA**, cercada pela
  **CHAVE**; e programa curto no texto
  é o **EXEMPLO**.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com os termos embaralhados e
  distratores vizinhos no tema; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o termo certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de NEGRITO e EXEMPLO.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original explica as convenções
  do livro; virou partida solo curta: quiz
  de 4 cartões sobre os 7 termos do tema,
  com distratores, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Da seção vêm o tema, o título e
  os termos da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-structure-of-this-book.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-structure-of-this-book.wav` / `.cas` | `the-structure-of-this-book-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-structure-of-this-book-mono.wav` / `.cas` | `the-structure-of-this-book-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-structure-of-this-book-sg6.wav` / `.cas` | `the-structure-of-this-book-sg6-basic.wav` / `.cas` |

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
| `the-structure-of-this-book` | `$320D` |
| `the-structure-of-this-book-basic` | `$33EB` |
| `the-structure-of-this-book-mono` | `$3230` |
| `the-structure-of-this-book-mono-basic` | `$340E` |
| `the-structure-of-this-book-sg6` | `$33B1` |
| `the-structure-of-this-book-sg6-basic` | `$358F` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta, recalcula o termo
  certo, confere distratores distintos e na
  faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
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
