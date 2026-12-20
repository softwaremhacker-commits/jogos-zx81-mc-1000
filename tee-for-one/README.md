# Tee for One — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 261 era **"The Lion and the
Hare"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula (o leão larga a lebre dormindo para caçar um
cervo e perde os dois). Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Tee for One**, de C Burton, type-in
ZX81 16K publicado em *Sinclair Programs*, **maio de
1985, seção Sprogs** (corpo da edição conferido: ao
entardecer no campo de golfe, os amigos já foram
para o clube e o jogador quer embocar antes de se
aposentar, escolhendo os tacos com cuidado; tacos
1, 4, 6 e 8, distância em jardas, fairway, mato,
bunker, pitch, putt, 9 buracos e cartão do
percurso. Candidatos descartados por serem Spectrum
no corpo da edição: Banana Leap, Deerhunt e
Silverman the Sailor, de setembro de 1983;
Satellite Collector, Snooker e Weather Predictor já
estavam convertidos).

O slug `tee-for-one` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem hífen
e a fonte revista+edição+página; não há outro Tee
for One convertido). A pasta reservada
`the-lion-and-the-hare/` foi renomeada para
`tee-for-one/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

Cada buraco é um campo visto de cima, cercado de
árvores: a bola sai do tee à esquerda e o buraco,
com a bandeira, fica no green à direita. Com **M**
(ou o fogo do joystick) você troca o taco — 1 anda
5 casas, 4 anda 4, 6 anda 3, 8 anda 2 e o putter
**P** anda 1 — e a tecla de direção dá a tacada
naquele rumo, inclusive na diagonal. Embocar é
pousar exatamente no buraco. O terreno manda no
comprimento: no mato o taco perde 1 casa, na areia
do bunker anda no máximo 2 e no green só vale o
putter. Cair no lago custa +1 tacada de penalidade
e a bola volta; cair em árvore ou fora do campo faz
quicar, e a tacada conta do mesmo jeito. Cada
buraco tem par 3 ou 4, limite de tacadas (par+4 no
fácil, par+3 no normal, par+2 no difícil) e o
relógio do pôr do sol na barra no topo: estourar o
limite ou o relógio custa uma vida (são 3) e o
buraco recomeça. Fechar o buraco vale 200 pontos,
mais bônus do tempo restante, +50 por tacada abaixo
do par e +200 pelo hole in one. Na metade da cota
entram mais perigos (areia, lago e árvores).
Cumprir a cota dá bônus de +300, mais +100 por vida
restante. O sorteio de cada buraco é conferido por
busca de caminho: o buraco é sempre alcançável.

- **A** no título: nível (fácil/normal/difícil) —
  pôr do sol mais cedo, menos tacadas e mais
  perigos.
- **B** no título: cota de 3 ou 5 buracos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a
distância em jardas e a escolha numérica do taco
viram campo em grade com tacada por direção e
comprimento fixo por taco (com o putter P de 1
casa, que no original era a fase de putt), e entram
relógio do pôr do sol por buraco, limite de
tacadas, vidas, cota de buracos com bônus,
pontuação, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** dá a tacada na
direção, **M** troca o taco. Joystick 1: direções
dão a tacada, fogo troca o taco. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tee-for-one.wav` / `tee-for-one.cas` | `tee-for-one-basic.wav` / `tee-for-one-basic.cas` |
| RG6 fiel (preto sobre branco) | `tee-for-one-mono.wav` / `tee-for-one-mono.cas` | `tee-for-one-mono-basic.wav` / `tee-for-one-mono-basic.cas` |
| SG6 em blocos | `tee-for-one-sg6.wav` / `tee-for-one-sg6.cas` | `tee-for-one-sg6-basic.wav` / `tee-for-one-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| tee-for-one | $3791 |
| tee-for-one-basic | $396F |
| tee-for-one-mono | $3791 |
| tee-for-one-mono-basic | $396F |
| tee-for-one-sg6 | $377A |
| tee-for-one-sg6-basic | $3958 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só as células
que mudam são redesenhadas). Na CG6: fairway verde,
textos e areia amarelos, lago, mato e árvores azuis,
bandeira vermelha. Na SG6 cada bloco tem uma cor
só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 92/92, RG6 93/93 (com a
checagem extra de preto sobre branco) e SG6 92/92.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, campo com árvores na borda,
areia, lago, mato, fairway e green, troca de taco,
Q inerte, quique nas árvores, penalidade no lago,
piloto por busca em largura nas tacadas (taco ×
direção) que emboca até cumprir a cota (com metade
da cota), vitória e bônus, derrota parado no
difícil até o sol se pôr nas 3 vidas, pausa com
ENTER/R/T, cota 5 e joystick 1 (inclusive o baixo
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
`src/tee-for-one.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
