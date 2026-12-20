# Surround — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 271 era **"The Quack Frog"**
(fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula
(o Quack! de 2014 é outro jogo, já convertido).
Sem edição confirmada, foi feita a troca declarada
por um type-in ZX81 ainda não convertido.

**Substituto: Surround**, de J Winchester, type-in
para o ZX81 16K publicado em *Sinclair Programs*,
**novembro/dezembro de 1982, p. 44**. O corpo da
edição foi conferido: dois jogadores em movimento
contínuo, sem cruzar as próprias trilhas nem as do
adversário e sem bater na parede ou no placar;
quem bate dá um ponto ao outro e vence quem fizer
15. O preto usa as teclas 1–5 (sobe), Z–V (desce),
Q–T (direita) e A–G (esquerda); o cinzento, 6–0,
B–M, Y–P e H–ENTER. Não é type-in de Spectrum nem
de ZX80 (na mesma edição, Zag-blasters, p. 45, é
de Spectrum e foi evitado).

O slug `surround` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título, autor e fonte). A pasta reservada
`the-quack-frog/` foi renomeada para `surround/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Você é o preto e a CPU é o cinzento. As duas
trilhas andam sem parar numa arena 20×10: vire com
**A/Z** (sobe/desce) e **O/P** (esquerda/direita)
— voltar sobre a própria trilha não é aceito — e
segure **M** (ou fogo) para acelerar. Bater na
trilha, na parede ou de frente com a CPU custa uma
das 3 vidas e dá ponto à CPU; se a CPU bater, a
rodada é sua (+100, mais +1 por movimento). Cada
rodada tem limite de movimentos (o **W** do
placar): no fim, quem tiver mais trilha vence a
rodada, e empate repete a rodada. Na metade da
cota vem uma vida extra, e cumprir a cota dá bônus
de +300, mais +100 por vida restante. Se as vidas
acabarem ou a CPU fizer a cota antes, ela vence.

- **A** no título: nível (fácil/normal/difícil) —
  no fácil a CPU escolhe ao acaso entre os rumos
  seguros, sem olhar adiante; no normal e no
  difícil ela avalia o espaço à frente, e a
  velocidade das trilhas sobe com o nível.
- **B** no título: cota de 3 ou 5 rodadas vencidas
  (no original, vencia quem fizesse 15 pontos).
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: um
jogador contra a CPU em vez de dois jogadores no
mesmo teclado, arena 20×10, cota de rodadas com
vidas e bônus no padrão das conversões, limite de
movimentos por rodada com desempate pela trilha
maior, turbo no M/fogo, níveis, pausa e ajuda.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O/P**
esquerda/direita, **M** acelera. Joystick 1:
cima/baixo/esquerda/direita vira a trilha, fogo
acelera. A tecla **Q** é inerte no teclado, pois é
o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `surround.wav` / `surround.cas` | `surround-basic.wav` / `surround-basic.cas` |
| RG6 fiel (preto sobre branco) | `surround-mono.wav` / `surround-mono.cas` | `surround-mono-basic.wav` / `surround-mono-basic.cas` |
| SG6 em blocos | `surround-sg6.wav` / `surround-sg6.cas` | `surround-sg6-basic.wav` / `surround-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| surround | $30F7 |
| surround-basic | $32D5 |
| surround-mono | $311E |
| surround-mono-basic | $32FC |
| surround-sg6 | $31E2 |
| surround-sg6-basic | $33C0 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a cabeça
nova é desenhada; a antiga vira trilha). Na CG6:
fundo azul, sua trilha verde de cabeça amarela,
trilha e cabeça da CPU vermelhas, moldura amarela.
Na SG6 cada bloco tem uma cor só, então o placar e
os desenhos são em blocos semigrafados sobre fundo
preto (sua trilha verde, a da CPU azul de cabeça
vermelha).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 93/93, RG6 94/94
(com a checagem extra de preto sobre branco) e SG6
93/93. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, posições e grade
iniciais, Q inerte, viradas com Z/O/A/P, turbo com
M, piloto que lê a grade e escolhe o rumo de maior
espaço livre até cumprir a cota de 3 rodadas (com
vida extra na metade), vitória e bônus, derrota no
difícil com as batidas zerando as vidas, pausa com
ENTER/R/T, cota 5 e joystick 1 (inclusive o baixo
via Q) vencendo uma rodada, além de porta de
vídeo, ausência de violação de direção do AY reg7
e BSS < $4000.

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
`src/surround.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
