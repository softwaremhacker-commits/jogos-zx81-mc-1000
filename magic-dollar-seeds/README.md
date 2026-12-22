# Magic Dollar Seeds — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 357 da frente ZX 81 - MC 1000. Jardim visto de
cima: plante as sementes mágicas nos canteiros, regue
duas vezes até nascer a planta de dólar, colha antes do
fim da estação e espante o corvo que come as plantas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ant and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Magic Dollar Seeds**, de **Paul Holmes**, type-in
  **ZX81** (jogo, BASIC);
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1982**, página **89**;
- o índice de type-ins da revista registra Magic Dollar
  Seeds como jogo ZX81 em BASIC nessa página
  (`[G/1/B]`).

Anti-duplicado: slug `magic-dollar-seeds`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Magic
Mountain, Magical Mischief e The Magic Forest são outros
jogos, já convertidos. A pasta reservada
`cogitado-ant-dog/` foi renomeada para
`magic-dollar-seeds/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 colheitas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou joystick 1) anda pelo jardim 20×10 e
  **M** (ou fogo) age na célula do jardineiro:
  - no **canteiro vazio**, planta uma semente
    (começa com 8 sementes);
  - na **semente**, rega e ela vira broto;
  - no **broto**, rega de novo e nasce a **planta de
    dólar madura**;
  - na planta madura, **colhe**: +100 pontos e +1
    semente nova;
  - na **erva daninha**, limpa o terreno (+10);
  - no **poço** (à direita), enche o regador — pisar no
    poço também enche. O regador começa com 4 águas e
    cabe 6; cada rega gasta 1.
- **Pedras** bloqueiam a passagem. O **corvo** voa até a
  planta mais perto (semente, broto ou madura) e a come,
  devolvendo o canteiro vazio; se o jardineiro estiver
  ao lado dele, o corvo foge para o canto.
- Cada **colheita** tem meta de plantas e tempo de
  estação conforme o nível: fácil 3 plantas em ~90 s
  (corvo lento, poucas pedras/ervas), normal 4 em ~70 s
  e difícil 5 em ~50 s (corvo rápido, mais pedras e
  ervas). Fechar a colheita vale 200 pontos; o tempo
  acabar custa uma vida e reinicia a colheita.
- **Cota:** 3 colheitas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, colheitas/cota e vidas; as
  linhas de informação mostram colhidas/meta e tempo
  restante (`COLH 0/3 T90`) e sementes e água
  (`SEM 8 AGUA 4`).

## Adaptações declaradas

- Do original vêm o título, o tema das sementes de dólar
  e o formato de type-in ZX81; o jardim em grade 20×10,
  os 8 canteiros, plantar/regar duas vezes/colher, o
  regador e o poço, sementes e água limitadas, o corvo
  que come plantas e foge do jardineiro, pedras e ervas,
  a meta e o tempo da estação por nível, os níveis, a
  cota de 3/5 colheitas, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo
  curta, recriados sem copiar listagem, arte ou código.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/magic-dollar-seeds.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `magic-dollar-seeds.wav` / `magic-dollar-seeds.cas` | `magic-dollar-seeds-basic.wav` / `magic-dollar-seeds-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `magic-dollar-seeds-mono.wav` / `magic-dollar-seeds-mono.cas` | `magic-dollar-seeds-mono-basic.wav` / `magic-dollar-seeds-mono-basic.cas` |
| SG6 em blocos | `magic-dollar-seeds-sg6.wav` / `magic-dollar-seeds-sg6.cas` | `magic-dollar-seeds-sg6-basic.wav` / `magic-dollar-seeds-sg6-basic.cas` |

Na CG6, jardim verde, canteiros, sementes e plantas
amarelos, jardineiro, ervas e corvo vermelhos e pedras e
poço azuis. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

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
| `magic-dollar-seeds` | `$3A18` |
| `magic-dollar-seeds-basic` | `$3BF6` |
| `magic-dollar-seeds-mono` | `$398E` |
| `magic-dollar-seeds-mono-basic` | `$3B6C` |
| `magic-dollar-seeds-sg6` | `$37FC` |
| `magic-dollar-seeds-sg6-basic` | `$39DA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê canteiros, plantas, sementes e água e anda por BFS
  até plantar, regar e colher — fecha a cota de 3
  colheitas pelo teclado e uma colheita pelo joystick 1,
  além de movimento, Q inerte, pausa, cota 5 e derrota
  pelo fim da estação:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
