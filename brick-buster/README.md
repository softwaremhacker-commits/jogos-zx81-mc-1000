# Brick Buster — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 273 era **"The Tortoise
and the Eagle"** (fábula de Esopo). Nas buscas
não apareceu edição ZX81/TS1000 confirmada desse
título — só a fábula. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Brick Buster**, de **Paul Thomson**,
type-in para ZX81/TS1000 publicado na revista
*SYNC*, **v3 n5, setembro/outubro de 1983,
pp. 110–112**. A descrição pública foi conferida:
ganhar pontos derrubando o máximo de tijolos da
área de jogo, com placar e recorde na tela e a
parte ativa em código de máquina para ação
rápida; a raquete consta da errata da edição
seguinte. Não é type-in de Spectrum nem de ZX80:
a *SYNC* só cobria ZX80/ZX81 e o índice da edição
marca o programa para ZX81/TS1000.

O slug `brick-buster` (e a variante
`brickbuster`) estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título, autor e fonte). A pasta reservada
`the-tortoise-and-the-eagle/` foi renomeada para
`brick-buster/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

A raquete, na fileira de baixo da arena 20×10,
rebate a bola diagonal contra a parede de
tijolos 10×3 (30 tijolos, cada um com 2 casas de
largura). Mova a raquete com **O/P**; **M** (ou
fogo) solta a bola da raquete e, com a bola em
jogo, freia a bola por um instante. A ponta da
raquete muda o sentido da bola. Tijolo vale +10,
parede limpa vale +100 e bola que cai custa uma
das 3 vidas. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante. O **W** do placar mostra
quantos tijolos faltam na parede.

- **A** no título: nível (fácil/normal/difícil) —
  sobe a velocidade da bola e entram tijolos
  duros de 2 golpes na fileira de cima (4 no
  normal, 10 no difícil; rachar o duro vale +5).
- **B** no título: cota de 2 ou 3 paredes limpas
  (no original, era uma parede só, pelo placar e
  pelo recorde).
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
parede 10×3 em arena 20×10, cota de paredes com
vidas, tijolos duros, freio com M/fogo, níveis,
pausa e ajuda, no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move a raquete, **M**
solta/freia. Joystick 1: esquerda/direita move a
raquete, fogo solta/freia. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `brick-buster.wav` / `brick-buster.cas` | `brick-buster-basic.wav` / `brick-buster-basic.cas` |
| RG6 fiel (preto sobre branco) | `brick-buster-mono.wav` / `brick-buster-mono.cas` | `brick-buster-mono-basic.wav` / `brick-buster-mono-basic.cas` |
| SG6 em blocos | `brick-buster-sg6.wav` / `brick-buster-sg6.cas` | `brick-buster-sg6-basic.wav` / `brick-buster-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| brick-buster | $3042 |
| brick-buster-basic | $3220 |
| brick-buster-mono | $303A |
| brick-buster-mono-basic | $3218 |
| brick-buster-sg6 | $3123 |
| brick-buster-sg6-basic | $3301 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a casa
antiga da bola, a raquete e o tijolo atingido são
desenhados). Na CG6: fundo azul, tijolos
vermelhos, amarelos e verdes por fileira, raquete
e moldura amarelas, bola vermelha. Na SG6 cada
bloco tem uma cor só, então o placar e os desenhos
são em blocos semigrafados sobre fundo preto
(fileira de cima vermelha, as de baixo verdes por
partilharem célula, raquete e bola vermelhas,
moldura amarela).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 92/92, RG6 93/93
(com a checagem extra de preto sobre branco) e SG6
92/92. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, bola na raquete, grade
com 30 tijolos sem duros no fácil, Q inerte,
raquete com O/P, soltar a bola com M, piloto que
segue a bola com a raquete até limpar as 2 paredes
da cota (com vida extra na metade), vitória e
bônus, derrota no difícil estacionando a raquete
até zerar as vidas (com tijolos duros conferidos
na grade), pausa com ENTER/R/T, cota 3 e
joystick 1 (inclusive o baixo via Q) limpando uma
parede, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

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
`src/brick-buster.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
