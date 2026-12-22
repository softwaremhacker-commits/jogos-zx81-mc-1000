# Delving Numerically Deeper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 405 da frente ZX 81 - MC 1000. No quadro,
um número à espera de fatoração: o jogador testa
2, 3, 5, 7, 11... e escolhe o fator certo entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Barbers
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Delving Numerically Deeper**, de **Frank
  O'Hara**, na **ZX Computing**, **agosto/setembro
  de 1982**, páginas **28–32**, seção **Mathematics**;
- o corpo da edição confere: programas de teoria
  elementar dos números para o ZX81 — **SPRF**
  (menor fator primo), **MPRF** (fatoração em
  precisão múltipla) e **FE24** (teste de Fermat
  para números de até 24 dígitos), com primos de
  Mersenne e repunidades (números de uns) no texto.

Anti-duplicado: slug `delving-numerically-deeper`,
título e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes com e
sem hífen, com espaço e tudo junto — livres
(Dragon's Gold e Fastermind, da mesma edição,
pp. 116–118, já foram convertidos e não são este
substituto; Colourthello da mesma edição é
Spectrum e foi descartado). As irmãs da 405
(cogitados The Cooks Apprentice, The Waiters
Apprentice e The Postmans Apprentice and the Rat)
reivindicam em paralelo, sem colisão com este
substituto. A pasta reservada
`cogitado-barbers-apprentice-rat/` foi renomeada
para `delving-numerically-deeper/` só após
confirmar que o destino estava livre.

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
- Cada rodada gira por uma das **7 formas**, em
  ciclo, com o número e a dica no quadro (linhas
  10–40): **SPRF menor** (menor fator primo de
  N = p×q), **primo** (o menor fator é ele mesmo),
  **cofator** (dado p, achar q em N = p×q),
  **Fermat FE24** (2 a N−1, módulo N, vale 1 se N
  é primo), **Mersenne** (2 a k menos 1),
  **repunidade** (menor fator de 11, 111, 1111 ou
  11111) e **MPRF maior** (maior fator primo).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores embaralhados e distratores de erro
  comum (fator vizinho, ±2, o outro fator); **M**
  (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada e primos até
  11, normal 15 s com primos até 19 e difícil 10 s
  com primos até 37.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas formas Mersenne e MPRF maior. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo com programas de
  fatoração e primalidade em código de máquina;
  virou partida solo curta: achar o fator entre 4
  cartões, 7 formas girando, dicas, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm
  o tema — cavar os números em busca de fatores e
  primos, com SPRF, MPRF e FE24 nomeados — e os
  exemplos de Mersenne e repunidades. Os números
  aqui são pequenos, para caber no jogo; nada dos
  programas de precisão múltipla foi reproduzido.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente. Potência aparece como “2 A K”, pois a
  fonte do jogo não tem glifo para o acento
  circunflexo nem para o asterisco.

## Versões e fitas

O mesmo fonte C (`src/delving-numerically-deeper.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `delving-numerically-deeper.wav` / `.cas` | `delving-numerically-deeper-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `delving-numerically-deeper-mono.wav` / `.cas` | `delving-numerically-deeper-mono-basic.wav` / `.cas` |
| SG6 em blocos | `delving-numerically-deeper-sg6.wav` / `.cas` | `delving-numerically-deeper-sg6-basic.wav` / `.cas` |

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
  (número, dica, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `delving-numerically-deeper` | `$35FD` |
| `delving-numerically-deeper-basic` | `$37DB` |
| `delving-numerically-deeper-mono` | `$3620` |
| `delving-numerically-deeper-mono-basic` | `$37FE` |
| `delving-numerically-deeper-sg6` | `$37A1` |
| `delving-numerically-deeper-sg6-basic` | `$397F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê forma e parâmetros, confere que o cartão
  certo satisfaz a forma (fatoração, primalidade,
  Fermat, Mersenne ou repunidade), move o cursor
  2×2 nos quatro sentidos, confirma a resposta
  certa até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota por erros:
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
