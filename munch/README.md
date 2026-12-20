# Munch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 257 era **"The Fawn and His
Mother"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o filhote pergunta por que a mãe, maior e mais rápida
que os cães e com chifres para se defender, foge deles
ao primeiro latido). Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não convertido.

**Substituto: Munch**, de Dominic Stocqueler, type-in
ZX81 publicado em *Home Computing Weekly* nº 2, **15 de
março de 1983, p. 27** (índice de type-ins da revista,
com a máquina ZX81 registrada para o programa; na mesma
edição constam Trap, Mastermind e Starship, também
ZX81).

O slug `munch` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página; `munchees`, `muncher-zx81`,
`monster-muncher` e `blob-muncher` são outros jogos, já
convertidos). A pasta reservada
`the-fawn-and-his-mother/` foi renomeada para `munch/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o comilão numa arena cercada (16×9) e come a
fruta que surge no campo: vale 50 pontos, e a cada
quatro frutas vem a fruta de ouro, que vale 100 e deixa
você invencível por um tempo. Duas aranhas perseguem o
comilão passo a passo; aranha que encosta custa uma
vida (são 3). Correr com M/fogo avança duas casas na
última direção, com recarga entre uma corrida e outra;
atravessar uma aranha correndo ou invencível a espanta
de volta para o canto e vale +25. Na metade da cota as
aranhas aceleram e uma terceira entra no campo. Cumprir
a cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  aranhas mais rápidas.
- **B** no título: cota de 10 ou 16 frutas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o comer
vira arena de células com fruta surgindo uma de cada
vez, fruta de ouro com invencibilidade, aranhas
perseguindo passo a passo (a terceira na metade da
cota), corrida de duas casas com recarga que espanta
aranha, pontuação, cota com bônus, vidas, níveis, pausa
e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A/Z** sobe/desce, **M** corre. Joystick 1: direções
anda, fogo corre. A tecla **Q** é inerte no teclado,
pois é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `munch.wav` / `munch.cas` | `munch-basic.wav` / `munch-basic.cas` |
| RG6 fiel (preto sobre branco) | `munch-mono.wav` / `munch-mono.cas` | `munch-mono-basic.wav` / `munch-mono-basic.cas` |
| SG6 em blocos | `munch-sg6.wav` / `munch-sg6.cas` | `munch-sg6-basic.wav` / `munch-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| munch | $369D |
| munch-basic | $387B |
| munch-mono | $36BF |
| munch-mono-basic | $389D |
| munch-sg6 | $35CC |
| munch-sg6-basic | $37AA |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: campo verde, comilão e
textos amarelos, frutas e aranha extra vermelhas,
aranhas e cerca azuis. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, correr duas casas
com M e a recarga, aranhas perseguindo, piloto em BFS
até a fruta fugindo das aranhas até cumprir a cota (com
metade da cota e a terceira aranha), vitória e bônus,
derrota parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 16 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80;
não prova carga de fita, som, teclado/joystick físicos
nem temporização em hardware real. Ressalvas: a SG6 é
global (não mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram geradas com
`-Cz--fast`, e para hardware real pode ser preciso
recompilar sem essa opção. O comportamento é descrito
de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/munch.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
