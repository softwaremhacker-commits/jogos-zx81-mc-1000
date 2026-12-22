# Let the Games Begin — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 406 da frente ZX 81 - MC 1000. Que
comecem os jogos: a mesa está posta, o desafio da
rodada aparece nas linhas 10–40 e o jogador escolhe
a resposta certa entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Clerks
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **Let the Games Begin**, seção de **Tim Hartnell**
  em **Making the Most of Your ZX81** (**Reston,
  1981**), página **70**;
- sumário e corpo do livro conferidos: a seção abre
  na p. 70 e o capítulo seguinte (Did He Who Made
  the Lamb Make the UFO?, já convertido) começa na
  p. 71.

Anti-duplicado: slug `let-the-games-begin`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres. As irmãs da 406 (cogitados The
Nurses Apprentice, The Porters Apprentice e The
Watchmans Apprentice and the Rat) reivindicaram em
paralelo outros substitutos (`a-few-facts-about-the-
zx81`, `writing-a-program`, `series-ac-circuit`),
sem colisão com este. A pasta reservada
`cogitado-clerks-apprentice-rat/` foi renomeada para
`let-the-games-begin/` só após confirmar que o
destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 desafios),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 desafios** de
  abertura, em ciclo, com a pergunta e a dica nas
  linhas 10–40: **dados** (A + B), **peças** (jogadores
  × peças), **falta para 100** pontos, **cartas**
  (restam no monte de 52), **vez** de quem na jogada,
  **rodadas** (rodadas × minutos) e **pares** de peças.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores embaralhados e distratores de erro
  comum (resposta ±1, somar em vez de tirar, vez
  vizinha); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada e números
  pequenos, normal 15 s e difícil 10 s com números
  maiores.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos desafios de vez e pares. **Cota:** 6 desafios
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, desafios/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é a seção que abre os jogos do livro;
  virou partida solo curta: responder ao desafio de
  abertura entre 4 cartões, 7 desafios girando,
  dicas, distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente.
  Do original vêm o tema — que comecem os jogos — e
  o espírito de abertura da sessão de jogos.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/let-the-games-begin.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `let-the-games-begin.wav` / `let-the-games-begin.cas` | `let-the-games-begin-basic.wav` / `let-the-games-begin-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `let-the-games-begin-mono.wav` / `let-the-games-begin-mono.cas` | `let-the-games-begin-mono-basic.wav` / `let-the-games-begin-mono-basic.cas` |
| SG6 em blocos | `let-the-games-begin-sg6.wav` / `let-the-games-begin-sg6.cas` | `let-the-games-begin-sg6-basic.wav` / `let-the-games-begin-sg6-basic.cas` |

Na CG6, mesa verde, giz amarelo e destaques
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
  (desafio, dica, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `let-the-games-begin` | `$3703` |
| `let-the-games-begin-basic` | `$38E1` |
| `let-the-games-begin-mono` | `$3726` |
| `let-the-games-begin-mono-basic` | `$3904` |
| `let-the-games-begin-sg6` | `$38A7` |
| `let-the-games-begin-sg6-basic` | `$3A85` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê o desafio e os parâmetros, confere que o
  cartão certo satisfaz a conta do desafio, move o
  cursor 2×2 nos quatro sentidos, confirma a
  resposta certa até fechar a cota de 6 pelo teclado
  e um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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
