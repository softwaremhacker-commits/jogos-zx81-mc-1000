# Loadstones — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 575 da frente ZX 81 - MC 1000. A bola cai do topo
atraída pela pedra-ímã no chão: mova os blocos para bloquear
o caminho dela e não deixe a bola tocar a pedra três vezes.

## Origem e troca declarada

O cogitado reservado da sequência era **“Merlinmen
Apprentice Rat”**, nome gerado sem sentido. Não foi localizada
edição ZX81/TS1000 confirmada desse título. Pela regra de
troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Loadstones**, type-in **ZX81 16K**, de **Luuk Hilhorst**,
  de Assendelft, na Holanda;
- revista ***Sinclair Programs***, edição de **julho de
  1984**, página **36** (no sumário, “Load Stones”);
- o corpo da edição confere a mecânica: a bola cai do topo
  da tela atraída pela pedra-ímã (loadstone) no fundo; com
  as teclas 5 e 8 o jogador move os blocos pretos para
  bloquear o caminho da bola; se a bola alcançar a pedra
  três vezes, o jogo termina.

Anti-duplicado: slug `loadstones`, título, variantes
`load-stones`/`load stones` e fonte revista+edição+página
foram conferidos nos três catálogos, em `repo/` e em todas
as pastas `sequencia-*/` das três faixas — livres.
Candidatos descartados na mesma edição: Satellite Collector
(já convertido, apesar de o sumário dizer “Satellite
Collection”), Safari, Dinosaur Muncher e Dalek Raid (o corpo
da edição prova que são de Spectrum, apesar do sumário). A
pasta reservada `cogitado-merlinmen-apprentice-rat/` foi
renomeada para `loadstones/` logo ao decidir o substituto,
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 18 defesas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move os blocos para a esquerda/direita (no joystick
  1, esquerda/direita). Os blocos formam duas fileiras
  desencontradas de largura 5, logo acima do chão.
- **M** (ou fogo) acelera a queda da bola enquanto segurado;
  defesa com a bola acelerada vale o dobro.
- A bola nasce no topo e cai fileira a fileira; o **ímã** da
  pedra desvia a bola para o centro, com força crescente
  perto do chão e nos níveis mais altos.
- **Pontos:** bola bloqueada nos blocos vale **+10** (**+20**
  acelerada); bola que cai no chão fora da pedra vale **+5**.
  Bola que toca a pedra tira uma vida — são **3 vidas**, as
  três chegadas do original.
- **Nível (A):** queda de 14/10/7 quadros por fileira e ímã
  base de 20/35/50% conforme fácil/normal/difícil.
- **Cota:** 12 defesas (padrão) ou 18. Na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, defesas/cota e vidas; as linhas de
  informação mostram nível e número da bola (`FACIL BOLA 3`)
  e defesas restantes e toques na pedra (`FALTAM 10 P0`).

## Adaptações declaradas

- Os blocos pretos do type-in viraram duas fileiras
  desencontradas de largura 5 que se movem juntas; a pedra
  ocupa o centro do chão.
- O ímã com desvio probabilístico crescente, a defesa no
  chão fora da pedra (+5), a aceleração por M/fogo com
  defesa em dobro, níveis, cota de 12/18 defesas, vida extra
  na metade, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm a bola que
  cai atraída pela pedra-ímã, os blocos móveis que bloqueiam
  o caminho e o fim após três chegadas à pedra.
- Controles do MC-1000 (O/P, M ou joystick 1) no lugar das
  teclas 5/8 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/loadstones.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `loadstones.wav` / `loadstones.cas` | `loadstones-basic.wav` / `loadstones-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `loadstones-mono.wav` / `loadstones-mono.cas` | `loadstones-mono-basic.wav` / `loadstones-mono-basic.cas` |
| SG6 em blocos | `loadstones-sg6.wav` / `loadstones-sg6.cas` | `loadstones-sg6-basic.wav` / `loadstones-sg6-basic.cas` |

Na CG6, céu azul, blocos vermelhos, bola, paredes, estrelas
e textos amarelos, pedra e chão verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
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
| `loadstones` | `$2DD4` |
| `loadstones-basic` | `$2FB2` |
| `loadstones-mono` | `$2D94` |
| `loadstones-mono-basic` | `$2F72` |
| `loadstones-sg6` | `$2E2F` |
| `loadstones-sg6-basic` | `$300D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto defensor
  que lê a coluna da bola e a posição dos blocos e desliza os
  blocos para cobrir a bola — fecha a cota de 12 defesas pelo
  teclado e defende pelo joystick 1, além de Q inerte, metade
  da cota com vida extra, pausa, cota 18 e derrota no difícil
  com os blocos longe do centro e a queda acelerada, até a
  bola tocar a pedra três vezes:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
