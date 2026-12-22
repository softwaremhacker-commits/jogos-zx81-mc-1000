# Solving Implicit Functions on the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 438 da frente ZX 81 - MC 1000.
Funções implícitas por aproximações
sucessivas: tentar um X e ver se ele dá
o Y pedido. O jogador escolhe o X certo
entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Divers Apprentice and the Rat”** (The Diver's
Apprentice and the Rat, grafia sem apóstrofo
na reserva). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Solving Implicit Functions on the ZX81**,
  de **John (Basil) Wentworth**, type-in
  ZX81/TS1000 na revista **SYNC**, vol. 2,
  nº 5, **setembro/outubro de 1982**,
  páginas **58–61**;
- a descrição pública do artigo resume o
  método: o computador trata problemas desse
  tipo por uma série de aproximações
  sucessivas — tentar um valor de X e ver se
  ele dá o Y desejado; se não der, tentar
  outro X. Não é type-in só de Spectrum nem
  de ZX80.

Anti-duplicado: slug
`solving-implicit-functions-on-the-zx81`,
título e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen, com espaço e tudo
junto — livres. Da mesma edição da SYNC já
foi convertido Mouthful (pp. 85–87), outro
programa, sem colisão de fonte.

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
- Cada rodada gira por uma das **7 equações
  implícitas**, em ciclo, com valores A e B
  sorteados e o enunciado no quadro (linhas
  10–40): X+B=A (X=A−B); X/B=A (X=A×B);
  X−B=A (X=A+B); BX=A (X=A/B exato);
  X−10=A×B (X=A×B+10); X+4B=A (X=A−4B); e
  X−5=A×B (X=A×B+5). A linha 20 mostra
  `A=... B=...` e a 30 pergunta `X VALE?`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as tentativas de X embaralhadas
  e distratores vizinhos (mais/menos 1, 2, 10
  ou 256); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida e mostra o X
  certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas equações X−10=A×B e X−5=A×B.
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

- O artigo original resolve funções implícitas
  por aproximações sucessivas no ZX81; virou
  partida solo curta: quiz de 4 cartões em que
  cada cartão é uma tentativa de X e só uma
  satisfaz a equação, com 7 equações girando,
  valores sorteados, distratores, níveis,
  tempo, vidas, cota, pontos e bônus como
  acréscimos do padrão da frente. Do artigo
  vêm o tema e o método de tentar X até dar
  o Y pedido.
- As equações são formas inteiras redondas de
  exercício (deslocamentos de 10 e 5, termo
  4B), declaradas no enunciado de cada rodada
  e na ajuda; na tela, a multiplicação vai
  escrita com X (`AXB`, `BX = A`).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/solving-implicit-functions-on-the-zx81.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `solving-implicit-functions-on-the-zx81.wav` / `.cas` | `solving-implicit-functions-on-the-zx81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `solving-implicit-functions-on-the-zx81-mono.wav` / `.cas` | `solving-implicit-functions-on-the-zx81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `solving-implicit-functions-on-the-zx81-sg6.wav` / `.cas` | `solving-implicit-functions-on-the-zx81-sg6-basic.wav` / `.cas` |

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
| `solving-implicit-functions-on-the-zx81` | `$3270` |
| `solving-implicit-functions-on-the-zx81-basic` | `$344E` |
| `solving-implicit-functions-on-the-zx81-mono` | `$3293` |
| `solving-implicit-functions-on-the-zx81-mono-basic` | `$3471` |
| `solving-implicit-functions-on-the-zx81-sg6` | `$3414` |
| `solving-implicit-functions-on-the-zx81-sg6-basic` | `$35F2` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma da equação e os valores
  A e B, recalcula o X certo, confere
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
- Pasta completa com 40 itens.
