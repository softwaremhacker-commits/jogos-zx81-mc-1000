# Knights Four — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Horse and the
Stag"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Knights Four**;
- type-in para **ZX81** na seção ZX-81 de *Sinclair Programs*,
  **junho de 1983**, **p. 25** (o sumário da edição confirma
  título, seção e página; autor não identificado no índice).

Candidatos cogitados antes e descartados na conferência:
Beetle Run (*Sinclair Programs*, junho de 1983, p. 26) e Beat
the Barrage (p. 36) são da seção Spectrum da mesma edição, não
ZX81. O slug `knights-four` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, variantes de grafia e a fonte
revista + edição + página). A pasta reservada
`the-horse-and-the-stag/` foi renomeada para `knights-four/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

O **cavaleiro** do jogador fica à esquerda do campo de
torneio, entre bandeiras e a cerca, e os **quatro cavaleiros
rivais** investem da direita mudando de faixa rumo ao jogador.
Alinhe a faixa e lance: a **lança viaja** para a direita e
derrubar um rival vale **100 pontos** e repõe **4 de tempo**.
A cada quatro rivais surgidos, o **quarto é dourado** e vale
**+50** extras.

- Rival que **passa pelo portão** à esquerda custa **5 de
  tempo**; **três passagens** custam uma das 3 vidas.
  **Colisão**, **lança rival** e **tempo esgotado** (90 / 75 /
  60 conforme o nível) também custam vida.
- **Cota: 8 ou 12 rivais derrubados** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota** os rivais aceleram, entra um
  **segundo rival** e o principal passa a **lançar** para a
  esquerda.
- **A** no título muda o nível (fácil / normal / difícil —
  rivais mais rápidos e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a mecânica inteira é recriação a
partir do título — cavaleiro à esquerda com lança que viaja,
rivais investindo rumo à faixa do jogador, o quarto rival
dourado, passagens contadas, segundo rival e lança rival na
metade da cota são acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** lança. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** direções movem o cavaleiro e o botão de fogo
  lança.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/knights-four.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `knights-four.wav` / `knights-four.cas` | `knights-four-basic.wav` / `knights-four-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `knights-four-mono.wav` / `knights-four-mono.cas` | `knights-four-mono-basic.wav` / `knights-four-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `knights-four-sg6.wav` / `knights-four-sg6.cas` | `knights-four-sg6-basic.wav` / `knights-four-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `knights-four` (CG6 gaming) | `$370E` |
| `knights-four-basic` (CG6 BASIC) | `$38EC` |
| `knights-four-mono` (RG6 gaming) | `$3735` |
| `knights-four-mono-basic` (RG6 BASIC) | `$3913` |
| `knights-four-sg6` (SG6 gaming) | `$3814` |
| `knights-four-sg6-basic` (SG6 BASIC) | `$39F2` |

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
inerte no teclado, movimento por O/P/A/Z, lança contada,
piloto automático alinhando a faixa, lançando, desviando de
colisão e da lança rival até cumprir a cota, metade da cota,
bônus, derrota parado no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/knights-four.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
