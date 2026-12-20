# Defence Force — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Monkey and
the Dolphin"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Defence Force**, de **Greg Jarvis**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **novembro de 1984**, **p. 12** (a descrição pública fala
  em cinco níveis de habilidade, três tipos de inimigo,
  quatro vidas, placar na tela e tabela de recordes;
  proteger a base do inimigo que se aproxima, com um campo
  de força que, uma vez perdido, torna a derrota iminente).

Candidatos cogitados antes e descartados na conferência:
Honeyman, da mesma edição (p. 45), já estava convertido como
Honey Man, e Weather Forecast, de outubro de 1984, já estava
convertido como Weather Predictor. O slug `defence-force`
estava livre no catálogo, no `repo/` e em todas as pastas
`sequencia-*/` (conferido antes de fixar, com e sem hífen,
a grafia `defense-force` e a fonte revista + edição +
página). A pasta reservada `the-monkey-and-the-dolphin/` foi
renomeada para `defence-force/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

A **base** fica à esquerda, protegida pelo **campo de
força** (linha amarela), e o **canhão de defesa** voa entre
o campo e o meio da tela. Os **inimigos** vêm da direita em
**três tipos**: o **drone**, que voa reto; a **serpente**,
que muda de faixa rumo ao canhão; e o **blindado**, lento,
que aguenta **2 tiros** (o primeiro vale 25) e vale **200
pontos** ao cair. Alinhe a faixa e atire: o **tiro viaja**
para a direita e derrubar um inimigo comum vale **100
pontos** e repõe **4 de tempo**.

- Inimigo que **alcança o campo** gasta **1 dos 3 pontos**
  do campo; **sem campo**, o próximo atinge a base e custa
  uma das **4 vidas**. **Colisão**, **tiro inimigo** e
  **tempo esgotado** (90 / 75 / 60 conforme o nível) também
  custam vida.
- **Cota: 10 ou 16 inimigos derrubados** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** os inimigos aceleram, entra um
  **segundo inimigo** e o principal passa a **atirar** para
  a esquerda.
- **A** no título muda o nível (fácil / normal / difícil —
  inimigos mais rápidos e menos tempo); **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a mecânica inteira é recriação a
partir do título e da descrição pública — canhão à esquerda
com tiro que viaja, os três tipos com comportamentos
próprios (drone reto, serpente que persegue a faixa,
blindado lento de 2 tiros), campo com 3 pontos, segundo
inimigo e tiro inimigo na metade da cota são acréscimos do
molde. As 4 vidas e os três tipos de inimigo vêm da
descrição do original.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** atira. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** direções movem o canhão e o botão de fogo
  atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/defence-force.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `defence-force.wav` / `defence-force.cas` | `defence-force-basic.wav` / `defence-force-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `defence-force-mono.wav` / `defence-force-mono.cas` | `defence-force-mono-basic.wav` / `defence-force-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `defence-force-sg6.wav` / `defence-force-sg6.cas` | `defence-force-sg6-basic.wav` / `defence-force-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `defence-force` (CG6 gaming) | `$380D` |
| `defence-force-basic` (CG6 BASIC) | `$39EB` |
| `defence-force-mono` (RG6 gaming) | `$3836` |
| `defence-force-mono-basic` (RG6 BASIC) | `$3A14` |
| `defence-force-sg6` (SG6 gaming) | `$3914` |
| `defence-force-sg6-basic` (SG6 BASIC) | `$3AF2` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (10 e 16), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, tiro contado,
piloto automático alinhando a faixa, atirando, desviando de
colisão e do tiro inimigo até cumprir a cota, metade da
cota, bônus, derrota parado no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/defence-force.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
