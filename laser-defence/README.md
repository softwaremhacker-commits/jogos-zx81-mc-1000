# Laser Defence — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 359 da frente ZX 81 - MC 1000. Drones descem em
ziguezague sobre a base: ande com o canhão laser pelas 10
colunas, abata os drones com o feixe, desvie das bombas e
não deixe o laser superaquecer.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Miller and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Laser Defence**, type-in **ZX81 1K** de **Rickaby e
  Crowley**, na seção **The 1K Corral**;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1984**, página **105**;
- o índice de type-ins da revista classifica o programa como
  jogo ZX81 em BASIC, e o corpo da edição traz a seção
  “1K ZX81 GAMES” na mesma página dos já convertidos Grass
  Snake e Emergency — não é Spectrum nem ZX80.

Anti-duplicado: slug `laser-defence`, título, variante
`laser-defense` e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados: Fire Brigade (o
sumário da Sinclair Programs de julho/agosto de 1982 chama
assim o Fire Escape do corpo da edição, já convertido),
Cover the Box (é o Shut the Box, já convertido), Air Raid
(já convertido como Air-Raid, de outra fonte) e Earth
Attack, Treasure Trail e Graphical Golf (Spectrum no corpo
da edição). A pasta reservada `cogitado-miller-dog/` foi
renomeada para `laser-defence/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 drones), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o canhão pelas **10 colunas** e **M** (ou
  fogo) dispara o feixe laser na coluna do canhão, atingindo
  o drone mais baixo daquela coluna. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Drones:** o comum desce em ziguezague e vale **50**; o
  **rápido** (verde) desce mais depressa e vale **75**; o
  **blindado** (amarelo, a partir do 4º drone da cota) leva
  **2 tiros** — o primeiro racha a blindagem e vale 10.
- Os drones soltam **bombas**: bomba que acerta o canhão
  custa uma vida; bomba que cai na base tira **20 pontos**.
  Drone que **pousa** também custa uma vida, assim como
  deixar o **prazo** da onda esgotar (120/100/80 segundos
  conforme o nível).
- **Calor:** cada tiro esquenta o laser; com o calor no
  máximo ele trava até esfriar de todo. A linha de informação
  mostra quantos faltam para a cota e o calor (`FALTAM 12
  CAL0`), além da onda e do prazo (`ONDA 1 T118`).
- **Cota:** 12 drones (padrão) ou 20. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, drones/cota e vidas.

## Adaptações declaradas

- Do type-in de 1K vêm o título, a defesa a laser e a base;
  as 10 colunas, os três tipos de drone, as bombas, o calor
  do laser, o prazo por onda, os níveis, a cota de 12/20,
  as vidas, os pontos e o bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/laser-defence.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `laser-defence.wav` / `laser-defence.cas` | `laser-defence-basic.wav` / `laser-defence-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `laser-defence-mono.wav` / `laser-defence-mono.cas` | `laser-defence-mono-basic.wav` / `laser-defence-mono-basic.cas` |
| SG6 em blocos | `laser-defence-sg6.wav` / `laser-defence-sg6.cas` | `laser-defence-sg6-basic.wav` / `laser-defence-sg6-basic.cas` |

Na CG6, céu azul com estrelas amarelas, drones vermelhos,
blindados amarelos, rápidos e solo verdes, canhão vermelho.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×8
  e os drones/bombas que mudam são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `laser-defence` | `$37B7` |
| `laser-defence-basic` | `$3995` |
| `laser-defence-mono` | `$37A2` |
| `laser-defence-mono-basic` | `$3980` |
| `laser-defence-sg6` | `$3836` |
| `laser-defence-sg6-basic` | `$3A14` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que mira
  no drone mais baixo, gerencia o calor e foge das bombas —
  fecha a cota de 12 pelo teclado e abate pelo joystick 1,
  além de pausa, cota 20 e derrota por pouso/bomba/prazo:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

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
