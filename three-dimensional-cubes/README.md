# Three-Dimensional Cubes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 336 da frente ZX 81 - MC 1000. A oficina desenha
um cubo modelo pontilhado e o jogador ajusta as quatro
medidas do seu cubo — largura, profundidade, inclinação e
altura — até igualar o modelo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Eagle and the
Hare”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ainda não convertido:

- **Three-Dimensional Cubes on the ZX81**, de **Luc De
  Jaeger**, de Slotendries, Bélgica, type-in **ZX81** da
  revista ***ZX Computing***, **dezembro de 1982/janeiro
  de 1983**, **p. 37**;
- o corpo da edição confere a mecânica: o programa pede os
  quatro pontos angulares da face superior do cubo e a
  altura, e desenha a representação tridimensional com
  PLOT na tela do ZX81, com uma “folha de coordenadas” da
  tela de TV feita pelo autor.

Anti-duplicado: slug `three-dimensional-cubes`, título e
variantes com/sem hífen foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres,
assim como a fonte revista+edição+página. No caminho,
**Space War** (Sinclair Programs, novembro de 1983, p. 35)
e **Anti-Missile Defence** (Sinclair Programs, dezembro
de 1983, p. 21) foram descartados: no corpo das edições
são programas do Spectrum, não do ZX81. A pasta reservada
`cogitado-eagle-hare/` foi renomeada para
`three-dimensional-cubes/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 cubos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra o **cubo modelo** em vermelho pontilhado
  e o **seu cubo** em azul (preto na RG6/SG6), a folga do
  nível, as chances restantes, o tempo e os erros
  (E0/3 a E2/3). As quatro medidas ficam em cartões 2x2 —
  **LAR** largura, **PRO** profundidade, **INC**
  inclinação e **ALT** altura — com moldura vermelha na
  medida escolhida. **A/Z** escolhe a medida, **O/P**
  diminui/aumenta o valor e **M** (ou fogo) confirma o
  cubo. No joystick 1, as direções e o fogo fazem o mesmo.
- Confirmar com as quatro medidas dentro da **folga** do
  nível fecha o cubo. Confirmar fora mostra uma seta em
  cada medida — **+** aumente, **-** diminua, **=** já está
  exata — e gasta uma tentativa, com nova chance no mesmo
  cubo. Na **terceira errada**, ou quando o **tempo
  esgota**, as medidas do modelo são reveladas no quadro
  e custa uma vida.
- **Níveis:** fácil, folga de 2 em cada medida, faixas
  estreitas e 45 segundos; normal, folga de 1 e 60
  segundos; difícil, medidas exatas, faixas largas e 75
  segundos.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 cubos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cubos/cota e vidas.

## Adaptações declaradas

- Do original vêm a ideia e os dados de entrada: os quatro
  pontos da face superior e a altura que definem o cubo
  desenhado. Aqui esses dados viram quatro medidas
  ajustáveis (largura, profundidade, inclinação e altura),
  no mesmo espírito, desenhadas em escala para caber no
  quadro do MC-1000.
- A forma de jogo — o computador sorteia o cubo modelo em
  vez de o desenhista digitar os pontos, o jogador ajusta
  as medidas até igualar o modelo pontilhado, folga por
  nível, setas de dica, tempo por cubo, vidas, pontos e
  bônus — é acréscimo do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/three-dimensional-cubes.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `three-dimensional-cubes.wav` / `three-dimensional-cubes.cas` | `three-dimensional-cubes-basic.wav` / `three-dimensional-cubes-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `three-dimensional-cubes-mono.wav` / `three-dimensional-cubes-mono.cas` | `three-dimensional-cubes-mono-basic.wav` / `three-dimensional-cubes-mono-basic.cas` |
| SG6 em blocos | `three-dimensional-cubes-sg6.wav` / `three-dimensional-cubes-sg6.cas` | `three-dimensional-cubes-sg6-basic.wav` / `three-dimensional-cubes-sg6-basic.cas` |

Na CG6, céu azul, quadro amarelo com o modelo vermelho
pontilhado e o cubo do jogador azul, cartões amarelos de
moldura verde (vermelha na medida escolhida) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só o quadro do cubo, o cartão da
  medida ajustada, a barra do tempo e as linhas de
  informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `three-dimensional-cubes` | `$38D1` |
| `three-dimensional-cubes-basic` | `$3AAF` |
| `three-dimensional-cubes-mono` | `$38EF` |
| `three-dimensional-cubes-mono-basic` | `$3ACD` |
| `three-dimensional-cubes-sg6` | `$39AB` |
| `three-dimensional-cubes-sg6-basic` | `$3B89` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as medidas do modelo, ajusta as quatro medidas do
  jogador até igualar, erra confirmações de propósito
  conferindo as setas, fecha a cota de 6 pelo teclado,
  joga uma rodada pelo joystick 1, acerta no difícil
  (folga zero) e perde as vidas confirmando cubos fora da
  folga, além de pausa, cota 10 e níveis:
  - CG6: **115/115**;
  - RG6: **116/116** (checagem extra preto sobre branco);
  - SG6: **115/115**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
