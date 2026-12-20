# Numerology — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 276 da frente ZX 81 - MC 1000. Soletre o nome na
arena recolhendo as letras na ordem, some os valores das
letras e escolha o cartão com o número reduzido, desviando
das sombras que perseguem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Numerology**, de **Gary Nugent**, type-in **ZX81**;
- revista ***ZX Computing***, edição de **fevereiro/março de
  1983**, páginas **13–15**;
- a descrição pública confirma: digitar o nome de um amigo e
  o ZX81 conta um pouco mais sobre ele, pela numerologia do
  nome.

Anti-duplicado: slug `numerology`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por o corpo da edição provar que são de Spectrum,
não ZX81, incluíram Letter Box, Oil Post, Earth Defence,
Ladders, Deer Hunt e Banana Leap. A pasta reservada
`the-wolf-and-the-lion/` foi renomeada para `numerology/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 nomes), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** anda para esquerda/direita, **A/Z** para cima/baixo
  e **M** (ou fogo) lança uma luz. No joystick 1, as direções
  e o fogo fazem o mesmo.
- A arena é 20×10 com muros. O nome da rodada aparece no
  placar (`ANA A LUZ 9`): recolha a **letra-alvo** (amarela,
  sublinhada) na ordem do nome, por **+50** cada. Os valores
  são A=1 … I=9, J=1 … R=9, S=1 … Z=8.
- Ao completar o nome, surgem **4 cartões** nos cantos com
  dígitos: pise no cartão do **número reduzido** da soma
  (some os dígitos até restar 1–9; ANA = 1+5+1 = 7) por
  **+100** e o nome conta para a cota. Cartão errado custa
  uma vida. Na SG6, os dígitos dos cartões aparecem no placar
  na ordem dos cantos (esquerda-cima, direita-cima,
  esquerda-baixo, direita-baixo).
- As **sombras** (vermelhas) perseguem o herói. O contato
  tira HP conforme o nível e a sombra fica atordoada um
  tempo; HP zerado custa uma vida (a vida nova repõe o HP e
  dá +4 luzes).
- A **luz** é um projétil teleguiado que persegue a sombra
  mais perto e a mata por **+50**; as luzes são limitadas
  (começa com 8).
- A **vela** (verde) aparece de tempos em tempos: pegá-la cura
  **+8 HP** (até 30) e repõe **+2 luzes**, por **+25** pontos.
- Níveis: fácil tem 2 sombras lentas, normal 3 e difícil 4
  rápidas, e o dano do contato cresce com o nível.
- **Cota:** 6 nomes (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, nomes/cota, vidas e HP, além do
  nome, da letra-alvo e das luzes restantes.

## Adaptações declaradas

- A arena 20×10 com muros, os 8 nomes soletráveis, a coleta
  de letras na ordem, os 4 cartões de dígito, as sombras, a
  luz teleguiada, a vela, níveis, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente; do original vêm a
  numerologia do nome digitado e a ideia de revelar algo
  sobre a pessoa pelo número do nome.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/numerology.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `numerology.wav` / `numerology.cas` | `numerology-basic.wav` / `numerology-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `numerology-mono.wav` / `numerology-mono.cas` | `numerology-mono-basic.wav` / `numerology-mono-basic.cas` |
| SG6 em blocos | `numerology-sg6.wav` / `numerology-sg6.cas` | `numerology-sg6-basic.wav` / `numerology-sg6-basic.cas` |

Na CG6, sala azul, herói, letra e cartões amarelos, sombras
vermelhas e muros/vela verdes. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, herói/letra/cartões/luz amarelos,
sombras vermelhas, muros azuis e vela verde em blocos sobre
fundo preto, com o placar também em blocos.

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
| `numerology` | `$3DD5` |
| `numerology-basic` | `$3FB3` |
| `numerology-mono` | `$3D83` |
| `numerology-mono-basic` | `$3F61` |
| `numerology-sg6` | `$3C57` |
| `numerology-sg6-basic` | `$3E35` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que lê
  a grade e as posições do herói/letra/cartões/sombras, mata
  com a luz, pega a vela que cura, soletra a cota de nomes e
  escolhe o cartão certo pelo teclado e um nome pelo
  joystick 1, além de cartão errado, combate até perder vida,
  pausa, cota 10 e derrota:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
