# Alien — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 270 era **"The Peacock and
the Jackdaw"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Alien**, de Peter Coupe, type-in ZX81
publicado em *Home Computing Weekly* nº 4, **29 de
março a 4 de abril de 1983, pp. 26–27** (Listing 4).
O corpo da edição foi conferido: seção de programas
ZX81 em que se movem as ogivas com as teclas para
destruir os alienígenas, os sobreviventes ficam mais
determinados e, sem ogivas, os aliens vencem — não
é type-in de Spectrum nem de ZX80. Candidatos da
mesma revista descartados: Guess the Number e Simon
Says, cuja mecânica já está convertida no conjunto
(Guess What e Simon).

O slug `alien` estava livre no catálogo, em `repo/`
e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen, título
e fonte; os `alien-*` existentes são outros jogos).
A pasta reservada `the-peacock-and-the-jackdaw/` foi
renomeada para `alien/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Três alienígenas descem derivando para a base.
Mova a mira com **A/Z** (sobe/desce) e **O/P**
(esquerda/direita) e detone a ogiva com **M** (ou
fogo): quem estiver dentro do raio da explosão é
abatido (+100; abate duplo vale +50 extra). Se um
alienígena pousar, custa uma das 3 vidas; se as
ogivas acabarem antes da cota, os aliens vencem.
Quanto mais abates, mais rápidos os sobreviventes.
No placar, **W** é o estoque de ogivas. Na metade
da cota vem uma vida extra, e cumprir a cota dá
bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem descida lenta, raio de explosão 1 e
  mais ogivas; normal, descida média e raio 1;
  difícil, descida rápida, raio 0 (só acerto exato)
  e menos ogivas.
- **B** no título: cota de 12 ou 20 abates.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: mira
móvel em grade 12×7, três alienígenas descendo e
derivando ao mesmo tempo, ogiva que detona na mira
com raio de explosão, pouso custando vida, ogivas
contadas por nível, pontuação por abate, cota com
bônus, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce a mira, **O/P**
esquerda/direita, **M** detona. Joystick 1:
cima/baixo/esquerda/direita move a mira, fogo
detona. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alien.wav` / `alien.cas` | `alien-basic.wav` / `alien-basic.cas` |
| RG6 fiel (preto sobre branco) | `alien-mono.wav` / `alien-mono.cas` | `alien-mono-basic.wav` / `alien-mono-basic.cas` |
| SG6 em blocos | `alien-sg6.wav` / `alien-sg6.cas` | `alien-sg6-basic.wav` / `alien-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| alien | $3238 |
| alien-basic | $3416 |
| alien-mono | $325F |
| alien-mono-basic | $343D |
| alien-sg6 | $3227 |
| alien-sg6-basic | $3405 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: céu azul, alienígenas
verdes de olhos vermelhos, mira e base amarelas,
explosão vermelha. Na SG6 cada bloco tem uma cor
só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 102/102, RG6 103/103
(com a checagem extra de preto sobre branco) e SG6
102/102. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, mira com A/Z e O/P, Q
inerte, detonação gastando ogiva, piloto que move
a mira até o alienígena mais próximo e detona
dentro do raio até cumprir a cota de 12 (com vida
extra na metade), vitória e bônus, derrota no
difícil com os pousos zerando as vidas, pausa com
ENTER/R/T, cota 20 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e BSS <
$4000.

O smoke prova comportamento e desenho em simulação
Z80; não prova carga de fita, som, teclado/joystick
físicos nem temporização em hardware real.
Ressalvas: a SG6 é global (não mistura texto e
blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa
opção. O comportamento é descrito de forma neutra,
sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/alien.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
