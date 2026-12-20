# Mole Search — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Deer and the
Vine"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Mole Search**, type-in para **ZX81** em *Sinclair
  Programs*, **junho de 1983**, **p. 52** (sumário da edição
  conferido: seção ZX-81, "52 MOLE SEARCH"; autor não
  identificado no sumário/OCR consultado).

O slug `mole-search` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página; `mole` e
`moles` são outros jogos, de outras fontes). A pasta
reservada `the-deer-and-the-vine/` foi renomeada para
`mole-search/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

Uma **toupeira** está escondida debaixo do **jardim 16×9**.
Mova a **pá** e cave: cada buraco mostra a **distância**
(até 9) até ela — **QUENTE** perto, **MORNO** no meio,
**FRIO** longe. Triangule pelas dicas e cave em cima dela
antes do tempo acabar.

- Achar a toupeira vale **+100** mais o tempo restante;
  cavar mais perto do que nunca vale **+5**.
- **Pedra** vermelha: cavar nela tira **5 de tempo**.
- **Minhoca** escondida vale **+20** e devolve **+5 de
  tempo** (duas por rodada).
- No normal e no difícil ela **anda pelo túnel** de tempos
  em tempos, deixando um monte de terra onde estava — as
  distâncias antigas podem enganar.
- Tempo zerado custa uma das 3 vidas e ela foge.
- **Cota: 6 ou 10 toupeiras** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e
  2 por unidade de tempo restante.
- Na **metade da cota** aparecem mais pedras e ela anda
  mais rápido.
- **A** no título muda o nível (fácil / normal / difícil —
  60/45/35 de tempo, mais pedras e ela andando mais
  depressa); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o jardim 16×9, a pá que cava, o
buraco com a distância de Manhattan, quente/morno/frio, a
pedra que tira tempo, a minhoca com bônus, ela andando pelo
túnel deixando monte de terra, os pontos, o tempo por rodada,
mais pedras na metade da cota e a cota são acréscimos do
molde sobre o título público (procurar a toupeira).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move a pá para esquerda/direita,
  **A/Z** para cima/baixo e **M** cava. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem a pá e o botão de fogo cava.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/mole-search.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `mole-search.wav` / `mole-search.cas` | `mole-search-basic.wav` / `mole-search-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `mole-search-mono.wav` / `mole-search-mono.cas` | `mole-search-mono-basic.wav` / `mole-search-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `mole-search-sg6.wav` / `mole-search-sg6.cas` | `mole-search-sg6-basic.wav` / `mole-search-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `mole-search` (CG6 gaming) | `$33D2` |
| `mole-search-basic` (CG6 BASIC) | `$35B0` |
| `mole-search-mono` (RG6 gaming) | `$33EF` |
| `mole-search-mono-basic` (RG6 BASIC) | `$35CD` |
| `mole-search-sg6` (SG6 gaming) | `$34BC` |
| `mole-search-sg6-basic` (SG6 BASIC) | `$36D9` |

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

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q
inerte no teclado, mover a pá nas quatro direções, cavar e
ler a distância do buraco, piloto automático achando a
toupeira até cumprir a cota, metade da cota, bônus, cavar na
pedra até perder as vidas no difícil, pausa com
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
`src/mole-search.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
