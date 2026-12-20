# Builder — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 270 era **"The Porcupine
and the Snakes"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Builder**, de Julian Smith, de
Maidstone, Kent, type-in para o ZX81 básico
publicado em *Sinclair Programs*,
**setembro/outubro de 1982, p. 25**. O corpo da
edição foi conferido: o objetivo é construir uma
fileira de sinais de igual; segurar uma tecla enche
a tela de sinais de maior com um igual no fim de
cada linha, depois o igual anda pela linha e soltar
a tecla o para, tentando juntá-lo ao outro igual —
uma tentativa por linha, de cima para baixo, e ao
chegar embaixo recomeça do topo. O corpo diz
expressamente que é um jogo para o ZX81 básico —
não é type-in de Spectrum nem de ZX80. Candidato
descartado pelo corpo da mesma edição: Bean Cup
(p. 9) roda no ZX-80. Skittles, da mesma página 25,
já tinha sido convertido.

O slug `builder` e o título estavam livres no
catálogo, em `repo/` e em todas as `sequencia-*/`
(conferido antes de fixar, incluindo variantes com
e sem hífen, título e fonte revista+edição+página;
Dam Builder é outro jogo). A pasta reservada
`the-porcupine-and-the-snakes/` foi renomeada para
`builder/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

O tijolo "=" corre sozinho pela fileira atual, da
esquerda para a direita, rumo à zona do outro "="
(8 fileiras, 16 células). Aperte **M** (ou fogo)
para pará-lo: parar dentro da zona assenta o tijolo
na parede e vale +100, parar no centro exato vale
+50 extra, e assentar em ritmo rápido vale outros
+50. Parar fora da zona — ou deixar o tijolo passar
do fim da fileira — derruba o tijolo e custa uma
das 3 vidas. **P** acelera o tijolo e **O** volta ao
ritmo normal. No placar, **D** é quanto falta para
o fim da fileira. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais +100
por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem zona de 3 células e tijolo lento;
  normal, zona de 2; difícil, zona de 1 célula e
  tijolo rápido.
- **B** no título: cota de 8 ou 12 tijolos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o
tijolo corre sozinho e é parado com um toque (no
original, segurar/soltar qualquer tecla), zona alvo
sorteada por fileira com largura por nível, ritmo
rápido com bônus, centro exato com bônus, 3 vidas,
pontuação por tijolo assentado, cota com bônus,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **M** para o tijolo, **P** acelera,
**O** ritmo normal. Joystick 1: fogo para o tijolo,
direita/cima acelera, esquerda/baixo ritmo normal.
A tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `builder.wav` / `builder.cas` | `builder-basic.wav` / `builder-basic.cas` |
| RG6 fiel (preto sobre branco) | `builder-mono.wav` / `builder-mono.cas` | `builder-mono-basic.wav` / `builder-mono-basic.cas` |
| SG6 em blocos | `builder-sg6.wav` / `builder-sg6.cas` | `builder-sg6-basic.wav` / `builder-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| builder | $2AFB |
| builder-basic | $2CD9 |
| builder-mono | $2B20 |
| builder-mono-basic | $2CFE |
| builder-sg6 | $2BEC |
| builder-sg6-basic | $2DCA |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, tijolo que corre
e textos amarelos, tijolos assentados vermelhos. Na
SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 107/107, RG6 108/108
(com a checagem extra de preto sobre branco) e SG6
107/107. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, acelerar com P e voltar
ao ritmo normal com O, Q inerte, piloto que para o
tijolo na zona até cumprir a cota de 8 (com vida
extra na metade), vitória e bônus, derrota no
difícil parando cedo demais até zerar as vidas,
pausa com ENTER/R/T, cota 12 e joystick 1 (inclusive
o baixo via Q) cumprindo a cota, além de porta de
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
`src/builder.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
