# Sea Rescue — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Lion, the Bear
and the Fox"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e
materiais literários —, por isso ele foi substituído, conforme
a regra da frente, por um type-in ZX81 confirmado ainda não
convertido. (Candidatos descartados por serem de Spectrum:
Banana Leap, Dunkirk, Card Gambit e Deer Hunt; Evasion já
convertido como 16K Evasion e Armida já convertido.)

- **Sea Rescue**, de **Steven Knight**, de Nailsea, Avon;
- type-in **ZX81 16K** da seção ZX-81 de *Sinclair Programs*,
  **agosto de 1984, p. 43** (descrição pública da revista:
  desça o helicóptero até o mar e resgate o homem boiando na
  água; baixo demais, bate no mar e perde uma vida; fisgado o
  homem, desça-o na plataforma de pouso do navio antes de
  tentar outro resgate).

O slug `sea-rescue` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página; *Air-Sea Rescue*, de setembro/outubro de 1982, é outro
jogo já convertido). A pasta reservada
`the-lion-the-bear-and-the-fox/` foi renomeada para
`sea-rescue/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O **helicóptero** parte sobre o **navio**, à direita. O
**náufrago** boia no mar, derivando com a maré, e um
**tubarão** o persegue pela superfície. Paire sobre o
náufrago, na fileira logo acima do mar, e acione o **gancho**
para fisgá-lo; depois paire sobre a **plataforma do navio** e
acione o gancho de novo para entregá-lo. Resgate entregue vale
**100 pontos** e repõe **15 de combustível**; a cada cinco
náufragos, um é **dourado** e vale **+50** extras.

- Descer até a **fileira do mar** é batida e custa uma das 3
  vidas; o **tubarão** alcançar o náufrago também.
- O **combustível** (90 / 75 / 60 conforme o nível) esgotado
  também custa uma vida.
- **Cota: 6 ou 9 resgates** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por unidade
  de combustível restante.
- Na **metade da cota** o mar agita: a deriva e o tubarão
  aceleram.
- **A** no título muda o nível (fácil / normal / difícil —
  deriva e tubarão mais rápidos e menos combustível); **H**
  mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: o gancho é acionado com o botão
pairando sobre o náufrago e de novo sobre a plataforma (no
original o helicóptero desce até o mar); o náufrago deriva com
a maré e o tubarão o persegue; náufrago dourado, cota e
reposição de combustível na entrega são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** aciona o gancho. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem e o botão de fogo aciona o
  gancho.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/sea-rescue.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `sea-rescue.wav` / `sea-rescue.cas` | `sea-rescue-basic.wav` / `sea-rescue-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `sea-rescue-mono.wav` / `sea-rescue-mono.cas` | `sea-rescue-mono-basic.wav` / `sea-rescue-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `sea-rescue-sg6.wav` / `sea-rescue-sg6.cas` | `sea-rescue-sg6-basic.wav` / `sea-rescue-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `sea-rescue` (CG6 gaming) | `$2F58` |
| `sea-rescue-basic` (CG6 BASIC) | `$3136` |
| `sea-rescue-mono` (RG6 gaming) | `$2F80` |
| `sea-rescue-mono-basic` (RG6 BASIC) | `$315E` |
| `sea-rescue-sg6` (SG6 gaming) | `$305D` |
| `sea-rescue-sg6-basic` (SG6 BASIC) | `$323B` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **85/85**
- RG6: **86/86** (checagem extra de preto sobre branco)
- SG6: **85/85**

O smoke cobre título, A nível, B cota (6 e 9), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, gancho contado,
piloto automático pairando sobre o náufrago, fisgando e
entregando na plataforma até cumprir a cota, metade da cota,
bônus, derrota parado no difícil (tubarão pegando o náufrago),
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/sea-rescue.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
