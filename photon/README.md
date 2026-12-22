# Photon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 608 da frente ZX 81 - MC 1000, fila A. Uma
partícula de luz ricocheteia dentro da caixa de espelhos
deixando rastro: dirija o rumo e pegue todos os cristais
antes do tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Glenwoodspringsmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado ainda não
convertido:

- **Photon**, programa da revista-cassete ***Synchro-Sette***,
  **fita de novembro de 1983**, seção **This Month's
  Programs**, páginas **3–6** (revista de assinatura para
  Sinclair ZX-81 / TS-1000);
- o corpo da edição confere a mecânica: uma caixa retangular
  com quatro superfícies internas de **espelho** e uma única
  **partícula de luz** ricocheteando nelas, deixando o
  **rastro** do caminho para o observador, com rotina em
  linguagem de máquina para os gráficos parados e em
  movimento. Não é Spectrum nem ZX80.

Anti-duplicado: slug `photon`, título e fonte
revista+edição+página foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 607 e 608
reconferidas antes de finalizar — livres. A primeira escolha
de substituto, Short-Route (mesma edição), foi abandonada por
colisão com a sequência 607, que também o converteu; o
conteúdo local foi apagado e a pasta renomeada para
`photon/` logo após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 caixas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O **fóton** anda sozinho pela caixa 16×8 e **ricocheteia**
  nas paredes de espelho, deixando **rastro** por onde passa.
  **O/P/A/Z** (ou as direções do joystick 1) dirige o rumo
  do fóton. Passar por um **cristal** (bloco vermelho) pega o
  cristal e vale **+20**.
- Pegar todos os cristais fecha a caixa: **+50** mais **+5
  por segundo restante**. O tempo acabar custa uma vida.
- Os cristais sobem de **7 a 12** por caixa e o tempo é
  proporcional à quantidade. Nível (A): tempo de 90/70/50
  quadros por cristal e fóton mais rápido conforme
  fácil/normal/difícil.
- **Cota:** 6 caixas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, caixas/cota e vidas; a linha de
  informação mostra caixa, cristais que faltam e tempo
  (`R1 FALTAM 4 T17`).

## Adaptações declaradas

- Do original vêm a caixa de espelhos, a partícula de luz
  ricocheteando e o rastro do caminho. Para virar partida
  jogável, o jogador dirige o rumo do fóton (percurso
  ortogonal na grade, em vez da trajetória livre da
  demonstração) e precisa passar pelos cristais antes do
  tempo; cristais, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/photon.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `photon.wav` / `photon.cas` | `photon-basic.wav` / `photon-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `photon-mono.wav` / `photon-mono.cas` | `photon-mono-basic.wav` / `photon-mono-basic.cas` |
| SG6 em blocos | `photon-sg6.wav` / `photon-sg6.cas` | `photon-sg6-basic.wav` / `photon-sg6-basic.cas` |

Na CG6, fundo azul, cristais e informações em vermelho,
fóton, rastro e textos em amarelo, grade em verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a célula anterior do fóton, a
  célula nova (rastro/cristal) e as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `photon` | `$2967` |
| `photon-basic` | `$2B45` |
| `photon-mono` | `$298D` |
| `photon-mono-basic` | `$2B6B` |
| `photon-sg6` | `$2A11` |
| `photon-sg6-basic` | `$2BEF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  cristais da grade e dirige o fóton até cada um — fecha a
  cota de 6 caixas pelo teclado e uma caixa pelo joystick 1,
  além de ricochete/Q inerte, pausa, cota 10 e derrota pelo
  tempo esgotado:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
