# Word and Letter Games — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 436 da frente ZX 81 - MC 1000.
Jogos de palavras e letras: anagrama, pontos,
frase, palavras, poesia, fichas e acertos.
O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Gymnasts Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Word and Letter Games**, seção de **70
  Games for the Timex/Sinclair 1000 and 1500**,
  de **Tim Hartnell** (Addison-Wesley, **1983**),
  página **139**;
- é a seção dos jogos de palavras e letras do
  livro (Anagrams, Spectral Hangman, Wallpaper,
  Poetry, Tile Crazy, Wordsquare e Fastermind),
  programas escritos para o ZX81/TS1000 — não
  type-in só de Spectrum nem de ZX80. Os jogos
  individuais da seção já foram convertidos;
  esta conversão é da seção, como quiz dela.

Anti-duplicado: slug `word-and-letter-games`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto —
livres.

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
  no quadro (linhas 10–40): as letras que faltam
  num anagrama de A letras com B certas (A−B);
  os pontos de A palavras a B pontos cada
  (A×B); as letras de uma frase de A caracteres
  com B espaços (A−B); as palavras de um total
  de A letras com B em cada uma (A/B exato); as
  letras de um poema de A linhas com B letras
  por linha mais 10 do título (A×B+10); as
  fichas que sobram de A gastando B palavras de
  4 (A−4B); e os acertos de A rodadas com B por
  rodada mais 5 de bônus (A×B+5).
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
  extras nas perguntas da poesia e dos acertos.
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

- A seção original reúne sete programas de
  palavras e letras; virou partida solo curta:
  quiz de 4 cartões sobre anagrama, pontos,
  frase, palavras, poesia, fichas e acertos,
  7 perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Da seção vêm o tema e os tipos de
  jogo de palavras.
- As regras de cada conta (título de 10 na
  poesia, palavras de 4 nas fichas, bônus de 5
  nos acertos) são valores redondos de
  exercício, declarados no enunciado de cada
  pergunta e na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/word-and-letter-games.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `word-and-letter-games.wav` / `.cas` | `word-and-letter-games-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `word-and-letter-games-mono.wav` / `.cas` | `word-and-letter-games-mono-basic.wav` / `.cas` |
| SG6 em blocos | `word-and-letter-games-sg6.wav` / `.cas` | `word-and-letter-games-sg6-basic.wav` / `.cas` |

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
| `word-and-letter-games` | `$34A9` |
| `word-and-letter-games-basic` | `$3687` |
| `word-and-letter-games-mono` | `$34CC` |
| `word-and-letter-games-mono-basic` | `$36AA` |
| `word-and-letter-games-sg6` | `$364D` |
| `word-and-letter-games-sg6-basic` | `$382B` |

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
