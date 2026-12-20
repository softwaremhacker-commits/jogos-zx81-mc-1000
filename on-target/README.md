# On Target — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Hare and the
Tortoise"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e o jogo
de tabuleiro moderno —, por isso ele foi substituído, conforme
a regra da frente, por um type-in ZX81 confirmado ainda não
convertido.

- **On Target**, de **Timothy Parnell**;
- type-in para **ZX81 sem expansão** em *ZX Computing*,
  **abril/maio de 1983, pp. 92–93** (o índice da revista o
  lista entre os programas para o ZX81; a descrição pública
  localizada confirma autor, máquina e páginas, sem detalhar
  a mecânica).

O slug `on-target` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-hare-and-the-tortoise/` foi
renomeada para `on-target/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

No estande de tiro, um **alvo** em anéis atravessa as faixas de
um lado ao outro. Mova a **mira** e atire: acertar o **centro**
vale **100 pontos** e repõe **5 de tempo**; um **raspão** na
casa vizinha vale **25**, mas o alvo foge para outra faixa. Um
**alvo falso**, menor, atravessa em sentido contrário —
acertá-lo custa **5 de tempo**. A cada cinco alvos, um é
**dourado** e vale **+50** extras no centro.

- Alvo que **sai do estande** sem ser acertado custa uma das 3
  vidas; o **tempo** (90 / 75 / 60 conforme o nível) esgotado
  também.
- **Cota: 8 ou 12 centros** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por unidade
  de tempo restante.
- Na **metade da cota** os alvos aceleram.
- **A** no título muda o nível (fácil / normal / difícil —
  alvos mais rápidos e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: como a descrição pública localizada só
confirma autor, máquina e páginas, a mecânica inteira é
recriação a partir do título — mira móvel pelo estande, centro
e raspão, alvo falso, alvo dourado, cota e reposição de tempo
são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** atira. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** direções movem a mira e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/on-target.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `on-target.wav` / `on-target.cas` | `on-target-basic.wav` / `on-target-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `on-target-mono.wav` / `on-target-mono.cas` | `on-target-mono-basic.wav` / `on-target-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `on-target-sg6.wav` / `on-target-sg6.cas` | `on-target-sg6-basic.wav` / `on-target-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `on-target` (CG6 gaming) | `$2F1D` |
| `on-target-basic` (CG6 BASIC) | `$30FB` |
| `on-target-mono` (RG6 gaming) | `$2F3F` |
| `on-target-mono-basic` (RG6 BASIC) | `$311D` |
| `on-target-sg6` (SG6 gaming) | `$3022` |
| `on-target-sg6-basic` (SG6 BASIC) | `$3200` |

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

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, tiro contado, piloto
automático perseguindo o alvo e atirando no centro até cumprir
a cota, metade da cota, bônus, derrota parado no difícil (alvo
escapando do estande), pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/on-target.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
