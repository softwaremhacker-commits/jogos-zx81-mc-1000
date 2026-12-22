# Card Games — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 439 da frente ZX 81 - MC 1000.
Jogos de cartas: blackjack, poker, fichas,
baralho, pote e apostas. O jogador escolhe
a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Fishers Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Card Games**, seção de **70 Games for the
  Timex/Sinclair 1000 and 1500**, de **Tim
  Hartnell** (Addison-Wesley, **1983**),
  página **107**;
- é a seção de cartas do livro (Blackjack,
  p. 109, e Poker, p. 117), programas escritos
  para o ZX81/TS1000 — não type-in só de
  Spectrum nem de ZX80. Os jogos individuais
  da seção já foram convertidos; esta conversão
  é da seção, como quiz dela.

Anti-duplicado: slug `card-games`, título e
fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres
(3-card-brag, devil-cards e file-card são
outros jogos).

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
  no quadro (linhas 10–40): as cartas na mão de
  A cartas com B na mesa (A−B); o total de A
  fichas a B de valor cada (A×B); as cartas que
  restam do baralho de A com B usadas (A−B);
  os jogadores de um pote de A com B para cada
  um (A/B exato); as fichas de A mãos com B por
  mão mais 10 de bônus (A×B+10); as cartas que
  sobram de A gastando B rodadas de 4 (A−4B); e
  as fichas de A apostas com B por aposta mais
  5 de bônus (A×B+5).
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
  extras nas perguntas das mãos e das apostas.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original reúne dois jogos de cartas
  (Blackjack e Poker); virou partida solo
  curta: quiz de 4 cartões sobre mão, fichas,
  baralho, pote, bônus, sobra e apostas, 7
  perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Da seção vêm o tema e os tipos de
  jogo de cartas.
- As regras de cada conta (bônus de 10 nas
  mãos, rodadas de 4 cartas, bônus de 5 nas
  apostas) são valores redondos de exercício,
  declarados no enunciado de cada pergunta e
  na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/card-games.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `card-games.wav` / `.cas` | `card-games-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `card-games-mono.wav` / `.cas` | `card-games-mono-basic.wav` / `.cas` |
| SG6 em blocos | `card-games-sg6.wav` / `.cas` | `card-games-sg6-basic.wav` / `.cas` |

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
| `card-games` | `$3486` |
| `card-games-basic` | `$3664` |
| `card-games-mono` | `$34A9` |
| `card-games-mono-basic` | `$3687` |
| `card-games-sg6` | `$362A` |
| `card-games-sg6-basic` | `$3808` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores A e B,
  recalcula a resposta certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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
