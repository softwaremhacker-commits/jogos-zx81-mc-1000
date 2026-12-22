# Error Code Summary — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 420 da frente ZX 81 - MC 1000. O
programa terminou bem, a variável não existe, o
índice saiu da faixa, faltou memória: cada erro
do ZX81 tem um código, de 0 a F. O jogador lê a
descrição e escolhe o código certo entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Centaurs Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Error Code Summary**, apêndice E de
  **The ZX81 Pocket Book**, de **Trevor Toms**,
  **Phipps Associates**, **1981**, página **136**;
- o sumário e o corpo do apêndice foram
  conferidos: a tabela dos códigos 0 a F — 0 fim
  bem-sucedido, 1 variável de controle
  inexistente, 2 variável não definida, 3 índice
  fora da faixa, 4 sem memória, 5 arquivo de tela
  cheio, 6 estouro aritmético, 7 RETURN sem
  GOSUB, 8 INPUT em modo direto, 9 STOP
  executado, A argumento inválido, B inteiro fora
  da faixa, C VAL não numérico, D interrupção,
  E não usado e F SAVE sem nome.

Anti-duplicado: slug `error-code-summary`,
título e fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Do
mesmo livro, “Pinning the Tail on a Donkey”
(p. 9) já fora convertido como Pin the Tail e
“Hints 'n' Tips” (p. 50) já estava reservado por
outro conversor da sequência — nenhum dos dois
foi reusado.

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
  em ciclo, com a descrição no quadro (linhas
  10–40): programa terminou bem é `0`, variável
  não existe é `2`, índice fora da faixa é `3`,
  sem memória é `4`, RETURN sem GOSUB é `7`,
  STOP executado é `9` e SAVE sem nome é `F`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os códigos embaralhados e
  distratores vizinhos da tabela; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra o código certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do RETURN e do SAVE.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um apêndice de referência com a
  tabela dos códigos de erro do ZX81; virou
  partida solo curta: quiz de 4 cartões sobre a
  tabela, 7 perguntas girando, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema e os códigos perguntados (0, 2, 3, 4, 7,
  9 e F, com os significados do apêndice).
- As descrições foram abreviadas para caber no
  quadro e nos cartões.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/error-code-summary.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `error-code-summary.wav` / `.cas` | `error-code-summary-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `error-code-summary-mono.wav` / `.cas` | `error-code-summary-mono-basic.wav` / `.cas` |
| SG6 em blocos | `error-code-summary-sg6.wav` / `.cas` | `error-code-summary-sg6-basic.wav` / `.cas` |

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
| `error-code-summary` | `$2FAC` |
| `error-code-summary-basic` | `$318A` |
| `error-code-summary-mono` | `$2FCF` |
| `error-code-summary-mono-basic` | `$31AD` |
| `error-code-summary-sg6` | `$3150` |
| `error-code-summary-sg6-basic` | `$332E` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é o código do apêndice,
  move o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte,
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
