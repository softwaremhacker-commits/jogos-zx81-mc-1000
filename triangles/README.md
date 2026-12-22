# Triangles — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 373 da frente ZX 81 - MC 1000. A pirâmide de
pontos no centro, a árvore à esquerda, a nuvem e a
borboleta à direita: conte os pontos do triângulo — a
fileira de cima tem 1, cada fileira seguinte tem um a mais
e a base, em vermelho, fecha a conta — e escolha o total
certo antes que o vento cruze o topo e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Miller and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Triangles**, programa de demonstração para **ZX81 1K**
  em *49 Explosive Games for the ZX81* (Tim Hartnell, ed.,
  Interface, **1981**), **p. 53**, seção *Demonstrations
  and Subroutines*;
- o corpo do livro confere: a descrição pública diz, em
  substância, que se entra um número de 2 a 15 e o ZX81
  desenha um triângulo com essa base, contando o número de
  pontos dentro dele.

Anti-duplicado: slug `triangles`, título e variantes
(`triangle`, `triangulo`) e a fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados na
conferência do corpo das edições: Fire Brigade é o Fire
Escape já convertido (o sumário grafa um nome, o corpo
outro); Cover the Box é o Shut the Box já convertido; Ol'
Faithful e Stopwatch são programas de ZX80; Magic Square
já está dentro de Magical Mischief; Golf, Climber,
Skittles e Breakout já têm versão `-zx81` no conjunto;
Alphabet Sort e Lightning já foram convertidos da mesma
edição da *Sinclair Programs*; Alphanumerics já convertido.
A pasta reservada `cogitado-miller-rat/` foi renomeada para
`triangles/` só após confirmar que o destino não existia e
que nenhum outro conversor da sequência reivindicava o
substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 triângulos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra o triângulo de pontos e a base no
  topo (ex.: `BASE 6`), com **quatro cartões de total**
  embaixo: um certo e três vizinhos (total + base,
  total − (base − 1) e total + 2 × base). **O/P** e **A/Z**
  movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- O total é o número triangular: 1 + 2 + … + base =
  base × (base + 1) / 2. **Nível fácil:** base 3–6, 30 s
  por triângulo. **Normal:** base 5–8, 25 s. **Difícil:**
  base 7–9 com o **miolo escondido** (só o contorno e a
  base aparecem; o total continua sendo o do triângulo
  completo), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  total certo (“ERA …”).
- O **vento** cruza o topo de tempos em tempos (aviso
  “VENTO VEM!”); se chegar à nuvem antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 8 triângulos certos (padrão) ou 12. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, triângulos/cota e vidas, a base
  e o tempo (`TEMPO 25 TRI 2`).

## Adaptações declaradas

- A demonstração original (entrar a base de 2 a 15 e ver o
  triângulo desenhado com a contagem dos pontos) vira jogo
  de contar pontos: a base é sorteada de **3 a 9** para o
  triângulo caber na tela com pontos separados e
  contáveis, e o jogador escolhe o total entre quatro
  cartões em vez de apenas lê-lo. Do original vêm o tema —
  triângulo de pontos com base dada e total contado — e a
  soma das fileiras.
- Miolo escondido no difícil, o vento que rouba tempo, o
  relógio por triângulo, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente. Árvore, nuvem, borboleta
  e desenhos são próprios, em pt-BR sem acentos; os totais
  errados dos cartões são gerados como vizinhos do certo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/triangles.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `triangles.wav` / `triangles.cas` | `triangles-basic.wav` / `triangles-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `triangles-mono.wav` / `triangles-mono.cas` | `triangles-mono-basic.wav` / `triangles-mono-basic.cas` |
| SG6 em blocos | `triangles-sg6.wav` / `triangles-sg6.cas` | `triangles-sg6-basic.wav` / `triangles-sg6-basic.cas` |

Na CG6, céu azul, pontos e nuvem amarelos, base e vento
vermelhos, árvore e chão verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `triangles` | `$33A8` |
| `triangles-basic` | `$3586` |
| `triangles-mono` | `$3337` |
| `triangles-mono-basic` | `$3515` |
| `triangles-sg6` | `$3279` |
| `triangles-sg6-basic` | `$3457` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o vento cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 8
  triângulos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 12, nível difícil e derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
