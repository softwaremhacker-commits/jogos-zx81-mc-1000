# Picslide — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The
Spendthrift and the Swallow"** (fábula de Esopo). Nas
buscas não foi confirmada nenhuma edição ZX81/TS1000
desse título — só a fábula —, por isso ele foi
substituído, conforme a regra da frente, por um type-in
ZX81 confirmado ainda não convertido.

- **Picslide**, de **Lenora e Nick Godwin**;
- type-in para **ZX81** em *Home Computing Weekly*,
  **nº 3, 22 de março de 1983**, **pp. 34–35** (índice
  público de type-ins da revista conferido: máquina
  ZX81). As edições de 1983–1985 da *Sinclair Programs*
  foram varridas antes e os type-ins ZX81 delas já
  estavam convertidos ou eram da coluna Spectrum do
  sumário (conferido no corpo das edições).

O slug `picslide` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen, variantes `pic-slide`/`sliding`
e a fonte revista + edição + página). A pasta reservada
`the-spendthrift-and-the-swallow/` foi renomeada para
`picslide/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

É o **quebra-cabeça deslizante** clássico: um quadro
**4×4** com **15 peças** e um **vazio**. Mova o cursor
até a peça vizinha do vazio e deslize-a para dentro
dele, até remontar a figura — uma **andorinha**, em
homenagem à fábula cogitada. Cada peça traz o seu
**número** para guiar a montagem; peça na casa certa
ganha moldura de destaque.

- Deslizar vale **+5 pontos**; peça que entra na casa
  certa vale **+25**; quadro pronto vale **+200**.
- O embaralhamento é feito por deslizamentos legais a
  partir do quadro pronto (**6/10/16** conforme o
  nível), logo **sempre tem solução**.
- **Cota: 2 ou 4 quadros** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Relógio por quadro conforme o nível: **90/60/30
  segundos** (fácil / normal / difícil, tecla **A** no
  título). Tempo esgotado custa uma das **3 vidas** e
  vem um quadro novo. Na **metade da cota** o relógio
  drena o dobro ("METADE TEMPO X2"). **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.

Adaptações declaradas: o quadro 4×4 com cursor que
marca a peça, a figura da andorinha com números nas
peças, o embaralhamento por deslizamentos legais, os
pontos, o relógio com 3 vidas, a aceleração na metade
da cota e a cota são acréscimos do molde sobre o título
do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move o cursor na horizontal,
  **A/Z** na vertical e **M** desliza a peça marcada
  para o vazio. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** as **quatro direções** movem o cursor
  e o botão de fogo desliza a peça marcada.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/picslide.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `picslide.wav` / `picslide.cas` | `picslide-basic.wav` / `picslide-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `picslide-mono.wav` / `picslide-mono.cas` | `picslide-mono-basic.wav` / `picslide-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `picslide-sg6.wav` / `picslide-sg6.cas` | `picslide-sg6-basic.wav` / `picslide-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o
`.map` na pasta. Compilação com o z88dk `+mc1000` local
do projeto Freeway, `-Cz--audio -Cz--fast`, pelo
`./build.sh`, que confere **BSS_END < $4000** nos seis
builds:

| Build | BSS_END |
| --- | --- |
| `picslide` (CG6 gaming) | `$2F2D` |
| `picslide-basic` (CG6 BASIC) | `$310B` |
| `picslide-mono` (RG6 gaming) | `$2F54` |
| `picslide-mono-basic` (RG6 BASIC) | `$3132` |
| `picslide-sg6` (SG6 gaming) | `$3042` |
| `picslide-sg6-basic` (SG6 BASIC) | `$3220` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a
cada varredura e desenho incremental (sem redesenhar a
tela inteira a cada quadro). Na SG6, como cada bloco
2×3 tem uma cor só, a figura vira blocos coloridos e os
números das peças ficam reduzidos; o placar é desenhado
em blocos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas
três versões, tudo verde:

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (2 e 4), H ajuda,
Q inerte no teclado, mover o cursor com O/P/A/Z sem
sair do quadro, tentar deslizar o vazio, tempo por
nível, piloto automático que resolve o quadro com
busca IDA* deslizando as peças até cumprir a cota,
metade da cota, cena surgindo, bônus, relógio
esgotando até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q descendo o cursor).

O smoke **não** prova carregamento de fita, cores
exatas, ritmo nem leitura real no MAME4droid ou em
hardware. Ressalvas do modo SG6: no MC-1000 o SG6 é
global (tela inteira em blocos, sem mistura célula a
célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast`
(carregamento rápido em emulador); para hardware real
pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/picslide.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.
