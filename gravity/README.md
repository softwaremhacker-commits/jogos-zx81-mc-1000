# Gravity — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 258 era **"The Fox and the
Hedgehog"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(a raposa cheia de pulgas recusa a ajuda do ouriço,
porque as pulgas já saciadas seriam trocadas por outras
famintas). Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Gravity**, de Paul Ralphs, type-in ZX81 1K
publicado em *Sinclair Programs*, **maio/junho de 1982,
p. 12** (corpo da edição conferido: os aliens espalham
lixo pelo universo e a lata de lixo terrena desce a tela
pela gravidade limpando o sistema solar; as teclas movem
a lata para os lados e para cima, e sair da tela encerra
o jogo — na mesma página, o relógio Clock; outros
programas da edição, como Chasvaders, são ZX80, e foram
descartados por isso).

O slug `gravity` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página; não há outro Gravity convertido).
A pasta reservada `the-fox-and-the-hedgehog/` foi
renomeada para `gravity/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Você é a lata de lixo no topo de uma arena cercada
(16×9) e a gravidade puxa a lata para baixo sem parar.
Colete o detrito que surge no campo: vale 50 pontos, e
a cada quatro detritos vem o detrito de ouro, que vale
100 e deixa você invencível por um tempo. Pousar no
fundo vale +10 e começa uma nova descida. Dois blocos
de sucata perseguem a lata passo a passo; bloco que
encosta custa uma vida (são 3). O impulso com M/fogo
sobe duas casas contra a gravidade, com recarga entre
um impulso e outro; atravessar um bloco no impulso ou
invencível o espanta de volta para o canto e vale +25.
Na metade da cota a gravidade aperta, os blocos
aceleram e um terceiro entra no campo. Cumprir a cota
dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  gravidade e blocos mais rápidos.
- **B** no título: cota de 10 ou 16 detritos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a descida
vira arena de células com detrito surgindo um de cada
vez, detrito de ouro com invencibilidade, pouso no
fundo com nova descida em vez de fim de jogo ao sair da
tela, blocos de sucata perseguindo passo a passo (o
terceiro na metade da cota), impulso de duas casas com
recarga que espanta bloco, pontuação, cota com bônus,
vidas, níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A** sobe contra a gravidade, **Z** desce mais rápido,
**M** dá o impulso. Joystick 1: direções move, fogo dá
o impulso. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `gravity.wav` / `gravity.cas` | `gravity-basic.wav` / `gravity-basic.cas` |
| RG6 fiel (preto sobre branco) | `gravity-mono.wav` / `gravity-mono.cas` | `gravity-mono-basic.wav` / `gravity-mono-basic.cas` |
| SG6 em blocos | `gravity-sg6.wav` / `gravity-sg6.cas` | `gravity-sg6-basic.wav` / `gravity-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| gravity | $3642 |
| gravity-basic | $3820 |
| gravity-mono | $365E |
| gravity-mono-basic | $383C |
| gravity-sg6 | $3636 |
| gravity-sg6-basic | $3814 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: espaço azul, lata e
textos amarelos, detritos e blocos de sucata vermelhos.
Na SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 95/95, RG6 96/96 (com a checagem
extra de preto sobre branco) e SG6 95/95. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, impulso de duas
casas com M e a recarga, a gravidade puxando a lata,
blocos perseguindo, piloto em BFS até o detrito fugindo
dos blocos até cumprir a cota (com metade da cota e o
terceiro bloco), vitória e bônus, derrota parado no
difícil até zerar as vidas, pausa com ENTER/R/T, cota
16 e joystick 1 (inclusive o baixo via Q) cumprindo a
cota, além de porta de vídeo, ausência de violação de
direção do AY reg7 e BSS < $4000.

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
`src/gravity.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
