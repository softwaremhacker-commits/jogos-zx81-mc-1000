# Scrolling That Screen Window — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 368 da frente ZX 81 - MC 1000. Role a janela
de tela sobre uma tela virtual maior que ela, ache a
estrela escondida entre as formas e pegue-a bem no
centro marcado antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Owl and
the Rat”** (fábula/conto). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por
um type-in ZX81 confirmado ainda não convertido:

- **Scrolling That Screen Window**, de **J Elliott**,
  type-in **ZX81** — utilitário em código de máquina
  com rotinas de rolagem de janela de tela;
- revista ***ZX Computing***, edição **nº 5**, de
  **fevereiro/março de 1983**, páginas **63–65**;
- o sumário da edição classifica o programa como
  ZX81 Utilities e descreve as rotinas de controle de
  tela do autor.

Anti-duplicado: slug `scrolling-that-screen-window`,
título e fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e
sem hífen e tudo junto — livres. `Scroll` e
`Scrollvaders`, já convertidos, são outros programas,
assim como `Window Cleaner`. A pasta reservada
`cogitado-owl-rat/` foi renomeada para
`scrolling-that-screen-window/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 estrelas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** rola a janela para a esquerda/direita,
  **A/Z** rola para cima/baixo e **M** (ou fogo)
  pega o que estiver na célula do centro, marcada com
  moldura. No joystick 1, as direções e o fogo fazem
  o mesmo.
- A janela mostra **20×10** células de uma **tela
  virtual maior** cheia de formas (blocos, cruzes,
  barras, pontos e anéis), com a moldura da tela
  virtual visível ao rolar até a borda. Uma **estrela**
  está escondida nela: role até ela ficar no centro e
  pegue.
- **Estrelas falsas**, parecidas com a verdadeira mas
  sem o miolo, custam **10 s** se pegas; pegar
  qualquer outra forma custa **5 s**. A linha de
  informação mostra o centro atual (`CENTRO 9 11`), o
  tempo e a dica de distância: **LONGE**, **PERTO**
  (até 4 células) ou **AQUI**.
- **Nível (A):** fácil, tela virtual 28×14, 45 s e 2
  falsas; normal, 36×18, 35 s e 4 falsas; difícil,
  44×22, 25 s e 6 falsas. Pegar vale 100 mais 2 por
  segundo restante. O tempo esgotado custa uma vida.
- **Cota:** 6 estrelas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, estrelas/cota e vidas.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; o
  utilitário de rolagem vira jogo (adaptação
  declarada): a janela rolante sobre a tela virtual
  maior é a mecânica central, e estrela escondida,
  estrelas falsas, dica de distância, tempo, cota
  6/10, níveis, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/scrolling-that-screen-window.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `scrolling-that-screen-window.wav` / `scrolling-that-screen-window.cas` | `scrolling-that-screen-window-basic.wav` / `scrolling-that-screen-window-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `scrolling-that-screen-window-mono.wav` / `scrolling-that-screen-window-mono.cas` | `scrolling-that-screen-window-mono-basic.wav` / `scrolling-that-screen-window-mono-basic.cas` |
| SG6 em blocos | `scrolling-that-screen-window-sg6.wav` / `scrolling-that-screen-window-sg6.cas` | `scrolling-that-screen-window-sg6-basic.wav` / `scrolling-that-screen-window-sg6-basic.cas` |

Na CG6, céu azul, formas verdes, cruzes e falsas
vermelhas, anéis e estrela amarelos, textos amarelos
e vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da
  janela 20×10 são redesenhadas ao rolar.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `scrolling-that-screen-window` | `$30DD` |
| `scrolling-that-screen-window-basic` | `$32BB` |
| `scrolling-that-screen-window-mono` | `$30B9` |
| `scrolling-that-screen-window-mono-basic` | `$3297` |
| `scrolling-that-screen-window-sg6` | `$314D` |
| `scrolling-that-screen-window-sg6-basic` | `$332B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê a posição da estrela e rola a janela até
  centrá-la — fecha a cota de 6 estrelas pelo teclado
  e pega uma pelo joystick 1, além de erro de
  propósito, estrela falsa, pausa, cota 10 e derrota
  errando até o tempo acabar vida a vida:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre
    branco);
  - SG6: **89/89**.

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
