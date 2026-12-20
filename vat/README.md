# VAT — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 269 era **"The Ox and the
Frog"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: VAT**, de Dominic Stocqueler, type-in
ZX81 publicado em *Home Computing Weekly* nº 2,
**15 de março de 1983, p. 26**. O índice de type-ins
da revista foi conferido: a máquina do programa é
ZX81 — não é type-in só de Spectrum nem de ZX80.

O slug `vat` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes `vat-1` e `v.a.t`, título e
fonte; Alien e Etch, da mesma revista, foram
descartados porque Alien e Etch-a-Sketch já foram
convertidos). A pasta reservada
`the-ox-and-the-frog/` foi renomeada para `vat/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

A nota fiscal mostra o preço sem imposto e a taxa
VAT (em centésimos): some o imposto ao preço e
confirme, entre 4 cartões de total em grade 2×2, o
total certo, movendo o cursor com **O/P/A/Z** e
confirmando com **M** (ou fogo). Os cartões errados
usam taxas vizinhas da certa. Acerto vale +100 mais
o tempo restante em segundos; cartão errado ou
relógio zerado custa uma das 3 vidas e o total certo
aparece destacado. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais +100
por vida restante. Valores em centavos inteiros
(preço em libras inteiras, imposto exato).

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem preço múltiplo de 10 até 150, taxa 10 ou
  20 e 40 segundos; normal, preço de 25 a 180, taxa
  de 10 a 25 e 30 segundos; difícil, preço de 45 a
  220, taxa 12, 15, 17, 20, 23 ou 25 e 20 segundos.
- **B** no título: cota de 8 ou 12 acertos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: nota
com preço e taxa, 4 cartões de total com taxas
vizinhas nos errados, cursor em grade 2×2,
confirmação com M/fogo, erro e tempo esgotado
custando vida com o total certo mostrado, 3 vidas,
pontuação com bônus de tempo, cota com bônus,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move para os lados,
**A/Z** sobe e desce, **M** confirma. Joystick 1:
direções movem o cursor, fogo confirma. A tecla
**Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `vat.wav` / `vat.cas` | `vat-basic.wav` / `vat-basic.cas` |
| RG6 fiel (preto sobre branco) | `vat-mono.wav` / `vat-mono.cas` | `vat-mono-basic.wav` / `vat-mono-basic.cas` |
| SG6 em blocos | `vat-sg6.wav` / `vat-sg6.cas` | `vat-sg6-basic.wav` / `vat-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| vat | $2CB5 |
| vat-basic | $2E93 |
| vat-mono | $2CE0 |
| vat-mono-basic | $2EBE |
| vat-sg6 | $2D6C |
| vat-sg6-basic | $2F4A |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, textos e cursor
amarelos, molduras e barra de tempo vermelhas,
cartão certo verde. Na SG6 cada bloco tem uma cor
só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 118/118, RG6 119/119
(com a checagem extra de preto sobre branco) e SG6
118/118. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, preço/taxa por nível,
cartão certo conferindo com preço × (100 + taxa) e
cartões distintos, cursor com O/P/A/Z, Q inerte,
piloto que acerta até a metade (com vida extra) e
cumpre a cota, vitória e bônus, derrota no difícil
por tempo esgotado e por cartões errados até zerar
as vidas, pausa com ENTER/R/T, cota 12 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do
AY reg7 e BSS < $4000.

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
`src/vat.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
