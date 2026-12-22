# Stranded — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 581 da frente ZX 81 - MC 1000. Náufrago numa ilha:
pegue os itens de sobrevivência, fuja do caranguejo que
persegue você e sinalize na jangada antes de a maré acabar
com o tempo — o tubarão cruza o mar e rouba 5 s.

## Origem e troca declarada

O cogitado reservado da sequência era **“Gearhartmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um clássico ZX81 confirmado ainda não
convertido:

- **Stranded**, de **Andrew Turner**, type-in para **ZX81**
  na revista ***ZX Computing***, **fevereiro/março de 1985**,
  **p. 95** (a listagem é indicada à p. 98 no índice de
  type-ins da revista);
- o corpo da edição foi conferido no texto digitalizado: o
  sumário anuncia “Stranded 95 — Get involved in an exciting
  Adventure with your ZX81”, ou seja, aventura para o ZX81,
  não para o Spectrum — a armadilha clássica das revistas da
  época foi evitada conferindo o sumário e o índice de
  type-ins ZX80/81, que classifica o programa como ZX81.

Anti-duplicado: slug `stranded`, título e fonte+edição+página
foram conferidos nos três catálogos da frente, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. Candidato descartado por colisão de
fonte: **ZX Bingo** (ZX Computing, dez/1984–jan/1985, p. 47) é
o mesmo type-in já convertido como **Mini Bingo** na sequência
553. A pasta reservada `cogitado-gearhartmen-apprentice-rat/`
foi renomeada para `stranded/` imediatamente ao decidir o
substituto, e as pastas das sequências 581 e 582 foram
reconferidas antes de finalizar — sem slug igual de outro
conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 resgates), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Você é o náufrago na praia, à esquerda da ilha; a **jangada**
  fica à direita. **O/P** e **A/Z** andam pela areia (palmeiras,
  pedras e água bloqueiam); no joystick 1, as direções fazem o
  mesmo.
- Pegue todos os **itens azuis** da ilha e vá à jangada:
  **M** (ou fogo) junto dela **sinaliza** e completa o resgate.
  Sinalizar sem todos os itens não sai da ilha.
- **Nível fácil:** 3 itens, 30 s por ilha. **Normal:** 4 itens,
  25 s. **Difícil:** 5 itens, 20 s e caranguejo mais rápido.
  São três mapas de ilha que se alternam a cada resgate.
- O **caranguejo** persegue você pela areia; se ele encostar,
  custa uma vida e você volta ao ponto de partida da praia
  (os itens já pegos ficam). A **maré** é o relógio: se o tempo
  acabar, custa uma vida e a ilha recomeça.
- O **tubarão** cruza o mar no topo de tempos em tempos (aviso
  “TUBARAO VEM!”); ao completar a travessia, a maré rouba
  **5 s** do relógio. Na jangada o caranguejo não entra — é o
  refúgio enquanto o tubarão passa.
- Item vale **50** pontos; resgate vale **100 + segundos
  restantes**. **Cota:** 3 resgates (padrão) ou 5. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, resgates/cota e vidas, o tempo da
  maré e os itens pegos (`TEMPO 30 IT 0/3`).

## Adaptações declaradas

- Do original vêm o título, a premissa de aventura de náufrago
  no ZX81 e a fonte; ilha, itens, caranguejo perseguidor,
  tubarão que rouba tempo, jangada com sinal, mapas, pontos,
  vidas, cota e bônus são a recriação no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/stranded.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stranded.wav` / `stranded.cas` | `stranded-basic.wav` / `stranded-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stranded-mono.wav` / `stranded-mono.cas` | `stranded-mono-basic.wav` / `stranded-mono-basic.cas` |
| SG6 em blocos | `stranded-sg6.wav` / `stranded-sg6.cas` | `stranded-sg6-basic.wav` / `stranded-sg6-basic.cas` |

Na CG6, mar azul, areia e itens em destaque amarelo/azul,
palmeiras verdes, pedras, caranguejo e jangada vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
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
| `stranded` | `$3ACF` |
| `stranded-basic` | `$3CAD` |
| `stranded-mono` | `$3A67` |
| `stranded-mono-basic` | `$3C45` |
| `stranded-sg6` | `$372C` |
| `stranded-sg6-basic` | `$390A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que navega
  pela ilha, pega item, espera o tubarão roubar tempo na
  jangada, perde vida para o caranguejo, fecha a cota de 3
  resgates pelo teclado, deixa a maré esgotar o tempo, além de
  pausa, cota 5, nível difícil, resgate e derrota pelo
  joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
