# Intelligent Animal — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 347 da frente ZX 81 - MC 1000. A coruja sábia
pergunta “sim ou não?” sobre o animal secreto, o corvo cruza
o céu para roubar seu tempo, e você escolhe o animal certo
entre quatro cartões antes que o relógio acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Owl and the
Raven”** (fábula de Esopo, conferido livre no catálogo).
Não foi localizada edição ZX81/TS1000 confirmada desse
título — as buscas só retornaram a fábula e páginas genéricas
de ZX81. Pela regra de troca da frente, ele foi substituído
por um clássico/type-in ZX81 confirmado ainda não convertido:

- **Intelligent Animal**, de **C. A. Wilson**, type-in para
  **ZX-81** publicado na revista ***Your Computer***,
  **vol. 3, nº 9, setembro de 1983, pp. 151–152** (a listagem
  pública de type-ins da revista confere máquina, autor e
  páginas).

Anti-duplicado: título e slug `intelligent-animal` conferidos
no catálogo `CATALOGO-ZX81.md`, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia/slug com
e sem hífen e títulos relacionados — livres. A pasta
reservada `cogitado-owl-raven/` foi renomeada para
`intelligent-animal/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da tradição pública do jogo
de adivinhar o animal por perguntas de sim/não, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada esconde um **animal secreto** (silhueta no
  centro, entre a árvore e o ninho, com a **coruja** voando
  entre os dois) e mostra **quatro cartões de animais** embaixo:
  um certo e três do mesmo nível. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- A coruja faz **perguntas de sim/não** sobre os traços do
  animal secreto — “VIVE NA AGUA? SIM”, “TEM ASAS? NAO”,
  “TEM 4 PATAS?”, “TEM PELO?”, “TEM BICO?”, “TEM CHIFRE?”,
  “E GRANDE?”, “COME CARNE?” — uma nova **a cada 4 s**, com o
  contador `TEMPO … PERG …` ao lado. Responder cedo vale mais.
- **Nível fácil:** animais comuns (GATO, PEIXE, PATO, VACA,
  SAPO, GALO), 30 s por rodada. **Normal:** animais do zoo
  (CAVALO, CORUJA, LEAO, GIRAFA, MACACO, PINGUIM), 25 s.
  **Difícil:** animais raros (URSO, CANGURU, LOBO, AGUIA,
  BALEIA, ARANHA), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  animal (“ERA …”).
- O **corvo** cruza o topo de tempos em tempos (aviso “CORVO
  VEM!”); se chegar ao ninho antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  cima mostra a pergunta atual e o tempo com o número da
  pergunta (`TEMPO 25 PERG 2`).

## Adaptações declaradas

- Animais, perguntas, traços e silhuetas são próprios, em
  pt-BR sem acentos (6 animais por nível, 18 no total, 8
  perguntas de sim/não). Do original vêm o título e a ideia
  pública do animal “inteligente” adivinhado por perguntas.
- Os quatro cartões, a coruja que pergunta, o corvo que rouba
  tempo, o relógio por rodada, pontos, vidas, cota e bônus
  são acréscimos do padrão da frente (a coruja e o corvo são
  também uma homenagem ao cogitado trocado).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/intelligent-animal.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `intelligent-animal.wav` / `intelligent-animal.cas` | `intelligent-animal-basic.wav` / `intelligent-animal-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `intelligent-animal-mono.wav` / `intelligent-animal-mono.cas` | `intelligent-animal-mono-basic.wav` / `intelligent-animal-mono-basic.cas` |
| SG6 em blocos | `intelligent-animal-sg6.wav` / `intelligent-animal-sg6.cas` | `intelligent-animal-sg6-basic.wav` / `intelligent-animal-sg6-basic.cas` |

Na CG6, céu azul, coruja/ninho/silhueta amarelos, árvore e
chão verdes, corvo e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `intelligent-animal` | `$3705` |
| `intelligent-animal-basic` | `$38E3` |
| `intelligent-animal-mono` | `$3694` |
| `intelligent-animal-mono-basic` | `$3872` |
| `intelligent-animal-sg6` | `$3698` |
| `intelligent-animal-sg6-basic` | `$3876` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o corvo cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
