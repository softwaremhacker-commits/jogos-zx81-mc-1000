# Computer Combat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 312 da frente ZX 81 - MC 1000. Um único
invasor cruza a tela e desce a cada travessia, como
num mini Space Invaders de um só invasor e uma só
base: mova a base embaixo e acerte-o antes que ele
pouse ou que os mísseis acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lioness
and the Vixen”** (fábula clássica). Não foi localizada
edição ZX81/TS1000 distinta confirmada desse título —
só a fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Computer Combat**, de **Anthony Wells**, type-in
  **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **34** (o sumário da
  edição confere título e página);
- o corpo da edição confere a mecânica: mini invasores
  com um só invasor e uma base, 25 mísseis, teclas 5/8
  para mover e 0 para atirar, 5 pontos por acerto e
  −1 por erro; o míssil do invasor é um asterisco e o
  do jogador, uma cruz.

Anti-duplicado: slug `computer-combat`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres;
`combat-zx81` e `3d-combat-zone`, já convertidos, são
outros jogos, de outras fontes. A pasta reservada
`the-lioness-and-the-vixen/` foi renomeada para
`computer-combat/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 invasores), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O invasor cruza a tela sozinho e desce uma fileira a
  cada travessia; se pousar, custa uma vida. **O/P** (ou
  esquerda/direita do joystick) move a base e **M** (ou
  fogo) atira — um míssil por vez, desenhado como a
  cruz do original.
- Acerto vale **50 pontos**, o invasor dourado (a cada
  4) vale **100** e o blindado (normal/difícil, a cada
  3) vale **80**, mas aguenta **2 acertos** — o primeiro
  só o fere e vale 10. Errar custa **10 pontos**. São os
  +5/−1 do original multiplicados por 10.
- O invasor revida com o tiro-asterisco do original:
  se acertar a base, custa **50 pontos e uma vida**
  (o −5 do original, ×10, mais a vida do padrão da
  frente).
- O nível muda velocidade, revide e mísseis por
  invasor: **fácil 10 mísseis e revide raro**,
  **normal 8**, **difícil 6, mais rápido e revidando
  mais**. Ficar sem mísseis com o invasor vivo custa
  uma vida e chama o próximo invasor.
- **Cota:** 8 invasores (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, invasores/cota e vidas; as
  linhas de informação mostram tiros usados/limite,
  altitude até o pouso, número e tipo do invasor.

## Adaptações declaradas

- No original são 25 mísseis para a partida inteira,
  nas teclas 5/8/0, com o invasor descendo até pousar
  e o placar correndo até acabar os mísseis ou o pouso;
  aqui a base se move com O/P, o tiro é no M/fogo e
  viaja pela tela, os mísseis são por invasor conforme
  o nível, o revide custa vida além dos pontos, e
  entram invasor dourado/blindado, cota de invasores,
  vidas, bônus e vida extra na metade — acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o invasor único que cruza e desce, a base embaixo,
  o míssil-cruz contra o tiro-asterisco e a pontuação
  +5/−1/−5 (aqui ×10).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/computer-combat.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `computer-combat.wav` / `computer-combat.cas` | `computer-combat-basic.wav` / `computer-combat-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `computer-combat-mono.wav` / `computer-combat-mono.cas` | `computer-combat-mono-basic.wav` / `computer-combat-mono-basic.cas` |
| SG6 em blocos | `computer-combat-sg6.wav` / `computer-combat-sg6.cas` | `computer-combat-sg6-basic.wav` / `computer-combat-sg6-basic.cas` |

Na CG6, céu azul, invasor e tiro inimigo vermelhos,
dourado e míssil amarelos, blindado e chão verdes e
textos amarelos/vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, invasor vermelho, dourado
amarelo, blindado azul, base e chão verdes sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o invasor, a base, o míssil e
  o tiro inimigo são redesenhados quando mudam de
  posição; a cena inteira só é redesenhada na troca de
  invasor ou ao sair da pausa.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `computer-combat` | `$2FFC` |
| `computer-combat-basic` | `$31DA` |
| `computer-combat-mono` | `$3028` |
| `computer-combat-mono-basic` | `$3206` |
| `computer-combat-sg6` | `$2FAD` |
| `computer-combat-sg6-basic` | `$318B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a posição do invasor da memória, alinha a base com
  O/P (ou joystick 1) levando em conta o avanço dele e
  atira — fecha a cota de 8 pelo teclado, derruba
  invasores pelo joystick 1, além de erro de mira com
  −10, movimento da base, pausa, cota 12, nível normal
  com blindado e derrota ficando sem mísseis:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
