# Equations — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 404 da frente ZX 81 - MC 1000. No quadro,
uma equação com o X escondido: o jogador desfaz o
passo — tira o B, divide pelo A, faz o caminho de
volta — e escolhe o valor certo do X entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pilots
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Equations**, de **David Webber**, type-in ZX81
  na **ZX Computing**, **outubro/novembro de 1984**,
  página **129**, seção **The 1K Corral**;
- o índice de type-ins da revista confere o corpo
  da edição: utilitário em BASIC para o ZX81
  ([U/1/B]), na mesma página de Adding Machine e
  Asteroids, já convertidos — títulos distintos,
  sem colisão de fonte+página.

Anti-duplicado: slug `equations`, título e fonte
revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres (Cubic Equations, Quadratic
Equations e Equations of Motion são outros
programas, de outras fontes). As irmãs da 404
(cogitados The Miners Apprentice, The Captains
Apprentice e The Drivers Apprentice and the Rat)
reivindicam em paralelo, sem colisão com este
substituto. A pasta reservada
`cogitado-pilots-apprentice-rat/` foi renomeada para
`equations/` só após confirmar que o destino estava
livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 equações),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 formas** da
  equação, em ciclo, com a equação e a dica no
  quadro (linhas 10–40): **soma** (X + B = C),
  **subtração** (X − B = C), **multiplicação**
  (AX = C), **divisão** (X / A = Q), **dois passos**
  (AX + B = C e AX − B = C) e **parênteses**
  ((X + B) / A = Q).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores embaralhados e distratores de erro
  comum (X+1, X−1, somar em vez de tirar); **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa uma
  vida e mostra o X certo.
- **Nível:** fácil dá 20 s por rodada e números
  pequenos, normal 15 s e difícil 10 s com números
  maiores.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas formas de dois passos com soma e parênteses.
  **Cota:** 6 equações (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, equações/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de equações de 1K;
  virou partida solo curta: achar o X entre 4
  cartões, 7 formas girando, dicas de desfazer o
  passo, distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente.
  Do original vêm o tema — resolver a equação e
  isolar o X — e o espírito de quadro de aula.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/equations.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `equations.wav` / `equations.cas` | `equations-basic.wav` / `equations-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `equations-mono.wav` / `equations-mono.cas` | `equations-mono-basic.wav` / `equations-mono-basic.cas` |
| SG6 em blocos | `equations-sg6.wav` / `equations-sg6.cas` | `equations-sg6-basic.wav` / `equations-sg6-basic.cas` |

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
  (equação, dica, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `equations` | `$352B` |
| `equations-basic` | `$3709` |
| `equations-mono` | `$354E` |
| `equations-mono-basic` | `$372C` |
| `equations-sg6` | `$36CF` |
| `equations-sg6-basic` | `$38AD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê forma e parâmetros, confere que o cartão
  certo satisfaz a equação, move o cursor 2×2 nos
  quatro sentidos, confirma o X certo até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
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
