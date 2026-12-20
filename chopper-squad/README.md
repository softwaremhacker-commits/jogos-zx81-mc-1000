# Chopper Squad — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 282 da frente ZX 81 - MC 1000. Suba no
helicóptero, rume para as colinas e solte bombas nos
bunkers e nas baterias antiaéreas antes que acabem as
bombas ou o combustível.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farmer and
the Cranes”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Chopper Squad**, type-in **ZX81 1K** de **R. Morland e
  M. Frobisher**;
- revista ***ZX Computing***, volume 1, número 1,
  **verão de 1982**, página **77**;
- o corpo da edição confere a mecânica: subir no
  helicóptero de 1K do ZX81, rumar para as colinas e
  soltar algumas bombas. É distinto do Chopper Squad de
  ZX Spectrum (resgate de soldados no deserto), que não é
  este programa.

Anti-duplicado: slug `chopper-squad`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Chopper,
Chopper Drop 3000, Chopper Checkers e Kill the Chopper
são outros jogos, já convertidos. Candidatos descartados:
os type-ins ZX81 das Sinclair Programs de 1983–1984
conferidos (Alien Shootout, Race Track, Slithery Jim,
Sheep Roundup, Biroman, Free Range, Supa Snail, Aztec
Tomb, Piranha, Swag, Depth Charge, Obstacle Course,
Hang Glider, Badger, Klong, Rubbish, City Lander, Star
Shooter, Snuffles, Periscope, Block Stop, Laser Blast,
Fall Through, entre outros) já estavam convertidos;
Brick Buster, ZX Stock Exchange, Sheepdog Trial, On
Target, Number Tumbler, Numerology, Rat Race, Air Raid,
Alien Descender e Windfall também; Knight Flight é de
Spectrum 16K no corpo da edição. A pasta reservada
`the-farmer-and-the-cranes/` foi renomeada para
`chopper-squad/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 missões), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** voa para a esquerda/direita, **A/Z** sobe e
  desce, **M** (ou fogo) solta a bomba. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Cada missão tem **6 alvos** sobre as colinas: **4
  bunkers** (100 pontos) e **2 baterias antiaéreas** (150
  pontos). A bomba cai reta, uma por vez; acertar o alvo o
  destrói e abre uma cratera que rebaixa a colina.
- As baterias atiram para cima quando o helicóptero passa
  perto — saia da coluna depois de soltar a bomba. Bater
  no morro ou num alvo, levar um tiro, ficar sem bombas
  com alvos de pé ou sem combustível custa uma vida.
- **Nível (A):** bombas 14/11/9, combustível
  900/750/600 quadros e cadência de tiro da bateria mais
  rápida nos níveis altos. Fechar a missão vale 500 mais
  20 por bomba restante e o combustível que sobrou.
- **Cota:** 2 missões (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, missões/cota e vidas; as linhas
  de informação mostram alvos restantes, bombas e
  combustível.

## Adaptações declaradas

- Do original vêm o helicóptero de 1K, as colinas e as
  bombas. Os 6 alvos por missão (bunkers e baterias que
  atiram), a cratera, os limites de bombas e combustível
  por nível, a cota de 2/3 missões, os níveis, as vidas,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/chopper-squad.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chopper-squad.wav` / `chopper-squad.cas` | `chopper-squad-basic.wav` / `chopper-squad-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chopper-squad-mono.wav` / `chopper-squad-mono.cas` | `chopper-squad-mono-basic.wav` / `chopper-squad-mono-basic.cas` |
| SG6 em blocos | `chopper-squad-sg6.wav` / `chopper-squad-sg6.cas` | `chopper-squad-sg6-basic.wav` / `chopper-squad-sg6-basic.cas` |

Na CG6, céu azul, colinas verdes, alvos vermelhos,
helicóptero, nuvens e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `chopper-squad` | `$396E` |
| `chopper-squad-basic` | `$3B4C` |
| `chopper-squad-mono` | `$390B` |
| `chopper-squad-mono-basic` | `$3AE9` |
| `chopper-squad-sg6` | `$3931` |
| `chopper-squad-sg6-basic` | `$3B0F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  alinha o helicóptero sobre cada alvo, solta a bomba e
  sai da coluna do tiro da bateria — fecha a cota de 2
  missões pelo teclado e uma missão pelo joystick 1, além
  de voo nas quatro direções, bomba e alvo destruído,
  combustível drenando, pausa, cota 3 e derrota batendo
  no morro:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
