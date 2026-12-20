# Nine Lives — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 289 da frente ZX 81 - MC 1000. O gato tem 9 vidas
por palavra secreta: cada letra errada tira uma, e o
cachorro que cruza o topo pode assustá-lo e tirar outra.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Heron and the
Crane”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Nine Lives**, de **Tim Hartnell**, listagem para ZX81 em
  ***Making the Most of Your ZX81*** (Reston, **1981**),
  **p. 78** no sumário;
- no corpo do livro (pp. 77–78) o programa se chama
  **HANGCAT**: um jogador digita a palavra e o segundo tenta
  adivinhar letra a letra; se errar, perde uma vida (daí o
  título — o gato tem 9), se acertar, a letra aparece na
  posição certa da palavra, com a lista das letras já usadas
  na tela.

Anti-duplicado: slug `nine-lives`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres; `hangcat`/`hang-cat` também estão livres. O
**Hangman** e o **Spectral Hangman** já convertidos são
outros títulos, de outras fontes. Candidato descartado por
colisão: “Pinning the Tail on the Donkey”, já convertido como
**Pin the Tail**. A pasta reservada
`the-heron-and-the-crane/` foi renomeada para `nine-lives/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 palavras), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A palavra secreta aparece em traços, com o **gato** no
  centro e as **patinhas** mostrando quantas das 9 vidas
  restam. Embaixo fica o **alfabeto**: **O/P** e **A/Z** movem
  o cursor e **M** (ou fogo) palpita a letra. No joystick 1,
  as direções e o fogo fazem o mesmo.
- Letra certa abre todas as ocorrências e vale **20 pontos
  cada** (fica verde no alfabeto); letra errada vira traço no
  alfabeto e **tira 1 vida do gato**. Palpitar letra já usada
  não custa nada (“JA USADA!”).
- O **cachorro** cruza o topo de tempos em tempos (aviso
  “CACHORRO VEM!”); se chegar ao gato, assusta e tira mais
  1 vida dele. Com 3 vidas ou menos, os olhos do gato ficam
  vermelhos.
- **Nível fácil:** palavras de 4–5 letras com a primeira já
  revelada, 75 s por palavra. **Normal:** 6 letras, só
  animais, 60 s. **Difícil:** 7–8 letras, sem tema e com o
  cachorro vindo mais cedo, 50 s.
- Completar a palavra vale **50 + 25 por nível + segundos
  restantes + 10 por vida do gato**. Se o gato ficar sem
  vidas ou o tempo acabar, perde-se uma das 3 vidas do
  jogador e a palavra é mostrada (“ERA …”).
- **Cota:** 4 palavras (padrão) ou 6. Na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, palavras/cota e vidas; a linha de
  informação mostra nível/tema e o tempo restante.

## Adaptações declaradas

- O banco de palavras é próprio, em pt-BR sem acentos
  (6 por nível, 18 no total), no lugar da palavra digitada
  pelo segundo jogador do original; o cursor no alfabeto
  substitui a digitação da letra, e a lista de letras usadas
  virou o alfabeto marcado (verde = certa, traço = errada).
- Do original vêm o gato de 9 vidas, perder vida a cada letra
  errada, abrir a letra na posição certa e mostrar as letras
  já usadas.
- O cachorro que assusta, o tempo por palavra, a primeira
  letra revelada no fácil, pontos, vidas do jogador, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/nine-lives.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `nine-lives.wav` / `nine-lives.cas` | `nine-lives-basic.wav` / `nine-lives-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `nine-lives-mono.wav` / `nine-lives-mono.cas` | `nine-lives-mono-basic.wav` / `nine-lives-mono-basic.cas` |
| SG6 em blocos | `nine-lives-sg6.wav` / `nine-lives-sg6.cas` | `nine-lives-sg6-basic.wav` / `nine-lives-sg6-basic.cas` |

Na CG6, céu azul, gato e lua amarelos, focinho/rabo/cachorro
vermelhos, chão e letras certas verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e o
alfabeto em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `nine-lives` | `$3619` |
| `nine-lives-basic` | `$37F7` |
| `nine-lives-mono` | `$35B9` |
| `nine-lives-mono-basic` | `$3797` |
| `nine-lives-sg6` | `$35CA` |
| `nine-lives-sg6-basic` | `$37A8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  palavra em jogo, espera o cachorro cruzar e assustar o
  gato, erra de propósito, fecha a cota de 4 palavras pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 6,
  nível difícil e derrota pelo joystick 1 (perdendo 3
  palavras com 9 erros cada):
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
