# The Wall (The Wizard's Wall) — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Crow and the
Snake"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **The Wall**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Battlegames*
  (Usborne, **1982**), **p. 26** no sumário (o texto do jogo,
  "The Wizard's Wall", diz: o muro que o mago ergueu ao redor
  do reduto secreto não é um muro comum — as pedras são gente
  petrificada pelo olhar do mago e o muro pode se mover; abrir
  um buraco nele com as catapultas, que lançam pedras
  gigantes, destrói o poder do mago e devolve as pedras à
  forma de gente; quem não conseguir vira mais uma pedra do
  muro).

O slug `the-wall` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, as variantes `wizards-wall`/`wall` e a fonte
livro + ano + página; distinto de Break the Wall, Thro' the
Wall e Wallpaper, já convertidos). A pasta reservada
`the-crow-and-the-snake/` foi renomeada para `the-wall/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

À esquerda, a sua **catapulta**; à direita, o **muro do mago**
(5 fileiras por 4 pedras de espessura). Em cada muro há uma
**pedra fraca dourada**: acerte-a para quebrá-la. Quebrar
**4 pedras fracas** abre o buraco e derruba o muro. Ajuste o
**ângulo** (10 a 80) e a **força** (10 a 90) e lance: a
**altura** do tiro é **ângulo × força ÷ 100 + vento**, e cada
faixa de altura atinge uma fileira do muro (15 ou mais por
fileira, da base ao topo). O **vento** é sorteado a cada tiro
e, quando você erra, o muro às vezes se move e a pedra fraca
muda de lugar.

- Pedra fraca quebrada vale **25 pontos**; muro derrubado vale
  **100 pontos** mais **5 por tiro restante**.
- Tiros por muro: **8** (fácil), **7** (normal) ou **6**
  (difícil), com vento de até **5**, **8** ou **10** para cada
  lado; gastar os tiros sem abrir o buraco custa uma das 3
  vidas.
- **Cota: 4 ou 6 muros** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 10 por tiro
  restante.
- Na **metade da cota** o vento fica mais forte.
- **A** no título muda o nível (fácil / normal / difícil);
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: muro de 5 fileiras por 4 de espessura
na tela, pedra fraca dourada que muda a cada acerto, ângulo e
força ajustados por linhas com painel, fórmula da altura e
faixas por fileira, vento sorteado a cada tiro com o muro se
movendo no erro, tiros por muro e vento por nível, vento mais
forte na metade da cota, pontos por pedra e por muro e a cota
são acréscimos do molde sobre a descrição pública (quebrar o
muro do mago com catapultas).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A/Z** escolhe a linha (ângulo ou força),
  **O/P** ajusta o valor e **M** lança a pedra. A tecla **Q**
  é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** escolhe a linha,
  **esquerda/direita** ajusta o valor e o botão de fogo lança
  a pedra.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/the-wall.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `the-wall.wav` / `the-wall.cas` | `the-wall-basic.wav` / `the-wall-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `the-wall-mono.wav` / `the-wall-mono.cas` | `the-wall-mono-basic.wav` / `the-wall-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `the-wall-sg6.wav` / `the-wall-sg6.cas` | `the-wall-sg6-basic.wav` / `the-wall-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `the-wall` (CG6 gaming) | `$311F` |
| `the-wall-basic` (CG6 BASIC) | `$32FD` |
| `the-wall-mono` (RG6 gaming) | `$3141` |
| `the-wall-mono-basic` (RG6 BASIC) | `$331F` |
| `the-wall-sg6` (SG6 gaming) | `$3224` |
| `the-wall-sg6-basic` (SG6 BASIC) | `$3402` |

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

- CG6: **92/92**
- RG6: **93/93** (checagem extra de preto sobre branco)
- SG6: **92/92**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, escolher linha, ajustar ângulo e força,
tiro com altura e fileira conferidas, piloto automático
calculando ângulo e força pelo vento e pela pedra fraca até
cumprir a cota, metade da cota, catapulta e muro surgindo,
bônus, derrota gastando as pedras no difícil até zerar as
vidas, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/the-wall.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
