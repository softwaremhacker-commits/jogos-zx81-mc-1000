# Computer and Video Games — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 418 da frente ZX 81 - MC 1000. No quadro,
a pergunta da introdução: o que todos os jogos de
computador e vídeo têm dentro deles, e quem come
pontos no labirinto? O jogador escolhe a resposta
certa entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ogres
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por uma seção confirmada
ainda não convertida:

- **Computer and Video Games**, seção inicial de
  **Usborne Guide to Computer and Video Games**, de
  **Ian Graham** (Usborne, **1982**), páginas **2–3**;
- o sumário da edição confere a ordem: a seção
  inicial vem após o sumário e antes de Electronic
  Games (p. 4); o tema é que esses jogos têm um
  pequeno computador dentro deles.

Anti-duplicado: slug `computer-and-video-games`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen,
com espaço e tudo junto — livres. A pasta reservada
`cogitado-ogres-apprentice-rat/` foi renomeada para
`computer-and-video-games/` só após confirmar que o
destino estava livre. Nota: um primeiro substituto
cogitado por este conversor,
`playing-games-with-a-microcomputer` (p. 24 do mesmo
livro), surgiu como pasta de outro conversor da
mesma sequência e foi abandonado, conforme a regra.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em
  ciclo, com o enunciado no quadro (linhas 10–40):
  dentro de todos vai um `MICRO`, o tiro no espaço
  é o `SPACE`, quem come pontos é o `PAC`, desviar
  das pedras é o `ASTER`, o jogo aparece na `TELA`,
  o micro é feito de `CHIP` e jogo na TV é jogo de
  `VIDEO`.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e
  mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas perguntas da tela e do vídeo. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma seção introdutória explicativa;
  virou partida solo curta: quiz de 4 cartões sobre
  o tema, 7 perguntas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o tema — os
  jogos de computador e vídeo e o pequeno computador
  dentro deles — e o espírito de quadro de aula.
- As respostas foram abreviadas para caber no quadro
  e nos cartões (`MICRO`, `SPACE`, `PAC`, `ASTER`,
  `TELA`, `CHIP`, `VIDEO`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/computer-and-video-games.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `computer-and-video-games.wav` / `.cas` | `computer-and-video-games-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `computer-and-video-games-mono.wav` / `.cas` | `computer-and-video-games-mono-basic.wav` / `.cas` |
| SG6 em blocos | `computer-and-video-games-sg6.wav` / `.cas` | `computer-and-video-games-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `computer-and-video-games` | `$2F97` |
| `computer-and-video-games-basic` | `$3175` |
| `computer-and-video-games-mono` | `$2FBA` |
| `computer-and-video-games-mono-basic` | `$3198` |
| `computer-and-video-games-sg6` | `$313B` |
| `computer-and-video-games-sg6-basic` | `$3319` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê pergunta e cartões, confere que o cartão
  certo é a resposta da introdução, move o cursor
  2×2 nos quatro sentidos, confirma o certo até
  fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
