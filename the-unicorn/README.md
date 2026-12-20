# The Unicorn — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Ape and the
Dolphin"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **The Unicorn**, de **Colin Link**;
- type-in para **1K ZX-81** em *Sinclair Programs*, **março
  de 1984**, **p. 17** (seção de iniciantes; a descrição
  pública diz que o caçador tem de atirar no unicórnio que
  passa cavalgando, usando a tecla F).

O slug `the-unicorn` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-ape-and-the-dolphin/` foi renomeada para
`the-unicorn/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O **unicórnio** galopa pela clareira, da esquerda para a
direita. Em vez de atirar, você o **fotografa**: mova a mira e
dispare a foto com ele no enquadramento.

- Foto com o unicórnio **na mira** vale **+100**; na **célula
  vizinha**, **+50**. Cada foto cumprida repõe **3 de tempo**
  e um novo unicórnio entra em galope.
- A **maçã dourada** na mira vale **+50** extra (não conta
  para a cota).
- Deixar o unicórnio **sair da clareira** ou zerar o tempo
  custa uma das 3 vidas.
- **Cota: 6 ou 9 fotos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o unicórnio galopa mais depressa e
  muda de fileira no caminho.
- **A** no título muda o nível (fácil / normal / difícil —
  galope mais rápido e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: fotografar em vez de atirar, mira em
duas dimensões, foto de perto valendo metade, maçã dourada,
passagens sucessivas com reposição de tempo, galope mais
rápido com mudança de fileira na metade da cota e a cota são
acréscimos do molde sobre a descrição pública (o caçador
atira no unicórnio que passa cavalgando, com a tecla F).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move a mira para esquerda/direita,
  **A** sobe, **Z** desce e **M** fotografa. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo/esquerda/direita** move a mira
  e o botão de fogo fotografa.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/the-unicorn.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `the-unicorn.wav` / `the-unicorn.cas` | `the-unicorn-basic.wav` / `the-unicorn-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `the-unicorn-mono.wav` / `the-unicorn-mono.cas` | `the-unicorn-mono-basic.wav` / `the-unicorn-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `the-unicorn-sg6.wav` / `the-unicorn-sg6.cas` | `the-unicorn-sg6-basic.wav` / `the-unicorn-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `the-unicorn` (CG6 gaming) | `$3003` |
| `the-unicorn-basic` (CG6 BASIC) | `$31E1` |
| `the-unicorn-mono` (RG6 gaming) | `$3024` |
| `the-unicorn-mono-basic` (RG6 BASIC) | `$3202` |
| `the-unicorn-sg6` (SG6 gaming) | `$310B` |
| `the-unicorn-sg6-basic` (SG6 BASIC) | `$32E9` |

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

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (6 e 9), H ajuda, Q
inerte no teclado, mover a mira nos quatro sentidos,
fotografar, piloto automático mirando no unicórnio até
cumprir a cota, metade da cota, maçã dourada, bônus, deixar
escapar perdendo vidas até a derrota no difícil, pausa com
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
`src/the-unicorn.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
