# Cramp — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 329 da frente ZX 81 - MC 1000. O nadador cruza a
raia alternando os braços — mas cada braço errado, a fadiga e
a demora fazem a cãibra subir. Se a barra encher, ele afunda.

## Origem e troca declarada

O cogitado reservado da sequência era **“Zeus and the
Waggoner”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Cramp**, type-in da revista ***Sinclair Programs***,
  edição de **setembro/outubro de 1982**, página **37**, pelo
  sumário da edição; autor não localizado nas fontes
  consultadas e o corpo da página não tem OCR legível na
  cópia do archive.org;
- a plataforma foi confirmada por exclusão: o índice
  Spectrum do Type Fantastic lista os programas Spectrum da
  edição (Clearance p. 35, Generate/Graphic Generator p. 38,
  Amaze p. 40, Cube Rotate p. 50, entre outros) e Cramp não
  consta dele — como Tombola, p. 36 da mesma edição, já
  convertido nesta frente como type-in ZX81.

Anti-duplicado: slug `cramp`, título e a fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados nesta busca: Cribboard (*Sinclair
Programs*, julho/agosto de 1982, p. 20) foi reivindicado por
outro conversor da mesma sequência 329; o “Fire Brigade” do
sumário daquela edição é o Fire Escape da p. 28, já
convertido; Cover the Box (p. 42) é o jogo Shut the Box, já
convertido; e Two-Stroke Engine (*Sinclair Programs*,
novembro de 1983, p. 54) é programa Spectrum no corpo da
edição, apesar de constar da coluna ZX-81 do sumário. A pasta
reservada `cogitado-zeus-waggoner/` foi renomeada para
`cramp/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 travessias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de informação mostra a raia (metros e braçadas
  feitas/total) e o braço da vez com a cãibra atual/máxima —
  por exemplo, “O CAIBRA 0/6” pede o braço **O**. Alterne
  **O/P** (joystick: esquerda/direita) para nadar até a
  parede da meta. O braço erguido do nadador também indica a
  vez.
- **Braço errado** sobe a cãibra em 2 e não avança. A cada 8
  braçadas certas, a **fadiga** sobe a cãibra em 1. Ficar
  **parado** por cerca de 8 segundos também sobe 1. Se a
  cãibra encher a barra, o nadador afunda e custa uma vida.
- **A/Z** (joystick: cima/baixo) bate perna e alivia 1 de
  cãibra, com uma pequena espera entre usos. **M** (ou fogo)
  respira: alivia 2 de cãibra, mas recua uma braçada.
- **Níveis:** fácil, 12 braçadas em 25 m e cãibra até 8;
  normal, 18 braçadas em 50 m e cãibra até 6; difícil, 26
  braçadas em 75 m e cãibra até 4.
- **Pontos:** travessia vale 100 mais 10 por ponto de cãibra
  que sobrar.
- **Cota:** 6 travessias (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, travessias/cota e vidas.

## Adaptações declaradas

- Do original vem o título — a cãibra como ameaça. A forma de
  jogo — travessia da raia alternando os braços, braço errado
  e fadiga subindo a cãibra, pernada e respiro aliviando,
  níveis, vidas, pontos e bônus — é recriação do padrão da
  frente para partida solo curta, sem descrição pública da
  mecânica original localizada.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cramp.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cramp.wav` / `cramp.cas` | `cramp-basic.wav` / `cramp-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cramp-mono.wav` / `cramp-mono.cas` | `cramp-mono-basic.wav` / `cramp-mono-basic.cas` |
| SG6 em blocos | `cramp-sg6.wav` / `cramp-sg6.cas` | `cramp-sg6-basic.wav` / `cramp-sg6-basic.cas` |

Na CG6, piscina verde com raias amarelas, nadador vermelho,
paredes vermelhas e textos vermelhos e amarelos sobre azul.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só o nadador, a barra da cãibra e as
  linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cramp` | `$2C20` |
| `cramp-basic` | `$2DFE` |
| `cramp-mono` | `$2C46` |
| `cramp-mono-basic` | `$2E24` |
| `cramp-sg6` | `$2CFE` |
| `cramp-sg6-basic` | `$2EDC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  alterna os braços pela vez indicada, erra o braço de
  propósito, alivia com perna e respiro, fecha a cota de 6
  pelo teclado e uma travessia pelo joystick 1, além de
  cãibra por ficar parado, pausa, cota 10, níveis e derrota
  pela cãibra cheia:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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
