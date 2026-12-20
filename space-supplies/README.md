# Space Supplies — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Crab and His
Mother"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido. (Candidatos da
mesma revista já convertidos com slugs variantes, como
`16k-evasion` e `climber-zx81`, foram evitados.)

- **Space Supplies**, de **Anthony Rushworth** (Huddersfield,
  West Yorkshire);
- type-in para **ZX81 de 16K** em *Sinclair Programs*,
  **junho de 1983, p. 48** (seção ZX-81; programa do mês da
  edição). Pela descrição da revista, a estação espacial está
  caindo rumo à Terra sem o equipamento para se reparar: o
  controle de solo alinha a plataforma de lançamento sob ela
  (teclas Q/P no original) e dispara as peças de reposição num
  foguetinho (tecla O); salva uma estação, outra começa a cair.

O slug `space-supplies` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen, variantes de grafia e a fonte revista +
edição + página). A pasta reservada `the-crab-and-his-mother/`
foi renomeada para `space-supplies/` só depois de confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Uma **estação espacial** cai em uma coluna do céu. Mova a
**plataforma de lançamento** no solo até alinhá-la sob a
estação e dispare o **foguete de peças**: se ele alcançar a
estação, ela é salva e outra começa a cair em outra coluna.

- Salvar vale **50 pontos + 25 por fileira de altura** da
  estação (salvar cedo, com ela ainda alta, vale mais) e repõe
  **5 de tempo**. A cada cinco estações, uma é **dourada** e
  vale **+50** extras.
- Um **meteoro** atravessa o céu: acertá-lo com o foguete
  destrói o foguete e custa **5 de tempo**.
- Estação que **chega ao solo** custa uma das 3 vidas; o
  **tempo** (90 / 75 / 60 conforme o nível) esgotado também.
- **Cota: 8 ou 12 estações salvas** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 2
  por unidade de tempo restante.
- Na **metade da cota** as estações caem mais rápido.
- **A** no título muda o nível (fácil / normal / difícil —
  queda mais rápida e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: plataforma restrita ao movimento
horizontal no solo, foguete subindo em linha reta na coluna da
plataforma, pontuação por altura, estação dourada, meteoro,
cota e reposição de tempo são acréscimos do molde; as teclas
Q/P/O do original viram O/P/M no teclado do MC-1000 (Q é o
"baixo" do joystick 1).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **M** dispara. A tecla
  **Q** é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita movem a plataforma e o botão
  de fogo dispara.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/space-supplies.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `space-supplies.wav` / `space-supplies.cas` | `space-supplies-basic.wav` / `space-supplies-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `space-supplies-mono.wav` / `space-supplies-mono.cas` | `space-supplies-mono-basic.wav` / `space-supplies-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `space-supplies-sg6.wav` / `space-supplies-sg6.cas` | `space-supplies-sg6-basic.wav` / `space-supplies-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `space-supplies` (CG6 gaming) | `$2F07` |
| `space-supplies-basic` (CG6 BASIC) | `$30E5` |
| `space-supplies-mono` (RG6 gaming) | `$2F2C` |
| `space-supplies-mono-basic` (RG6 BASIC) | `$310A` |
| `space-supplies-sg6` (SG6 gaming) | `$300C` |
| `space-supplies-sg6-basic` (SG6 BASIC) | `$31EA` |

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
inerte no teclado, movimento por O/P (A/Z não movem a
plataforma na vertical), disparo contado, piloto automático
alinhando a plataforma sob a estação e disparando até cumprir
a cota, metade da cota, bônus, derrota parado no difícil
(estações caindo no solo), pausa com ESPAÇO/ENTER/R/T e partida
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
`src/space-supplies.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
