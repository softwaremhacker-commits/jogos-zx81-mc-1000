# Clef — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 258 era **"The Fox and the
Weasel"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(a raposa e a doninha). Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não convertido.

**Substituto: Clef**, de Dominic Stocqueler, type-in
ZX81 publicado em *Home Computing Weekly* nº 2, **15 de
março de 1983, p. 27** (índice de type-ins da revista,
com a máquina ZX81 registrada para o programa; na mesma
edição constam Munch, Space Maze e Trap, também ZX81).

O slug `clef` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página). A pasta reservada
`the-fox-and-the-weasel/` foi renomeada para `clef/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

As notas descem a pauta da direita para a esquerda e
você é a clave, que anda pelas colunas 2 a 5 e pelas
fileiras 0 a 8 (a fileira é a altura da nota). Para
tocar, a clave precisa estar na mesma fileira da nota
e você aperta M/fogo quando a nota passa pela coluna
dela: nota comum vale 50 pontos, e a cada quatro notas
vem a nota de ouro, que vale 100 e deixa você afinado
por um tempo (a próxima falha é perdoada). Nota que
passa do limite vermelho ou tocada na altura errada
custa uma vida (são 3); M sem nota na coluna é só
ensaio, com recarga entre um toque e outro. Na metade
da cota as notas aceleram e uma terceira pode estar na
pauta ao mesmo tempo. Cumprir a cota dá bônus de +300,
mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  notas mais rápidas.
- **B** no título: cota de 10 ou 16 notas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a clave
vira jogo de pauta com notas descendo da direita, toque
na altura e na coluna certas, nota de ouro com afinação
que perdoa uma falha, ensaio com recarga, aceleração e
terceira nota na metade da cota, pontuação, cota com
bônus, vidas, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move a clave para
esquerda/direita, **A/Z** sobe/desce, **M** toca.
Joystick 1: direções move, fogo toca. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `clef.wav` / `clef.cas` | `clef-basic.wav` / `clef-basic.cas` |
| RG6 fiel (preto sobre branco) | `clef-mono.wav` / `clef-mono.cas` | `clef-mono-basic.wav` / `clef-mono-basic.cas` |
| SG6 em blocos | `clef-sg6.wav` / `clef-sg6.cas` | `clef-sg6-basic.wav` / `clef-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| clef | $30E8 |
| clef-basic | $32C6 |
| clef-mono | $3111 |
| clef-mono-basic | $32EF |
| clef-sg6 | $317F |
| clef-sg6-basic | $335D |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: pauta verde com linhas
e barras de compasso azuis, clave e textos amarelos,
notas vermelhas, nota de ouro amarela e limite vermelho.
Na SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, mover O/P e A/Z, ensaio com M e a
recarga, nota descendo a pauta, piloto alinhando a
clave na altura da nota alvo e tocando na coluna até
cumprir a cota (com metade da cota e a terceira nota),
vitória e bônus, derrota parado no difícil até zerar as
vidas, pausa com ENTER/R/T, cota 16 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do AY
reg7 e BSS < $4000.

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
`src/clef.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
