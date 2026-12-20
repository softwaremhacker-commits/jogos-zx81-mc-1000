# Oxygen Alert — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Shepherd's Boy
and the Wolf"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e
materiais literários —, por isso ele foi substituído, conforme
a regra da frente, por um type-in ZX81 confirmado ainda não
convertido.

- **Oxygen Alert**, de **Colin Hunniford**, de Berkhamsted,
  Hertfordshire;
- type-in **ZX81 16K** da seção ZX-81 de *Sinclair Programs*,
  **março de 1984, p. 60** (descrição pública da revista: você
  é um robô numa nave cargueira interestelar; encontre e tampe
  um vazamento no casco da nave e mate os alienígenas que
  entraram escondidos, antes de ficar sem energia).

O slug `oxygen-alert` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-shepherds-boy-and-the-wolf/`
foi renomeada para `oxygen-alert/` só depois de confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O **robô** patrulha o porão da nave cargueira. Pegue o **kit
de remendo**, leve-o até o **vazamento no casco** (a cruz no
alto do porão) e acione o botão ao lado dele para **tampar o
casco** — vale **150 pontos** e repõe **15 de energia**. Os
**alienígenas** infiltrados rondam o porão: aproxime-se a até
2 casas e acione o botão para disparar o **pulso** que mata o
alien mais perto — **100 pontos** e **+10 de energia** por
alien; a cada cinco aliens, um é **dourado** e vale **+50**
extras. Para vencer é preciso **tampar o casco e cumprir a
cota de aliens**.

- Alien encostar no robô custa uma das 3 vidas.
- A **energia** (90 / 75 / 60 conforme o nível) esgotada
  também custa uma vida.
- **Cota: 6 ou 9 aliens** (tecla **B** no título), mais o
  casco tampado. Cumprir a cota dá bônus de 100 pontos por
  vida restante e 2 por unidade de energia restante.
- Na **metade da cota** surge um terceiro alien e todos ficam
  mais rápidos.
- **A** no título muda o nível (fácil / normal / difícil —
  aliens mais rápidos e menos energia); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: o remendo pede pegar o kit e acionar o
botão ao lado do vazamento; o robô mata com um pulso a até 2
casas; dois aliens rondam o porão e um terceiro surge na
metade da cota, quando ficam mais rápidos; alien dourado, cota
e reposição de energia são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** aciona o pulso/remendo. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem e o botão de fogo aciona o
  pulso/remendo.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/oxygen-alert.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `oxygen-alert.wav` / `oxygen-alert.cas` | `oxygen-alert-basic.wav` / `oxygen-alert-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `oxygen-alert-mono.wav` / `oxygen-alert-mono.cas` | `oxygen-alert-mono-basic.wav` / `oxygen-alert-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `oxygen-alert-sg6.wav` / `oxygen-alert-sg6.cas` | `oxygen-alert-sg6-basic.wav` / `oxygen-alert-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `oxygen-alert` (CG6 gaming) | `$3585` |
| `oxygen-alert-basic` (CG6 BASIC) | `$3763` |
| `oxygen-alert-mono` (RG6 gaming) | `$35A8` |
| `oxygen-alert-mono-basic` (RG6 BASIC) | `$3786` |
| `oxygen-alert-sg6` (SG6 gaming) | `$368C` |
| `oxygen-alert-sg6-basic` (SG6 BASIC) | `$386A` |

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

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (6 e 9), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, pulso contado,
piloto automático pegando o kit, tampando o casco e matando
aliens com o pulso até cumprir a cota, metade da cota, bônus,
derrota parado no difícil (energia esgotada ou alien
pegando), pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/oxygen-alert.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
