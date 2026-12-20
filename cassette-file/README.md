# Cassette File — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 263 era **"The Man and the
Lion"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Cassette File**, de James Broadhurst
e Neal Card, type-in ZX81 16K publicado em
*Sinclair Programs*, **maio de 1985**, seção
Beginner (corpo da edição conferido; a página não
foi localizada no texto digitalizado). Na descrição
pública, o programa guarda o registro das fitas
gravadas do usuário — um fichário das próprias
fitas cassete.

O slug `cassette-file` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-man-and-the-lion/` foi renomeada para
`cassette-file/` só após confirmar que o destino
não existia. Candidatos descartados por serem
Spectrum no corpo da edição: Deerhunt, Banana Leap
e Silverman the Sailor, de setembro de 1983, e
Acid Run, Shore Battery, Harvester, Letter Box,
Oil Post e Earth Defence, de junho de 1984.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

Cada fita que chega pede uma casa da estante de
8 colunas (A a H) por 6 fileiras (1 a 6): a casa
destino fica destacada e o aviso diz, por exemplo,
"ARQUIVE EM E2". Ande com o arquivista até a casa
certa e arquive com **M** (ou fogo) antes que o
tempo da fita acabe — a barra e o relógio do
placar mostram o que resta. Arquivar vale +100,
mais bônus pelo tempo que sobrou; casa errada ou
tempo esgotado custa uma das 3 vidas. Na metade
da cota vem uma vida extra. Cumprir a cota dá
bônus de +300, mais +100 por vida restante. As
fitas arquivadas ficam na estante, com a lombada
à mostra.

- **A** no título: nível (fácil/normal/difícil) —
  25, 18 ou 12 segundos por fita; no difícil o
  destino troca na metade do tempo.
- **B** no título: cota de 8 ou 12 fitas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o
utilitário de registro vira jogo de arquivar fitas
numa estante 8x6 com colunas A-H e fileiras 1-6,
destino sorteado em casa livre anunciado por
referência, passo com O/P/A/Z ou joystick,
arquivar com M/fogo, tempo limite por fita, casa
errada e tempo esgotado custando vida, 3 vidas,
pontuação, cota com bônus, níveis, pausa e ajuda
no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** esquerda/direita, **A/Z**
cima/baixo, **M** arquiva. Joystick 1: direções
andam, fogo arquiva. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com
fita principal (gaming/TLOAD) e fita reserva
(BASIC, LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cassette-file.wav` / `cassette-file.cas` | `cassette-file-basic.wav` / `cassette-file-basic.cas` |
| RG6 fiel (preto sobre branco) | `cassette-file-mono.wav` / `cassette-file-mono.cas` | `cassette-file-mono-basic.wav` / `cassette-file-mono-basic.cas` |
| SG6 em blocos | `cassette-file-sg6.wav` / `cassette-file-sg6.cas` | `cassette-file-sg6-basic.wav` / `cassette-file-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| cassette-file | $2D02 |
| cassette-file-basic | $2EE0 |
| cassette-file-mono | $2D2B |
| cassette-file-mono-basic | $2F09 |
| cassette-file-sg6 | $2D17 |
| cassette-file-sg6-basic | $2EF5 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só as
células que mudam são redesenhadas). Na CG6: fundo
azul, estante e textos amarelos, casa destino
vermelha, fitas arquivadas amarelas e arquivista
vermelho e verde. Na SG6 cada bloco tem uma cor
só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 93/93, RG6 94/94 (com a
checagem extra de preto sobre branco) e SG6 93/93.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, passos com A/Z, Q inerte, piloto
que anda até a casa destino e arquiva até cumprir
a cota (com vida extra na metade), vitória e
bônus, derrota no difícil arquivando na casa errada
até zerar as vidas (com a troca de destino na
metade do tempo conferida), pausa com ENTER/R/T,
cota 12 e joystick 1 (inclusive o baixo via Q)
cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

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

Pasta completa com 40 itens: `README.md`,
`build.sh`, `src/cassette-file.c`,
`tests/smoke_z80.py`, 6 previews e, por build (6),
executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
