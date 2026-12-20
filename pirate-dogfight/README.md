# Pirate Dogfight — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Bee and
Jupiter"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Pirate Dogfight**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 20** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

Candidatos cogitados antes e descartados na conferência:
Duckpond (*Sinclair Programs*, dezembro de 1983, p. 77) já
estava convertido como Duck Pond, e Banana Leap (*Sinclair
Programs*, setembro de 1983, p. 53) é da seção Spectrum, não
ZX81. O slug `pirate-dogfight` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, variantes de grafia e a fonte
livro + ano + página). A pasta reservada
`the-bee-and-jupiter/` foi renomeada para `pirate-dogfight/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

O **biplano** do jogador voa à esquerda, sobre o mar e as
ilhas, e os **piratas do ar** vêm da direita mergulhando rumo
à faixa do jogador. Alinhe a faixa e atire: o **tiro viaja**
para a direita e derrubar um pirata vale **100 pontos** e
repõe **4 de tempo**. A cada cinco piratas surgidos, um é
**dourado** e vale **+50** extras.

- Pirata que **foge** pela esquerda custa **5 de tempo**;
  **três fugas** custam uma das 3 vidas. **Colisão**, **tiro
  pirata** e **tempo esgotado** (90 / 75 / 60 conforme o
  nível) também custam vida.
- **Cota: 8 ou 12 piratas derrubados** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** os piratas aceleram, entra um
  **segundo pirata** e o principal passa a **atirar** para a
  esquerda.
- **A** no título muda o nível (fácil / normal / difícil —
  piratas mais rápidos e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a mecânica inteira é recriação a
partir do título — biplano à esquerda com tiro que viaja,
piratas mergulhando rumo à faixa do jogador, pirata dourado,
fugas contadas, segundo pirata e tiro inimigo na metade da
cota são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** atira. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** direções movem o biplano e o botão de fogo
  atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/pirate-dogfight.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `pirate-dogfight.wav` / `pirate-dogfight.cas` | `pirate-dogfight-basic.wav` / `pirate-dogfight-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `pirate-dogfight-mono.wav` / `pirate-dogfight-mono.cas` | `pirate-dogfight-mono-basic.wav` / `pirate-dogfight-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `pirate-dogfight-sg6.wav` / `pirate-dogfight-sg6.cas` | `pirate-dogfight-sg6-basic.wav` / `pirate-dogfight-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `pirate-dogfight` (CG6 gaming) | `$36A6` |
| `pirate-dogfight-basic` (CG6 BASIC) | `$3884` |
| `pirate-dogfight-mono` (RG6 gaming) | `$36CE` |
| `pirate-dogfight-mono-basic` (RG6 BASIC) | `$38AC` |
| `pirate-dogfight-sg6` (SG6 gaming) | `$37AC` |
| `pirate-dogfight-sg6-basic` (SG6 BASIC) | `$398A` |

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
automático alinhando a faixa, atirando, desviando de colisão e
do tiro pirata até cumprir a cota, metade da cota, bônus,
derrota parado no difícil, pausa com ESPAÇO/ENTER/R/T e partida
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
`src/pirate-dogfight.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
