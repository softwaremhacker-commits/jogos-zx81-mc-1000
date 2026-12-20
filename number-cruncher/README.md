# Number Cruncher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 260 era **"The Kite and the
Pigeons"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o milhafre vira rei dos pombos e come um por dia). Sem
edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Number Cruncher**, de Allan Jarvis,
type-in ZX81 16K publicado em *Sinclair Programs*,
**julho de 1983, p. 7** (corpo da edição conferido: num
campo cercado por cercas e sebes, acertar os números de
1 a 9 em ordem numérica o mais rápido possível; bater
em cerca ou sebe faz quicar de volta ao campo; número
errado desvia a direção; cronômetro do tempo gasto ao
final. Candidatos descartados por serem Spectrum no
corpo da edição: Deerhunt, Banana Leap e Silverman the
Sailor, de setembro de 1983, além de Two-Stroke Engine e
Golfer; Space Craze já estava convertido e Alphabet
Timer já estava reservado nesta sequência por outro
conversor).

O slug `number-cruncher` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen e a fonte
revista+edição+página; não há outro Number Cruncher
convertido). A pasta reservada
`the-kite-and-the-pigeons/` foi renomeada para
`number-cruncher/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Num campo cercado, com sebes espalhadas, os números de
1 a 9 estão escondidos no capim. Coma os números na
ordem certa, de 1 a 9: o número da vez aparece em
vermelho e vale 50 pontos. Tentar pisar num número
errado faz quicar e custa 25 pontos; bater em cerca ou
sebe também faz quicar, sem custo. Com **M** (ou o fogo
do joystick) você salta duas casas na direção do olhar,
por cima de sebe ou número errado — mas o pouso também
não pode ser sebe, cerca nem número errado. Cada campo
tem relógio, mostrado na barra no topo: fechar o campo
vale 200 pontos mais bônus do tempo restante; se o
relógio zerar, você perde uma vida (são 3) e o campo
recomeça do número 1. Na metade da cota entram mais
sebes nos campos seguintes. Cumprir a cota dá bônus de
+300, mais +100 por vida restante. O sorteio de cada
campo é conferido por busca de caminho: todos os
números são sempre alcançáveis a pé, sem depender do
salto.

- **A** no título: nível (fácil/normal/difícil) —
  relógio do campo mais curto e mais sebes.
- **B** no título: cota de 3 ou 5 campos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o
movimento contínuo com direção vira controle direto por
tecla segurada (inclusive diagonal), o desvio no número
errado vira quique com custo de pontos, e entram salto
com fogo, relógio por campo com vidas, cota de campos
com bônus, pontuação, níveis, pausa e ajuda no padrão
das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** move, **M** salta.
Joystick 1: direções movem, fogo salta. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `number-cruncher.wav` / `number-cruncher.cas` | `number-cruncher-basic.wav` / `number-cruncher-basic.cas` |
| RG6 fiel (preto sobre branco) | `number-cruncher-mono.wav` / `number-cruncher-mono.cas` | `number-cruncher-mono-basic.wav` / `number-cruncher-mono-basic.cas` |
| SG6 em blocos | `number-cruncher-sg6.wav` / `number-cruncher-sg6.cas` | `number-cruncher-sg6-basic.wav` / `number-cruncher-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| number-cruncher | $33A8 |
| number-cruncher-basic | $3586 |
| number-cruncher-mono | $33D0 |
| number-cruncher-mono-basic | $35AE |
| number-cruncher-sg6 | $346D |
| number-cruncher-sg6-basic | $364B |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: campo verde, números e
textos amarelos, cerca e número da vez vermelhos, sebes
azuis. Na SG6 cada bloco tem uma cor só, então o placar
e os desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 87/87, RG6 88/88 (com a checagem
extra de preto sobre branco) e SG6 87/87. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, campo com cerca na borda e nove números,
salto, Q inerte, quique em número errado e na cerca,
piloto por busca em largura que come de 1 a 9 até
cumprir a cota (com metade da cota), vitória e bônus,
derrota parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 5 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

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
`src/number-cruncher.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
