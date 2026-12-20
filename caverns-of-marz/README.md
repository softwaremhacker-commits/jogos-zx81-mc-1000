# Caverns of Marz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 267 era **"The Mouse, the
Frog and the Hawk"** (fábula de Esopo). Nas buscas
não apareceu edição ZX81/TS1000 confirmada desse
título — só a fábula. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Caverns of Marz**, de M P Hargreaves,
type-in ZX81 publicado em *Home Computing Weekly*
nº 27, **6 de setembro de 1983, pp. 9–10**. O índice
de type-ins da revista foi conferido: a máquina do
programa é ZX81 — não é type-in de Spectrum nem
de ZX80 (candidatos Acid Run, de *Sinclair
Programs*, junho de 1984, p. 21, e Ladders/Shore
Battery/Harvester/Letter Box da mesma edição foram
descartados por serem Spectrum no corpo da revista;
Dodgem foi descartado por Dodgems já convertido e
Sequences por Sequence já convertido).

O slug `caverns-of-marz` estava livre no catálogo,
em `repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-mouse-the-frog-and-the-hawk/` foi renomeada
para `caverns-of-marz/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o explorador numa caverna de Marz de 16×9
casas, com paredes de rocha e passagens alternadas.
Encoste num cristal para recolhê-lo (+100). Com
**M** (ou fogo) você usa a picareta nas casas
vizinhas, quebrando rocha e esfriando lava
(+25 cada), mas a carga é limitada — cada cristal
repõe uma carga. A lava se espalha pela caverna
com o tempo (com teto por nível) e pisar nela
custa uma das 3 vidas. A escotilha de saída fica
sob a cinza no canto superior direito e só se
revela quando a cota de cristais é cumprida; a
bússola no placar (N/S/E/O) aponta para ela.
Chegar à escotilha com a cota cumprida vence, com
bônus de +300, mais +100 por vida restante. Na
metade da cota vem uma vida extra.

- **A** no título: nível (fácil/normal/difícil) —
  muda a velocidade com que a lava se espalha, o
  teto dela e o número inicial (3/5/7).
- **B** no título: cota de 8 ou 12 cristais.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
caverna desenhada na tela com paredes de rocha,
cristais a recolher ao encostar, lava que se
espalha casa a casa com o tempo, picareta com
M/fogo quebrando rocha e esfriando lava vizinha
com carga limitada reposta no cristal, escotilha
sob a cinza revelada ao cumprir a cota, bússola de
letras no placar, 3 vidas, pontuação, cota com
bônus, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** anda, **M** picareta.
Joystick 1: direções andam, fogo usa a picareta. A
tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `caverns-of-marz.wav` / `caverns-of-marz.cas` | `caverns-of-marz-basic.wav` / `caverns-of-marz-basic.cas` |
| RG6 fiel (preto sobre branco) | `caverns-of-marz-mono.wav` / `caverns-of-marz-mono.cas` | `caverns-of-marz-mono-basic.wav` / `caverns-of-marz-mono-basic.cas` |
| SG6 em blocos | `caverns-of-marz-sg6.wav` / `caverns-of-marz-sg6.cas` | `caverns-of-marz-sg6-basic.wav` / `caverns-of-marz-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| caverns-of-marz | $32EA |
| caverns-of-marz-basic | $34C8 |
| caverns-of-marz-mono | $3315 |
| caverns-of-marz-mono-basic | $34F3 |
| caverns-of-marz-sg6 | $32E1 |
| caverns-of-marz-sg6-basic | $34BF |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: caverna azul, textos e
cristais amarelos, lava e explorador vermelhos,
rocha verde. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 94/94, RG6 95/95 (com a
checagem extra de preto sobre branco) e SG6 94/94.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, andar com Z/A, picareta gastando
carga, Q inerte, piloto que recolhe os cristais por
busca de caminho (esfriando lava quando o caminho
fecha) até cumprir a cota (com vida extra na
metade) e sai pela escotilha revelada, vitória e
bônus, derrota pisando na lava no difícil até zerar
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
`src/caverns-of-marz.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
