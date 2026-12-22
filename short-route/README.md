# Short-Route — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 607 da frente ZX 81 - MC 1000, fila A. O carro
cruza o mapa deixando estrada atrás de si: passe sobre
todos os obstáculos e limpe a rota antes que o tempo
proporcional acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Durangomen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem
jogo localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81/TS1000 confirmado ainda
não convertido:

- **Short-Route**, type-in da revista ***Synchro-Sette***,
  **vol. 3, nº 5, maio de 1984**, seção **This Month's
  Programs** (revista de assinatura para TS-1000 / ZX-81);
- o corpo da edição confere a mecânica: depois de discutir
  a rota mais curta entre cidades, o jogo desafia mover o
  cursor por uma grade e **remover todos os obstáculos**
  num tempo dado, **proporcional ao número de obstáculos**;
  quanto menos obstáculos, mais difícil completar a viagem
  no tempo. Não é Spectrum nem ZX80.

Anti-duplicado: slug `short-route`, título, variantes com e
sem hífen e fonte revista+edição+seção foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 607 e 608
reconferidas antes de finalizar — livres (a pasta homônima
que surgiu na 608 foi sinalizada ao coordenador, que
determinou manter esta da 607 e trocar a da 608). A pasta
reservada `cogitado-durangomen-apprentice-rat/` foi
renomeada para `short-route/` logo após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 rotas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O **carro** parte da esquerda de uma grade 20×10 com
  **obstáculos** vermelhos e três **cidades** amarelas.
  **O/P** e **A/Z** movem o carro (ou as direções do
  joystick 1); passar sobre um obstáculo o remove e vale
  **+10**, e o caminho vira **estrada** verde. Cidade vale
  **+25** de bônus, sem ser obrigatória.
- **Nível (A):** fácil 12 obstáculos a 4 s cada (48 s),
  normal 9 a 3 s (27 s), difícil 6 a 2 s (12 s) — menos
  obstáculos, menos tempo, como no original. Limpar a rota
  vale **+50** mais os segundos restantes; o tempo
  esgotado custa uma vida.
- **Cota:** 6 rotas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rotas/cota e vidas; as linhas de
  informação mostram tempo e obstáculos restantes
  (`TEMPO 46 FALTA9`, `OBSTACULOS 9`, `CIDADES 0/3`).

## Adaptações declaradas

- Do original vêm o cursor movido pela grade, remover
  todos os obstáculos e o tempo proporcional ao número de
  obstáculos, mais difícil com menos obstáculos.
- O carro com rastro de estrada, as cidades-bônus (do tema
  da rota entre cidades da introdução), pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/short-route.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `short-route.wav` / `short-route.cas` | `short-route-basic.wav` / `short-route-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `short-route-mono.wav` / `short-route-mono.cas` | `short-route-mono-basic.wav` / `short-route-mono-basic.cas` |
| SG6 em blocos | `short-route-sg6.wav` / `short-route-sg6.cas` | `short-route-sg6-basic.wav` / `short-route-sg6-basic.cas` |

Na CG6, mapa azul, carro e cidades amarelos, obstáculos
vermelhos e estrada verde. Na RG6, desenho preto sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `short-route` | `$3013` |
| `short-route-basic` | `$31F1` |
| `short-route-mono` | `$2FA2` |
| `short-route-mono-basic` | `$3180` |
| `short-route-sg6` | `$2F76` |
| `short-route-sg6-basic` | `$3154` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e obstáculos da grade, limpa 6 rotas pelo teclado
  até a cota (com vida extra na metade), deixa o tempo
  esgotar no difícil, além de pausa, cota 10 e rota limpa
  e derrota pelo joystick 1:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
