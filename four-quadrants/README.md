# Four Quadrants — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 436 da frente ZX 81 - MC 1000. O plano cartesiano
ocupa a tela, com os eixos no centro e o lápis traçando no
topo, enquanto você escolhe o cartão certo — e a nuvem cruza
o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wrestlers
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título — é conto/fábula
clássica, sem jogo ZX81 localizado nas buscas. Pela regra de
troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Four Quadrants**, de **Tuan Ton**, type-in para **ZX81**;
- publicado na coluna **Just for Fun** da revista ***SYNC***,
  **vol. 3, nº 2**, **março/abril de 1983** (página não
  legível no OCR da edição consultada; sumário e corpo da
  coluna conferidos);
- o corpo da coluna confere a mecânica: o ZX81 só graficava
  no primeiro quadrante, e o programa desenha os dois eixos
  com a origem no meio da tela para graficar a função
  digitada (na forma inclinação/intercepto, ex.: `X*X`,
  `-4*X`, `2**X`, `-2*X`) nos quatro quadrantes.

Anti-duplicado: slug `four-quadrants`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. O **Four-Way Split** já convertido é outro título,
de outra fonte e outra mecânica; o **Random Rectangles** da
mesma coluna já foi convertido a partir de outra fonte. A
pasta reservada `cogitado-wrestlers-apprentice-rat/` foi
renomeada para `four-quadrants/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
coluna, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra um **desenho** no centro do plano,
  entre a grade de pontos e a moldura, com o **lápis**
  traçando no topo, e **quatro cartões** embaixo: um certo e
  três errados. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** nome do desenho inteiro (EIXO, ORIGEM,
  CURVA, PONTO, PLANO, RETA), 30 s por pergunta.
  **Normal:** termos da função (SENO, COSSENO, SECANTE, RAIZ,
  GRAU, FUNCAO), 25 s. **Difícil:** nome da parte do plano que
  **pisca** no desenho (SETOR, VERTICE, ESCALA, GRADE,
  CENTRO, BORDA), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  cartão certo (“ERA …”).
- A **nuvem** cruza o topo de tempos em tempos (aviso “NUVEM
  VEM!”); se chegar à moldura antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e o plano fica completo.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta e o tempo com os acertos (`TEMPO 25 ACER 2`).

## Adaptações declaradas

- Palavras e desenhos são próprios, em pt-BR sem acentos
  (6 por nível, 18 no total); os cartões errados são gerados
  trocando letras, trocando a vogal e apagando uma letra. Do
  original vêm os eixos com a origem no centro e a função
  graficada nos quatro quadrantes — aqui, o plano com grade,
  moldura e lápis traçando, e os termos da função como
  cartões do nível normal.
- A nuvem que rouba tempo, o relógio por pergunta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/four-quadrants.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `four-quadrants.wav` / `four-quadrants.cas` | `four-quadrants-basic.wav` / `four-quadrants-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `four-quadrants-mono.wav` / `four-quadrants-mono.cas` | `four-quadrants-mono-basic.wav` / `four-quadrants-mono-basic.cas` |
| SG6 em blocos | `four-quadrants-sg6.wav` / `four-quadrants-sg6.cas` | `four-quadrants-sg6-basic.wav` / `four-quadrants-sg6-basic.cas` |

Na CG6, fundo azul, desenho/lápis/moldura amarelos, grade e
chão verdes, nuvem e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `four-quadrants` | `$37F1` |
| `four-quadrants-basic` | `$39CF` |
| `four-quadrants-mono` | `$3780` |
| `four-quadrants-mono-basic` | `$395E` |
| `four-quadrants-sg6` | `$3784` |
| `four-quadrants-sg6-basic` | `$3962` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a nuvem cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
- Pasta completa com 40 itens.
