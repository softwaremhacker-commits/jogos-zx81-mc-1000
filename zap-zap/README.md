# Zap Zap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Cat and the
Fox"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.
(A tentativa anterior com "Space Graze" foi descartada: é o
mesmo type-in já convertido como Space Craze, *Sinclair
Programs*, agosto de 1983, p. 32; essa fonte não foi usada
aqui.)

- **Zap Zap**, de **Russell Wooberry**, de Farnham, Surrey;
- type-in **ZX81 1K** da seção ZX-81 de *Sinclair Programs*,
  **março de 1984, p. 47** (descrição pública da revista:
  derrube as naves alienígenas da esquerda da tela com o laser
  super-zapper; suba com 8, desça com 5 e atire com 0; ao
  acertar cinco naves, o tempo em unidades é exibido).

Os slugs `zap-zap` e `zapzap` estavam livres no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen, variantes de grafia e a fonte
revista + edição + página; *Zap*, de Hartnell, e *Zapman*, de
maio de 1983, são outros jogos já convertidos). A pasta
reservada `the-cat-and-the-fox/` foi renomeada para `zap-zap/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O **canhão** fica à esquerda da tela e as **naves alienígenas**
surgem à direita, derivando para a esquerda em fileiras
sorteadas. Alinhe o canhão com a fileira da nave e atire o
**raio do super-zapper** (um raio por vez). Nave derrubada vale
**100 pontos**; a cada cinco naves surgidas, uma pode ser
**dourada** e vale **+50** extras.

- Nave que **escapa pela esquerda** ou **bate no canhão** custa
  uma das 3 vidas.
- O **relógio da missão** (90 / 75 / 60 segundos conforme o
  nível) esgotado também custa uma vida.
- **Cota: 10 ou 15 naves** (tecla **B** no título), no lugar
  das cinco cronometradas do original. Cumprir a cota dá bônus
  de 100 pontos por vida restante e 2 por segundo restante.
- Na **metade da cota** as naves aceleram.
- **A** no título muda o nível (fácil / normal / difícil —
  naves mais rápidas e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

Adaptações declaradas: o canhão também anda nas colunas 0–3
(no original só sobe e desce); até quatro naves por vez, com
surgimento escalonado; nave dourada, cota e relógio da missão
substituem a contagem de tempo das cinco naves.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo,
  **M** atira. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** direções movem e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/zap-zap.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `zap-zap.wav` / `zap-zap.cas` | `zap-zap-basic.wav` / `zap-zap-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `zap-zap-mono.wav` / `zap-zap-mono.cas` | `zap-zap-mono-basic.wav` / `zap-zap-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `zap-zap-sg6.wav` / `zap-zap-sg6.cas` | `zap-zap-sg6-basic.wav` / `zap-zap-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `zap-zap` (CG6 gaming) | `$2E90` |
| `zap-zap-basic` (CG6 BASIC) | `$306E` |
| `zap-zap-mono` (RG6 gaming) | `$2EB3` |
| `zap-zap-mono-basic` (RG6 BASIC) | `$3091` |
| `zap-zap-sg6` (SG6 gaming) | `$2F9B` |
| `zap-zap-sg6-basic` (SG6 BASIC) | `$3179` |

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

- CG6: **84/84**
- RG6: **85/85** (checagem extra de preto sobre branco)
- SG6: **84/84**

O smoke cobre título, A nível, B cota (10 e 15), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, tiro contado, piloto
automático alinhando o canhão com a nave mais urgente e
atirando até cumprir a cota, metade da cota, bônus, derrota
parado no difícil (naves escapando), pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive
o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/zap-zap.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.
