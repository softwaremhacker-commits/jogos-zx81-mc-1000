# Bomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 311 da frente ZX 81 - MC 1000. Um avião
transportador cruza o topo da tela sem parar, da esquerda
para a direita, e embaixo esperam as casamatas inimigas:
solte a bomba na hora certa, sobre o alvo — uma bomba por
vez, como no original.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion, the
Bear and the Fox”** (fábula clássica). Não foi localizada
edição ZX81/TS1000 distinta confirmada desse título — só
a fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Bomb**, de **David Goodup**, type-in **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **20** (o sumário da
  edição confere título e página);
- o corpo da edição confere a mecânica: o objetivo é
  explodir os inimigos, representados por um espaço
  inverso; a bomba se move pelo topo da tela e apertar
  qualquer tecla a solta; só uma bomba pode estar no ar
  por vez.

Anti-duplicado: slug `bomb`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres; os
`bomb-*` já convertidos (Bomber, Bomb Run, Bomb
Disposal, Bouncing Bombs etc.) são outros jogos, de
outras fontes. Candidatos descartados na mesma edição e
na seguinte: Knight's Move (mesma mecânica do Knight's
Tour já convertido), Cover the Box (é o Shut the Box já
convertido), Ol' Faithful (programa de ZX80), Wizard
Wiz (Mastermind, origem ZX80) e Fire Escape/Memory (já
convertidos). A pasta reservada
`the-lion-the-bear-and-the-fox/` foi renomeada para
`bomb/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (10 ou 16 casamatas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O avião cruza o topo sozinho e volta pelo outro lado.
  **M** (ou fogo) solta a bomba; só uma bomba por vez —
  enquanto ela cai, não dá para soltar outra. **O/P** (ou
  esquerda/direita do joystick) deixa o avião mais
  devagar ou mais rápido, para ajustar o momento da
  solta.
- Cada onda tem **5 casamatas** em colunas sorteadas de
  20: a normal vale **50 pontos**, a dourada **100** e a
  blindada (normal/difícil) **80**, mas aguenta **2
  acertos** — o primeiro só a fere e vale 10. Limpar a
  onda dá bônus de **100 mais 10 por bomba que sobrou**.
- O nível muda velocidade, vento e bombas por onda:
  **fácil sem vento e 9 bombas**, **normal vento de -1 a
  1 e 8 bombas**, **difícil mais rápido, vento de -2 a 2
  e 7 bombas**. O vento desvia a bomba durante a queda e
  aparece na linha de informação. Ficar sem bombas com
  alvo de pé custa uma vida e recomeça a onda.
- **Cota:** 10 casamatas (padrão) ou 16. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, casamatas/cota e vidas; as
  linhas de informação mostram bombas usadas/limite,
  alvos de pé, número da onda e vento.

## Adaptações declaradas

- No original os inimigos são espaços inversos e a bomba
  é solta com qualquer tecla, em passagens contadas por
  pontos; aqui o transportador é um avião que cruza o
  topo, a solta é no M/fogo, O/P ajusta a velocidade e
  os alvos viram casamatas em ondas de 5 — normal,
  dourada e blindada — com limite de bombas por onda,
  vento nos níveis acima do fácil, cota de casamatas,
  vidas, pontos e bônus, acréscimos do padrão da frente
  para partida solo curta. Do original vêm a bomba que
  cruza o topo, a solta no momento escolhido pelo
  jogador, uma bomba por vez e explodir os inimigos
  embaixo.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/bomb.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bomb.wav` / `bomb.cas` | `bomb-basic.wav` / `bomb-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bomb-mono.wav` / `bomb-mono.cas` | `bomb-mono-basic.wav` / `bomb-mono-basic.cas` |
| SG6 em blocos | `bomb-sg6.wav` / `bomb-sg6.cas` | `bomb-sg6-basic.wav` / `bomb-sg6-basic.cas` |

Na CG6, céu azul, avião e casamata dourada amarelos,
casamatas comuns e bomba vermelhas, blindada e chão
verdes e textos amarelos/vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, casamatas vermelhas,
dourada amarela, blindada azul e chão verde sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a faixa do avião, a bomba e a
  casamata atingida são redesenhadas; a cena inteira só
  é redesenhada quando o avião volta pelo outro lado.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bomb` | `$2E75` |
| `bomb-basic` | `$3053` |
| `bomb-mono` | `$2E9D` |
| `bomb-mono-basic` | `$307B` |
| `bomb-sg6` | `$2EBF` |
| `bomb-sg6-basic` | `$309D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as casamatas da memória e solta a bomba quando o
  avião está sobre o alvo — fecha a cota de 10 pelo
  teclado e uma onda pelo joystick 1, além de erro de
  mira, ajuste de velocidade, pausa, cota 16, nível
  normal com vento e blindada e derrota ficando sem
  bombas:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
