# Using the Timer — ZX81/TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 455 da frente ZX 81 - MC 1000.
A seção do temporizador do livro do
TS1000/ZX81: a 50 quadros por segundo, o
jogador converte quadros, segundos, minutos,
`PAUSE` e centésimos e escolhe a resposta
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Ditchers Apprentice and the Rat”** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título TS1000/ZX81 confirmado ainda não
convertido:

- **Using the Timer**, seção da página **136**
  do capítulo 15 (*Peek and Poke*), de
  **Mastering Your Timex Sinclair 1000
  Personal Computer**, de **Tim Hartnell e
  Dilwyn Jones** (Bantam Books, **1983**);
- é a seção do temporizador (`FRAMES`/`PAUSE`)
  no TS1000, o ZX81 americano — não type-in só
  de Spectrum nem de ZX80.

Anti-duplicado: slug `using-the-timer`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (`alphabet-timer` e
`reaction-timer` são outros títulos e outras
fontes).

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
  10–40), no estilo de listagem BASIC, sempre a
  **50 quadros por segundo**: quadros para
  segundos; segundos para quadros; resto de um
  limite de quadros; quadro em que termina;
  minutos para quadros; `PAUSE` em segundos; e
  quadros em centésimos (1 quadro = 2
  centésimos).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de minutos e centésimos.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original ensina o uso do
  temporizador; virou partida solo curta: quiz
  de 4 cartões sobre as sete conversões acima,
  com valores sorteados, distratores, níveis,
  tempo, vidas, cota, pontos e bônus do padrão
  da frente. Da seção vêm o tema e a taxa de
  50 quadros por segundo.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/using-the-timer.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `using-the-timer.wav` / `.cas` | `using-the-timer-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `using-the-timer-mono.wav` / `.cas` | `using-the-timer-mono-basic.wav` / `.cas` |
| SG6 em blocos | `using-the-timer-sg6.wav` / `.cas` | `using-the-timer-sg6-basic.wav` / `.cas` |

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
| `using-the-timer` | `$347E` |
| `using-the-timer-basic` | `$365C` |
| `using-the-timer-mono` | `$34A1` |
| `using-the-timer-mono-basic` | `$367F` |
| `using-the-timer-sg6` | `$3622` |
| `using-the-timer-sg6-basic` | `$3800` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa do temporizador, confere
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
- Pasta completa com 40 arquivos.
