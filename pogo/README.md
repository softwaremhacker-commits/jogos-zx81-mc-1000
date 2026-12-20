# Pogo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 295 da frente ZX 81 - MC 1000. O jogador pula sem
parar num pula-pula, pega estrelas em várias alturas e foge
dos espinhos e da pedra que rola pelo chão; o super pulo
alcança as estrelas altas, que valem mais.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Rich Man and the
Tanner"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Pogo**, listagem ZX81 de **Tim Hartnell** em
  ***Getting Acquainted With Your ZX81*** (Creative Computing
  Press, **1982**; copyright UK 1981), p. **67**, anunciada no
  sumário do livro entre Micro-Mouse e o processador de texto.

Anti-duplicado: slug `pogo`, título e fonte foram conferidos
no catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen — livres. A pasta
reservada `the-rich-man-and-the-tanner/` foi renomeada para
`pogo/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 estrelas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O jogador quica sem parar entre o chão e o topo do pulo.
  **O/P** (ou esquerda/direita do joystick 1) move de lado.
  **M** (ou fogo) **arma o super pulo**: no pouso seguinte o
  pulo sobe até quase o topo da tela, alcançando as estrelas
  altas.
- Há **seis estrelas** na tela, em alturas variadas; estrela
  pega renasce em outro lugar, nunca sobre um espinho.
  Estrela alta vale **50**; as outras, **25 + 10 por nível**.
  Cada pouso seguro vale 2.
- Pousar num **espinho** ou na **pedra** que rola pelo chão
  custa uma vida, assim como deixar o tempo acabar; as
  estrelas já pegas continuam contadas.
- **Nível fácil:** pulo normal alto, pedra lenta, 90 s.
  **Normal:** pulo médio, pedra média, 75 s. **Difícil:**
  pulo normal baixo, pedra rápida, jogador mais rápido, 60 s.
- **Cota:** 12 estrelas (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, estrelas/cota e vidas, estrelas
  pegas, estado do super pulo e tempo restante.

## Adaptações declaradas

- Do original vem o tema do pula-pula (pogo). Aqui a mecânica
  é recriada do título: quicar sem parar, mover de lado,
  armar o super pulo com o fogo, pegar estrelas em alturas
  variadas e fugir de espinhos e da pedra rolante —
  adaptações declaradas para o padrão da frente.
- Relógio por rodada, pontos, cota de estrelas, vida extra
  na metade e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/pogo.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pogo.wav` / `pogo.cas` | `pogo-basic.wav` / `pogo-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pogo-mono.wav` / `pogo-mono.cas` | `pogo-mono-basic.wav` / `pogo-mono-basic.cas` |
| SG6 em blocos | `pogo-sg6.wav` / `pogo-sg6.cas` | `pogo-sg6-basic.wav` / `pogo-sg6-basic.cas` |

Na CG6, céu azul, jogador e estrelas amarelos, chão e
árvores verdes, espinhos e pedra vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `pogo` | `$3AA2` |
| `pogo-basic` | `$3C80` |
| `pogo-mono` | `$3A2B` |
| `pogo-mono-basic` | `$3C09` |
| `pogo-sg6` | `$37A0` |
| `pogo-sg6-basic` | `$397E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  jogador, estrela mais perto, espinhos e pedra, arma o super
  pulo para as estrelas altas, foge dos perigos ao pousar,
  pousa num espinho de propósito, ganha a vida da metade,
  fecha a cota de 12 pelo teclado, além de pausa, cota 20,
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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
