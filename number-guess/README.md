# Number Guess — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 432 da frente ZX 81 - MC 1000.
Adivinhar o número: o ZX81 pensa um número
secreto e responde a cada palpite se ele foi
baixo demais ou alto demais. O jogador escolhe
a resposta certa entre quatro cartões, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Rajas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **Number Guess**, programa ZX81 de **Tim
  Hartnell** em **Getting Acquainted With Your
  ZX81**, **Creative Computing Press**, **1982**
  (copyright no Reino Unido de 1981), páginas
  **89–90**, na seção **PEEK and POKE**;
- o sumário e o corpo do livro foram conferidos:
  o programa guarda o número secreto, o palpite
  e a contagem de palpites nos endereços do REM
  e responde “baixo demais” ou “alto demais” a
  cada tentativa.

Anti-duplicado: slug `number-guess`, título e
fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. O
primeiro substituto cogitado, ZX80 (4K) to ZX81
Conversion, foi abandonado por colisão de slug
com outro conversor da mesma sequência, conforme
a regra da frente.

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
  no quadro (linhas 10–40): quantos palpites têm
  as rodadas dadas (8 por rodada); quantas
  rodadas formam os palpites dados; quantos
  jogos de 10 palpites formam os palpites dados;
  quantos números ficam abaixo, metade dos
  números dados; quantas dicas têm os palpites
  dados (2 por dica); quantas dicas têm os jogos
  dados (2 cada); e quantas rotas de dicas
  baixo/alto formam as dicas dadas.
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
  extras nas perguntas das dicas de 2 palpites e
  das rotas baixo/alto. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o programa de adivinhar o número
  secreto com dicas de baixo/alto demais; virou
  partida solo curta: quiz de 4 cartões sobre o
  palpite (rodadas, jogos, dicas e rotas), 7
  perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o tema, o número
  secreto e as dicas baixo/alto.
- Os fatores 8 palpites por rodada, 10 palpites
  por jogo, metade dos números abaixo e 2
  palpites por dica / 2 dicas por jogo são
  valores redondos de exercício sobre esse
  conteúdo, declarados no enunciado de cada
  pergunta.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/number-guess.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `number-guess.wav` / `.cas` | `number-guess-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-guess-mono.wav` / `.cas` | `number-guess-mono-basic.wav` / `.cas` |
| SG6 em blocos | `number-guess-sg6.wav` / `.cas` | `number-guess-sg6-basic.wav` / `.cas` |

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
| `number-guess` | `$3374` |
| `number-guess-basic` | `$3552` |
| `number-guess-mono` | `$3397` |
| `number-guess-mono-basic` | `$3575` |
| `number-guess-sg6` | `$3518` |
| `number-guess-sg6-basic` | `$36F6` |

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
