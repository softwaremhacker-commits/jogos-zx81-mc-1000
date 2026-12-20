# Bombsmash — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 278 da frente ZX 81 - MC 1000. A tela de alvos
rola sobre a sua base fixa: atire no instante em que o alvo
passa sobre a base e apague todos — tiro que sobe até o topo
sem acertar custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the
Bees”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula e títulos
vizinhos de Spectrum. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Bombsmash**, de **M. Hampson**, type-in **ZX81/TS1000**;
- revista ***SYNC***, volume 3, número 1, **janeiro/fevereiro
  de 1983**, páginas **16–19**, na seção **Just for Fun**
  (Bombsmash abre a seção, na p. 16); republicado de
  *The Ultimate Magazine*;
- a descrição pública confere a mecânica: a tela de alvos
  passa sobre a base fixa da direita para a esquerda,
  atira-se com uma tecla, acertar parte das letras ou
  asteriscos vale ponto, o objetivo é apagar todos os alvos
  e o tiro que continua até o topo sem acertar faz perder.

Anti-duplicado: slug `bombsmash`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen e slugs vizinhos
`*bomb*` (só jogos distintos: bomb-disposal, bomb-run,
bomber, bouncing-bombs, city-bomber, supersonic-bomber) —
livres. Candidatos descartados incluíram Weather Forecast
(no corpo da edição é Weather Predictor, já convertido),
Simon Says e Etch (vizinhos de Simon e Etch-a-Sketch, já
convertidos) e Card Gambit, Carol, Two-Stroke Engine,
Harvester e Landing Strip (o corpo das edições prova que são
de Spectrum, não ZX81). A pasta reservada
`the-bear-and-the-bees/` foi renomeada para `bombsmash/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 telas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Os **alvos** — asteriscos e letras alternados — rolam da
  direita para a esquerda sobre a **base fixa** na coluna do
  meio da tela. **M** (ou fogo, ou qualquer direção) atira:
  acerta o alvo vivo mais baixo que estiver exatamente sobre
  a base naquele instante.
- Acerto vale **10 pontos** e apaga o alvo. Apagar **todos**
  os alvos fecha a tela, com **+50 pontos**.
- **Tiro sem alvo sobre a base** sobe até o topo e custa uma
  vida. **Alvo que escapa pela esquerda** também custa uma
  vida e a tela recomeça.
- **Níveis:** fácil 10 alvos por tela, normal 14, difícil
  18; a rolagem acelera conforme o nível e um pouco a cada
  3 telas fechadas.
- **Cota:** 6 telas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, telas/cota e vidas, os alvos
  restantes (`ALVOS 7/10`) e a tela/rolagem
  (`TELA 2 ROLA 11`).

## Adaptações declaradas

- Do original vêm a tela de alvos rolando da direita para a
  esquerda sobre a base fixa, atirar com uma tecla, ponto
  por acertar letras/asteriscos, apagar todos os alvos e
  perder quando o tiro chega ao topo sem acertar. O “perde a
  partida” virou perda de uma de 3 vidas, no padrão da
  frente; alvo que escapa pela esquerda também custa vida.
- O “qualquer tecla” virou M/fogo ou qualquer direção, só na
  borda de pressionar, com breve espera entre tiros.
- Quantidade de alvos por nível, velocidade de rolagem e
  aceleração, pontos, bônus de tela, níveis, vidas, cota e
  bônus final são acréscimos do padrão da frente.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bombsmash.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bombsmash.wav` / `bombsmash.cas` | `bombsmash-basic.wav` / `bombsmash-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bombsmash-mono.wav` / `bombsmash-mono.cas` | `bombsmash-mono-basic.wav` / `bombsmash-mono-basic.cas` |
| SG6 em blocos | `bombsmash-sg6.wav` / `bombsmash-sg6.cas` | `bombsmash-sg6-basic.wav` / `bombsmash-sg6-basic.cas` |

Na CG6, fundo azul, asteriscos e avisos vermelhos, letras e
grama verdes, base, moldura e placar amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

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
| `bombsmash` | `$2EFB` |
| `bombsmash-basic` | `$30D9` |
| `bombsmash-mono` | `$2EAE` |
| `bombsmash-mono-basic` | `$308C` |
| `bombsmash-sg6` | `$2E75` |
| `bombsmash-sg6-basic` | `$3053` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade, espera o alvo passar sobre a base e atira, fecha a
  cota de 6 telas pelo teclado (com tiro perdido deliberado,
  vida extra na metade e bônus), confere a cota 10, fecha uma
  tela pelo joystick 1 e perde por tiros errados, além de
  pausa, ajuda e Q inerte:
  - CG6: **78/78**;
  - RG6: **79/79** (checagem extra preto sobre branco);
  - SG6: **78/78**.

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
