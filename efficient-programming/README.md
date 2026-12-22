# Efficient Programming — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 419 da frente ZX 81 - MC 1000. Código
curto, rápido e leve: sub-rotina usada sempre fica
cedo ou tarde? O GOTO busca a linha desde a mais
baixa ou da mais alta? E `IF X` vale quando X é
zero ou não zero? O jogador escolhe a resposta
certa entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Unicorns Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Efficient Programming**, capítulo 3 de
  **The ZX81 Pocket Book**, de **Trevor Toms**,
  **Phipps Associates**, **1981**, página **18**;
- o sumário e o corpo do capítulo foram
  conferidos: ele trata de economizar memória e
  ganhar velocidade — sub-rotinas frequentes no
  início do programa (o GOTO/GOSUB procura a
  linha varrendo desde o menor número), laços
  FOR/NEXT, valores de expressão 0 (falso) e 1
  (verdadeiro), `IF X` por `IF X<>0`, `IF NOT X`
  por `IF X=0` e sub-rotinas raras no fim.

Anti-duplicado: slug `efficient-programming`,
título e fonte livro+ano+página foram conferidos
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
  em ciclo, com o enunciado no quadro (linhas
  10–40): sub usada sempre fica `CEDO`, o GOTO
  busca desde a linha `BAIXA`, laço rápido usa
  `FOR`, `IF X` vale com X `NAO0`, `IF NOT X`
  vale com X `ZERO`, expressão falsa vale `ZERO`
  e sub rara fica no `FIM`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores do próprio tema; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do `IF NOT X` e da sub
  rara. **Cota:** 6 acertos (padrão) ou 10. São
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

- O original é um capítulo de técnicas de
  programação eficiente no ZX81; virou partida
  solo curta: quiz de 4 cartões sobre o capítulo,
  7 perguntas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema e as regras perguntadas (sub-rotinas
  frequentes cedo e raras no fim, busca da linha
  desde a mais baixa, FOR/NEXT, `IF X`, `IF NOT
  X` e falso valendo zero).
- As respostas foram abreviadas para caber no
  quadro e nos cartões (`CEDO`, `BAIXA`, `FOR`,
  `NAO0`, `ZERO`, `FIM`).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/efficient-programming.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `efficient-programming.wav` / `.cas` | `efficient-programming-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `efficient-programming-mono.wav` / `.cas` | `efficient-programming-mono-basic.wav` / `.cas` |
| SG6 em blocos | `efficient-programming-sg6.wav` / `.cas` | `efficient-programming-sg6-basic.wav` / `.cas` |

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
| `efficient-programming` | `$2FBD` |
| `efficient-programming-basic` | `$319B` |
| `efficient-programming-mono` | `$2FE0` |
| `efficient-programming-mono-basic` | `$31BE` |
| `efficient-programming-sg6` | `$3161` |
| `efficient-programming-sg6-basic` | `$333F` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é a resposta do capítulo,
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
