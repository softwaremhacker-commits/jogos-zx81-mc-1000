# Desert Tank — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 577 da frente ZX 81 - MC 1000. Comande um tanque
no deserto: ajuste direção e elevação do míssil, interprete
o retorno de cada tiro e destrua o castelo inimigo antes de
a munição acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Drainmen Apprentice
Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Desert Tank** (artigo “Desert mission”), type-in **ZX81**
  de **Stephen e Mark Howlett**;
- revista ***Home Computing Weekly***, edição **nº 99**, de
  **12 a 18 de fevereiro de 1985**, páginas **10–11**;
- o corpo da edição confere a mecânica: o jogador comanda um
  tanque no deserto tentando destruir um castelo inimigo; a
  cada tiro informa a **direção** (escala de −90 a 90) e a
  **elevação** do míssil e recebe se acertou.

Anti-duplicado: slug `desert-tank`, título, variante
`desert-mission` e fonte revista+edição+página foram
conferidos nos 3 catálogos, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen —
livres. É distinto de **Desert Tank Battle** (Usborne, já
convertido). A pasta reservada
`cogitado-drainmen-apprentice-rat/` foi renomeada para
`desert-tank/` ao decidir o substituto, e as pastas das
sequências 577/578 foram reconferidas sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do corpo
da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 castelos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** ajusta a **direção** (−90 a 90), **A/Z** ajusta a
  **elevação** (5 a 85), em passos de 5 graus, e **M** (ou
  fogo) dispara. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Cada castelo está numa direção/elevação secretas. O tiro
  errado responde **ESQ/DIR/CENTRO** (direção) e
  **CURTO/LONGO/ALTURA** (elevação); tiro perto (até 15 graus
  nos dois eixos) vale 25 pontos.
- **Nível (A):** munição por castelo de **14/11/8 tiros** e
  tolerância de acerto de **10/5/0 graus** (fácil/normal/
  difícil). Acertar vale **200 + 20 por tiro restante**.
  Ficar sem munição custa uma vida.
- **Cota:** 4 castelos (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, castelos/cota e vidas; as linhas
  de informação mostram castelo e tiros restantes e a mira
  atual (`DIR -65 ELEV 70`).

## Adaptações declaradas

- Do original vêm o tanque no deserto, o castelo inimigo, a
  direção de −90 a 90 e a elevação informadas a cada tiro.
- Passos de 5 graus, retorno ESQ/DIR/CENTRO e
  CURTO/LONGO/ALTURA, munição e tolerância por nível, cota
  de 4/6 castelos, vidas, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/desert-tank.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `desert-tank.wav` / `desert-tank.cas` | `desert-tank-basic.wav` / `desert-tank-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `desert-tank-mono.wav` / `desert-tank-mono.cas` | `desert-tank-mono-basic.wav` / `desert-tank-mono-basic.cas` |
| SG6 em blocos | `desert-tank-sg6.wav` / `desert-tank-sg6.cas` | `desert-tank-sg6-basic.wav` / `desert-tank-sg6-basic.cas` |

Na CG6, céu azul, castelo vermelho, tanque verde, dunas, sol
e textos amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `desert-tank` | `$30A7` |
| `desert-tank-basic` | `$3285` |
| `desert-tank-mono` | `$3047` |
| `desert-tank-mono-basic` | `$3225` |
| `desert-tank-sg6` | `$3036` |
| `desert-tank-sg6-basic` | `$3214` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  direção/elevação secretas do castelo, mira e dispara —
  fecha a cota de 4 castelos pelo teclado e um castelo pelo
  joystick 1, além de tiro errado com retorno, pausa, cota 6
  e derrota por falta de munição:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
