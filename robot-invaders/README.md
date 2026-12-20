# Robot Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Swallow and
the Crow"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Robot Invaders**, de **Bob Merry**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 14**, de Daniel Isaaman e Jenny
  Tyler (o livro traz as listagens para o ZX81, com linhas de
  conversão para Spectrum, BBC, VIC-20, TRS-80, PET e Apple;
  o índice e os créditos confirmam título, página e o autor
  do programa).

Candidatos cogitados antes e descartados na conferência:
Dunkirk (Sinclair Programs, dezembro de 1983, p. 55) é jogo
do Spectrum 48K, não do ZX81, e Duckshoot (mesma edição,
p. 27) esbarra no Duck Shoot já convertido. O slug
`robot-invaders` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, variantes de grafia e a fonte livro + ano +
página). A pasta reservada `the-swallow-and-the-crow/` foi
renomeada para `robot-invaders/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

**Robôs invasores** de todos os tipos descem, um de cada vez,
rumo à **base**. Cada robô traz um **símbolo de código** —
**L** (laser), **G** (gelo), **A** (ácido) ou **P** (pulso) —
e só a **arma exatamente certa** para aquele tipo tem efeito.
Ande com o **canhão** até a coluna do robô, escolha a arma do
código e atire antes que ele pouse na base.

- Acerto vale **100 pontos** e repõe **3 de tempo**; a cada
  cinco robôs, um é **dourado** e vale **+50** extras.
- **Arma errada** na coluna certa faz o robô **avançar** uma
  fileira; errar a coluna só gasta o tiro.
- Robô que **pousa na base** ou **tempo esgotado**
  (90 / 75 / 60 conforme o nível) custa uma das 3 vidas.
- **Cota: 15 ou 25 robôs destruídos** (tecla **B** no
  título; 25 é o número de turnos do original). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** os robôs **derivam** de lado ao
  descer e descem mais rápido.
- **A** no título muda o nível (fácil / normal / difícil —
  descida mais rápida e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: descida coluna a coluna rumo à base,
canhão móvel, quatro armas com código L/G/A/P, avanço do robô
com arma errada, pouso e tempo custando vida, robô dourado,
deriva na metade da cota, cota e bônus são acréscimos do
molde sobre a descrição pública (robôs de todos os tipos se
aproximam e, para cada tipo, é preciso selecionar exatamente
a arma certa pelo símbolo de código, em 25 turnos).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** andam com o canhão, **A/Z** trocam a
  arma, **M** atira. A tecla **Q** é inerte no teclado, porque
  é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita andam com o canhão,
  cima/baixo trocam a arma e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/robot-invaders.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `robot-invaders.wav` / `robot-invaders.cas` | `robot-invaders-basic.wav` / `robot-invaders-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `robot-invaders-mono.wav` / `robot-invaders-mono.cas` | `robot-invaders-mono-basic.wav` / `robot-invaders-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `robot-invaders-sg6.wav` / `robot-invaders-sg6.cas` | `robot-invaders-sg6-basic.wav` / `robot-invaders-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `robot-invaders` (CG6 gaming) | `$3289` |
| `robot-invaders-basic` (CG6 BASIC) | `$3467` |
| `robot-invaders-mono` (RG6 gaming) | `$32AC` |
| `robot-invaders-mono-basic` (RG6 BASIC) | `$348A` |
| `robot-invaders-sg6` (SG6 gaming) | `$32EE` |
| `robot-invaders-sg6-basic` (SG6 BASIC) | `$34CC` |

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

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (15 e 25), H ajuda, Q
inerte no teclado, canhão por O/P, arma por A/Z, erro de
coluna, piloto automático alinhando coluna e arma até cumprir
a cota, metade da cota, robô dourado, bônus, derrota parado
no difícil (robôs pousando na base), pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/robot-invaders.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
