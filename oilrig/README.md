# Oilrig — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 280 da frente ZX 81 - MC 1000. Na plataforma de
petróleo, o guindaste corre pelo convés soltando barris de
óleo — e o barco de apoio navega embaixo para apanhá-los,
fugindo das minas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Oyster”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Oilrig**, de **Paul Greathead**, type-in para **ZX81**;
- publicado na ***Sinclair Programs*** de **novembro de
  1984**, **p. 49**, conforme o índice ZX80/81 da revista
  (The Type Fantastic), que o registra como programa de jogo
  para o 81;
- o catálogo Sinclair Library também registra **Oilrig**
  como título **ZX81 16K**.

Anti-duplicado: slug `oilrig`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados por colisão de variante já
convertida incluem Jail Break (Jailbreak), Jumble Word
(Jumble) e Sniper 81 (Sniper ZX81/Sniper Fire); Oil Post é
de Spectrum e é outro título. A pasta reservada
`the-dog-and-the-oyster/` foi renomeada para `oilrig/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da fonte pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 barris), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O **guindaste** corre pelo convés da plataforma e solta um
  objeto de cada vez: **barril de óleo** (amarelo), **barril
  dourado** (vermelho, de tempos em tempos) ou **mina**
  (vermelha, espinhenta). **O/P** movem o barco de apoio
  (duas células) para apanhar o barril antes que caia no mar.
  No joystick 1, esquerda/direita fazem o mesmo.
- **M** (ou fogo) abre a **rede larga**: o barco passa a
  apanhar em três células por 3 segundos, com recarga depois.
- Barril apanhado vale **50** pontos; o dourado vale **150**;
  mina que cai no mar vale **10**. Barril no mar ou mina no
  barco custa uma vida.
- **Nível fácil:** queda lenta, mina a cada quatro soltas.
  **Normal:** queda média. **Difícil:** queda rápida e mina a
  cada três soltas. Depois da metade da cota, a queda acelera
  um pouco.
- **Cota:** 12 barris (padrão) ou 20. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, barris/cota e vidas, com a legenda
  dos valores embaixo da cena.

## Adaptações declaradas

- Do original vêm o título e o tema da plataforma de petróleo
  (oil rig); a mecânica de apanhar barris com o barco, as
  minas, o barril dourado, a rede larga, pontos, vidas, cota
  e bônus são a recriação/adaptação declarada desta conversão,
  no padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/oilrig.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `oilrig.wav` / `oilrig.cas` | `oilrig-basic.wav` / `oilrig-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `oilrig-mono.wav` / `oilrig-mono.cas` | `oilrig-mono-basic.wav` / `oilrig-mono-basic.cas` |
| SG6 em blocos | `oilrig-sg6.wav` / `oilrig-sg6.cas` | `oilrig-sg6-basic.wav` / `oilrig-sg6-basic.cas` |

Na CG6, céu e mar azuis, plataforma e barco amarelos, convés,
mina e barril dourado vermelhos, ondas amarelas. Na RG6, cena
preta sobre fundo branco. Na SG6, os mesmos elementos em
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
| `oilrig` | `$300E` |
| `oilrig-basic` | `$31EC` |
| `oilrig-mono` | `$2F9A` |
| `oilrig-mono-basic` | `$3178` |
| `oilrig-sg6` | `$2E43` |
| `oilrig-sg6-basic` | `$3021` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  posição e o tipo da queda, abre a rede, apanha barris, foge
  da mina, perde barril de propósito, fecha a cota de 12
  barris pelo teclado, além de pausa, cota 20, nível difícil
  e derrota pelo joystick 1:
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
