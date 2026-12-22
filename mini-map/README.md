# Mini Map — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 331 da frente ZX 81 - MC 1000. O mapa da
Grã-Bretanha vira jogo de geografia: a cidade pedida aparece
no topo da tela e você crava o pino onde acha que ela fica,
com a dica da distância em casas a cada erro.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Serpent”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Mini Map**, de **Steven Lawther**, de Witton Gilbert,
  County Durham, type-in **ZX81 1K**;
- revista ***The Best of Sinclair Programs***, edição de
  **primavera/verão de 1984**, página **94** (sumário na
  coluna ZX-81);
- o corpo da edição confere: o programa desenha na tela o
  mapa da **Inglaterra, Escócia e País de Gales**, útil por
  si só para geografia ou como rotina dentro de um programa
  maior em máquina de 16K.

Anti-duplicado: slug `mini-map`, título e variantes
(`minimap`, `mini map`) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados: Timeslide (já convertido na
sequência 279), Lace Maker (já convertido), Cave Conflict e
Bug Fever (o corpo da edição prova que são de Spectrum,
apesar do sumário). A pasta reservada
`cogitado-crow-serpent/` foi renomeada para `mini-map/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 mapas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o cursor em cruz sobre o mapa 20×10 da
  Grã-Bretanha; **M** (ou fogo) crava o pino. No joystick 1,
  as direções e o fogo fazem o mesmo.
- A cidade pedida aparece no topo (ex.: `SOUTHAMPTON`), com
  `CIDADES 2/5 T3`: cidades achadas no mapa e tentativas
  restantes. São **15 cidades** sorteadas sem repetição:
  Aberdeen, Glasgow, Edimburgo, Newcastle, York, Leeds,
  Manchester, Liverpool, Birmingham, Norwich, Cardiff,
  Bristol, Londres (a capital, marcada no mapa), Southampton
  e Plymouth.
- **Exato vale 100** e **vizinho** (distância 1) **vale 50**,
  contando como achada. Errar mostra a **distância em casas**
  (`PERTO 2 CASAS T2`, `LONGE 7 CASAS T1`) e consome uma das
  **3 tentativas**; esgotar as 3 revela a cidade, custa uma
  vida e pula para a próxima — e o mapa fica incompleto.
- **Nível:** 5 cidades por mapa no fácil, 7 no normal, 9 no
  difícil. Completar o mapa vale 200 mais 20 por vida.
- **Cota:** 2 mapas completos (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mapas/cota e vidas.

## Adaptações declaradas

- O original era só o desenho do mapa: cidade pedida, cursor,
  pino, dica de distância, tentativas, vidas, níveis, cota,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o mapa da Inglaterra,
  Escócia e País de Gales e o uso como geografia.
- O contorno é estilizado na grade 20×10 e as posições das
  cidades são aproximadas a essa grade.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mini-map.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mini-map.wav` / `mini-map.cas` | `mini-map-basic.wav` / `mini-map-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mini-map-mono.wav` / `mini-map-mono.cas` | `mini-map-mono-basic.wav` / `mini-map-mono-basic.cas` |
| SG6 em blocos | `mini-map-sg6.wav` / `mini-map-sg6.cas` | `mini-map-sg6-basic.wav` / `mini-map-sg6-basic.cas` |

Na CG6, terra verde sobre mar azul, cursor e cidades achadas
amarelos, capital amarela vazada, textos amarelos e vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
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
| `mini-map` | `$3380` |
| `mini-map-basic` | `$355E` |
| `mini-map-mono` | `$3318` |
| `mini-map-mono-basic` | `$34F6` |
| `mini-map-sg6` | `$3341` |
| `mini-map-sg6-basic` | `$351F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  cidade pedida, move o cursor até as coordenadas dela e
  crava o pino — fecha a cota de 2 mapas pelo teclado e um
  mapa pelo joystick 1, além de pino longe, Q inerte, pausa,
  cota 3 e derrota por vidas zeradas cravando longe:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
