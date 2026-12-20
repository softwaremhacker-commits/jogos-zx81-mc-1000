# Pick a Beetle — ZX81 → MC-1000 (sequência 272)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado reservado era **"The Sow and the Bitch"** (fábula de Esopo,
Perry 222). Não foi localizada edição ZX81/TS1000 confirmada dele —
só material literário/artístico da fábula. Por isso houve troca,
declarada aqui e no cabeçalho do fonte, como manda a regra da frente.

Substituto: **Pick a Beetle**, de **RH Entwhistle**, type-in ZX81 em
**Sinclair Programs, janeiro de 1985, p. 40** (seção Pro-printout).
O sumário da edição, o índice da revista e o índice de type-ins
confirmam máquina ZX81, jogo em BASIC — não é Spectrum nem ZX80.
O corpo da edição foi conferido; a listagem em OCR está muito
degradada e nenhuma descrição legível das regras foi encontrada, por
isso a mecânica foi recriada do título e do jogo tradicional de
dados "Beetle", com as adaptações declaradas abaixo. Nenhuma
ROM/código/arte/listagem foi copiada.

Anti-duplicado conferido antes da escolha: slug `pick-a-beetle`,
título, autor e fonte (revista+edição+página) livres no catálogo,
em `repo/` e em todas as `sequencia-*/`, incluindo variantes com e
sem hífen (o mesmo autor tem City Lander já convertido, jogo
diferente). Candidatos evitados por duplicado/variante: Cover the
Box (mesmo jogo tradicional do Shut the Box já convertido) e
Holed-Up (título alternativo do Alien Lure já convertido), entre
outros. A pasta reservada `the-sow-and-the-bitch/` foi renomeada
para `pick-a-beetle/` só após confirmar que o destino não existia.

## Como jogar

Você e a CPU montam um besouro cada um, lado a lado. O dado gira na
tela ciclando 1–6; trave a face certa com **M** (teclado) ou fogo
(joystick 1). Partes do besouro tradicional, 13 no total:

- **6** corpo (1) · **5** cabeça (1, exige corpo) · **4** perna
  (6, exige corpo) · **3** antena (2, exige cabeça) · **2** olho
  (2, exige cabeça) · **1** rabo (1, exige corpo).

Face que não serve passa a vez; depois da sua jogada a CPU rola o
dado. Completar as 13 partes antes da CPU vence a rodada (+100,
+10 por parte); a CPU completar primeiro custa 1 das 3 vidas.
Limite de 90 rolagens por rodada: no fim, quem tem mais partes
vence; empate repete a rodada. Demorar para travar também passa a
vez.

- **A** nível: fácil (CPU distraída, desperdiça parte das jogadas
  boas e o dado gira mais devagar), normal, difícil (CPU rola de
  novo uma vez se a face não servir e o dado gira mais rápido).
- **B** cota: 2 ou 3 besouros completos. Na metade da cota, vida
  extra; bônus da cota 300 + 100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa (ENTER volta, R recomeça, T título).
- Quem começa escolhe o controle (teclado ou joystick 1), sem
  misturar. **Q** é inerte no teclado (é o "baixo" do joystick 1).
- Textos em pt-BR sem acentos.

Adaptações declaradas: dado girando travável por tempo (no jogo
tradicional o dado é rolado), CPU como oponente, cota/vidas/bônus
no molde da frente, limite de rolagens e tempo para travar.

## Versões e fitas

Mesmo fonte C (`src/pick-a-beetle.c`), 3 versões × 2 fitas = 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build
(z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`):

| Versão | Gaming/TLOAD | Reserva BASIC (LOAD+RUN) |
|---|---|---|
| CG6 colorida | `pick-a-beetle.wav/.cas` | `pick-a-beetle-basic.wav/.cas` |
| RG6 fiel mono preto sobre branco (`-DMONO`) | `pick-a-beetle-mono.wav/.cas` | `pick-a-beetle-mono-basic.wav/.cas` |
| SG6 em blocos (`-DSG6`, placar em blocos) | `pick-a-beetle-sg6.wav/.cas` | `pick-a-beetle-sg6-basic.wav/.cas` |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito, desenho incremental (só o
besouro/dado que mudou). CG6: fundo azul, textos amarelos, destaque
vermelho. RG6: preto sobre branco. SG6: tela cheia em blocos
64×48, fundo preto — não mistura texto+blocos.

`BSS_END` dos 6 builds (todos < $4000, cabem em 16 KB):

| Build | BSS_END |
|---|---|
| `pick-a-beetle` | $30E3 |
| `pick-a-beetle-basic` | $32C1 |
| `pick-a-beetle-mono` | $3108 |
| `pick-a-beetle-mono-basic` | $32E6 |
| `pick-a-beetle-sg6` | $31E5 |
| `pick-a-beetle-sg6-basic` | $33C3 |

## Previews e smoke test

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png` (besouro completo
do jogador, dado, HUD e título legíveis nas 3 versões).

Smoke `tests/smoke_z80.py` sem pokes, piloto que lê a face do dado
e as partes e trava nas faces necessárias:

- CG6: **81/81 OK**
- RG6: **82/82 OK** (checagem extra preto sobre branco)
- SG6: **81/81 OK**

Cobertura: título, A nível, B cota 2/3, H ajuda, jogo no teclado,
Q inerte, travar o corpo, piloto vence rodadas até a cota (vida
extra na metade, bônus), derrota no difícil errando de propósito
(vidas zeram), pausa ENTER/R/T, cota alternativa, joystick 1
(inclusive baixo via Q e fogo travando), BSS e violações AY reg7.

Ressalvas: o smoke em emulador Z80 não prova fita, som, teclado
físico nem temporização em hardware; SG6 é modo global e o EMU1000
não renderiza SG6; `-Cz--fast` pode exigir recompilar sem a opção
para hardware real. Comportamento descrito de forma neutra, sem
afirmação de teste em hardware/MAME4droid.

## Arquivos

40 itens: `README.md`, `build.sh`, `src/pick-a-beetle.c`,
`tests/smoke_z80.py`, 6 previews e, por build (6), executável,
`.bin`, `.cas`, `.map`, `.wav`. Nada publicado no GitHub; catálogo,
`repo/` e anexos intocados — só esta pasta.
