# Treasure Hunt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 265 era **"The Monkey and
the Cat"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Treasure Hunt**, de Paul Sherwood,
type-in ZX81 16K publicado em *Sinclair Programs*,
**setembro/outubro de 1982, p. 14** (corpo da edição
conferido: "16K ZX-81"; na mesma edição, Bean Cup é
ZX80 e Paintpad é Spectrum, descartados). Na descrição
pública, o jogo é uma rede de 21 cavernas com monstros
e fungos venenosos: recolher o tesouro e depositar na
caverna de entrada, no máximo 5 sacos por vez e o peso
atrasa o passo; flecha mata monstro e abre caminho nos
fungos, e flechas novas só na entrada, em troca de
tesouro; placar de monstro ×5 e tesouro ×10.

O slug `treasure-hunt` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes
de fixar, incluindo variantes com e sem hífen, título
e fonte). A pasta reservada `the-monkey-and-the-cat/`
foi renomeada para `treasure-hunt/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Cada caverna tem 4 sacos de tesouro entre fungos que
bloqueiam o passo e monstros que perseguem você.
Pegue os sacos (mochila até 5, e cada saco pesa e
deixa o passo mais lento) e deposite na entrada, em
baixo: cada saco vale +100 e repõe 1 flecha. A flecha
(**M** ou fogo) sai na direção do olhar: mata monstro
(+50) ou abre um fungo. Monstro que encosta, ou o
relógio da caverna acabar, custa uma das 3 vidas.
Na metade da cota vem uma vida extra. Cumprir a cota
dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — 1, 2
  ou 3 monstros, mais fungos e relógio de 90, 75 ou
  60 segundos por caverna.
- **B** no título: cota de 6 ou 10 sacos depositados.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a rede
de 21 cavernas vira uma caverna 16×9 por vez, com
entrada embaixo, fungos que bloqueiam (não matam),
monstros que perseguem em um eixo por vez, flecha na
direção do olhar em vez de F+direção, depósito que
repõe flecha por saco em vez de compra separada,
relógio por caverna, 3 vidas, pontuação, cota com
bônus, níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O/P**
esquerda/direita, **M** flecha. Joystick 1: direções
andam, fogo flecha. A tecla **Q** é inerte no teclado,
pois é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `treasure-hunt.wav` / `treasure-hunt.cas` | `treasure-hunt-basic.wav` / `treasure-hunt-basic.cas` |
| RG6 fiel (preto sobre branco) | `treasure-hunt-mono.wav` / `treasure-hunt-mono.cas` | `treasure-hunt-mono-basic.wav` / `treasure-hunt-mono-basic.cas` |
| SG6 em blocos | `treasure-hunt-sg6.wav` / `treasure-hunt-sg6.cas` | `treasure-hunt-sg6-basic.wav` / `treasure-hunt-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| treasure-hunt | $344E |
| treasure-hunt-basic | $362C |
| treasure-hunt-mono | $346F |
| treasure-hunt-mono-basic | $364D |
| treasure-hunt-sg6 | $3467 |
| treasure-hunt-sg6-basic | $3645 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a célula
que muda é redesenhada). Na CG6: caverna azul, fungos
verdes, sacos amarelos de nó vermelho, monstros
vermelhos e explorador amarelo. Na SG6 cada bloco tem
uma cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 87/87, RG6 88/88 (com a
checagem extra de preto sobre branco) e SG6 87/87.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, passo em direção livre, Q inerte,
flecha, piloto BFS que recolhe sacos fugindo dos
monstros e deposita até cumprir a cota (com vida
extra na metade), vitória e bônus, derrota andando
até o monstro no difícil até zerar as vidas, pausa
com ENTER/R/T, cota 10 e joystick 1 (inclusive o
baixo via Q) cumprindo a cota, além de porta de
vídeo, ausência de violação de direção do AY reg7 e
BSS < $4000.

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
`src/treasure-hunt.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
