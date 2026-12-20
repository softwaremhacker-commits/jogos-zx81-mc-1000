# Dodgem Chomp — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 285 da frente ZX 81 - MC 1000. A cobra faminta
anda sem parar pela pista de pontos, deixando migalhas —
e o monstro vem de frente, tentando ficar na mesma faixa
para engoli-la na colisão.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Vulture”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Dodgem Chomp**, de **Tim Rogers**, de Richmond,
  type-in para **ZX81 16K**;
- publicado na ***ZX Computing***, **agosto/setembro de
  1982**, pp. **90–91**;
- o corpo da edição confere a mecânica: cobra faminta em
  pista oblonga cheia de pontos de comida, andando
  anti-horário sem poder parar nem inverter, deixando
  migalhas no caminho; nas quatro aberturas, muda de
  faixa com as teclas de seta (até quatro faixas por
  abertura); o monstro vem no sentido horário, na mesma
  velocidade, tentando ficar na mesma faixa para a
  colisão de frente, mas só muda uma faixa por abertura;
  sempre há um barril na pista — ponto vale 1, barril
  vale 5 — e, comido o barril, fica um espaço que o
  monstro usa como abertura para mudar de faixa; comidos
  todos os pontos, a cobra passa a comer as migalhas
  deixando pontos, e vice-versa, em teoria para sempre.

Anti-duplicado: slug `dodgem-chomp`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. O **Dodgems** da CDS já convertido é outro
jogo, de outra fonte e outra mecânica. Candidato
descartado por colisão de plataforma: Tourist Trap, da
mesma ZX Computing, é programa de ZX80 (e a versão
posterior, de Spectrum), não ZX81. A pasta reservada
`the-fox-and-the-vulture/` foi renomeada para
`dodgem-chomp/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 voltas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **cobra** anda sozinha, anti-horário, pela pista de
  **4 faixas** retangulares; não para nem inverte. O
  **monstro** vem no sentido horário, na mesma velocidade,
  tentando entrar na sua faixa.
- Nas **aberturas** no meio dos quatro lados, **O/P** e
  **A/Z** mudam a cobra de faixa — segurando a direção,
  ela cruza até as quatro faixas numa abertura só. O
  monstro só muda **uma** faixa por abertura. No joystick
  1, as direções fazem o mesmo.
- **Ponto vale 1, barril vale 5.** Sempre há um barril na
  pista; comido, outro surge e o vão que fica vira uma
  abertura extra, que o monstro também usa. A cobra deixa
  **migalhas**: comidos todos os pontos, ela passa a comer
  as migalhas deixando pontos, e vice-versa.
- **Colisão de frente** com o monstro custa uma vida e
  reposiciona os dois (pista e placar ficam).
- **Nível fácil:** monstro só troca de faixa em aberturas
  alternadas. **Normal:** troca em toda abertura.
  **Difícil:** ritmo mais rápido e o monstro aproveita
  sempre o vão do barril.
- **Cota:** 4 voltas (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, voltas/cota e vidas; a linha de
  informação mostra a fase (pontos ou migalhas), quantos
  faltam e os barris comidos.

## Adaptações declaradas

- Pista própria de 20×10 com 4 faixas retangulares (176
  casas, 175 pontos e o primeiro barril) e aberturas no
  meio dos quatro lados; desenhos próprios. Do original
  vêm a cobra anti-horário que não para nem inverte, as
  migalhas, as quatro aberturas, o monstro horário na
  mesma velocidade mudando só uma faixa por abertura, o
  barril de 5 pontos cujo vão vira abertura e a troca
  pontos/migalhas ao limpar a pista.
- O primeiro barril fica fixo à frente da cobra, na mesma
  faixa; os seguintes surgem em casas sorteadas. A volta é
  contada pelos quatro lados da pista.
- Cota de voltas, níveis de dificuldade, vidas, bônus e o
  reposicionamento após a colisão são acréscimos do padrão
  da frente (no original, a partida termina na colisão e o
  recorde citado é de cerca de 450 pontos).
- Controles do MC-1000 (O/P/A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dodgem-chomp.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dodgem-chomp.wav` / `dodgem-chomp.cas` | `dodgem-chomp-basic.wav` / `dodgem-chomp-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dodgem-chomp-mono.wav` / `dodgem-chomp-mono.cas` | `dodgem-chomp-mono-basic.wav` / `dodgem-chomp-mono-basic.cas` |
| SG6 em blocos | `dodgem-chomp-sg6.wav` / `dodgem-chomp-sg6.cas` | `dodgem-chomp-sg6-basic.wav` / `dodgem-chomp-sg6-basic.cas` |

Na CG6, pista azul, pontos e cobra amarelos, migalhas e
ilha verdes, monstro e barril vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
a arena em dois elementos de altura por casa, para os
pontos não virarem listras.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da pista
  20×10 são redesenhadas; a linha de informação atualiza a
  cada 5 pontos, barril ou troca de fase, para não pesar
  no quadro.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dodgem-chomp` | `$39E5` |
| `dodgem-chomp-basic` | `$3BC3` |
| `dodgem-chomp-mono` | `$3999` |
| `dodgem-chomp-mono-basic` | `$3B77` |
| `dodgem-chomp-sg6` | `$391D` |
| `dodgem-chomp-sg6-basic` | `$3AFB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as faixas da cobra e do monstro e muda de faixa nas
  aberturas para fugir, come o primeiro barril, fecha a
  cota de 4 voltas pelo teclado, colide sem fugir, além de
  pausa, cota 6, níveis normal e difícil e derrota pelo
  joystick 1:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
