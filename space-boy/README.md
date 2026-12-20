# Space Boy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 293 da frente ZX 81 - MC 1000. Uma plataforma
deriva sozinha no espaço, o garoto quica sem parar e a oval
de objetos no topo precisa ser apagada toque a toque, sem
deixar o garoto cair fora da plataforma.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Oak and the
Woodcutters"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Space Boy**, listagem ZX81 de **Tim Hartnell** em
  ***Getting Acquainted With Your ZX81*** (Creative Computing
  Press, **1982**; copyright UK 1981), p. **26**;
- a descrição pública confere a mecânica: plataforma
  horizontal que deriva sozinha em gravidade zero, garoto
  quicando, oval de objetos no topo da tela para apagar e
  vidas contadas a cada queda.

Anti-duplicado: slug `space-boy`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
A pasta reservada `the-oak-and-the-woodcutters/` foi renomeada
para `space-boy/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 objetos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O garoto quica em diagonal pela cápsula. **O/P** move a
  plataforma embaixo dele; ela **deriva sozinha** de tempos
  em tempos (aviso "DERIVA!"), e **M** (ou fogo) segurado
  segura a deriva. No joystick 1, esquerda/direita e fogo
  fazem o mesmo.
- Tocar um objeto da oval de 22 **apaga** o objeto e vale
  **25 + 10 por nível**; quicar na plataforma vale 5. A
  posição do quique na plataforma manda o garoto para a
  esquerda ou para a direita.
- Cair fora da plataforma ou deixar o tempo acabar custa
  uma vida; os objetos já apagados continuam apagados.
- **Nível fácil:** plataforma de 5 casas, deriva lenta,
  90 s. **Normal:** 4 casas, deriva média, 75 s. **Difícil:**
  3 casas, deriva forte, garoto mais rápido, 60 s.
- **Cota:** 12 objetos (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, objetos/cota e vidas, objetos
  restantes na oval, direção da deriva e tempo restante.

## Adaptações declaradas

- Do original vêm a plataforma que deriva em gravidade
  zero, o garoto quicando, a oval de objetos para apagar e
  as vidas por queda. Aqui o jogador move a plataforma
  (O/P ou joystick) lutando contra a deriva, e o fogo
  segurado estabiliza a plataforma — adaptação declarada
  para dar controle direto ao quique.
- Relógio por rodada, pontos, cota de objetos, vida extra
  na metade e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/space-boy.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-boy.wav` / `space-boy.cas` | `space-boy-basic.wav` / `space-boy-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-boy-mono.wav` / `space-boy-mono.cas` | `space-boy-mono-basic.wav` / `space-boy-mono-basic.cas` |
| SG6 em blocos | `space-boy-sg6.wav` / `space-boy-sg6.cas` | `space-boy-sg6-basic.wav` / `space-boy-sg6-basic.cas` |

Na CG6, espaço azul, garoto e objetos amarelos, plataforma e
piso verdes, paredes vermelhas. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `space-boy` | `$34D8` |
| `space-boy-basic` | `$36B6` |
| `space-boy-mono` | `$3464` |
| `space-boy-mono-basic` | `$3642` |
| `space-boy-sg6` | `$33F4` |
| `space-boy-sg6-basic` | `$35D2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  garoto/plataforma, alinha a plataforma sob o garoto
  segurando a deriva, espera a deriva empurrar, apaga
  objetos, cai de propósito, ganha a vida da metade, fecha
  a cota de 12 pelo teclado, além de pausa, cota 20, nível
  difícil e derrota pelo joystick 1:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
