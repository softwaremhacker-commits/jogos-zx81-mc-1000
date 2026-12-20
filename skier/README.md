# Skier — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 255 era **"The Belly and the Members"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (os membros do corpo se
rebelam contra a barriga, fazem greve e descobrem que ela
trabalhava por todos). Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Skier**, de Dominic Stocqueler, type-in ZX81
publicado em *Home Computing Weekly* nº 2, **15 de março de
1983, p. 24** (índice de type-ins da revista, com a máquina
ZX81 registrada para o programa).

Candidatos descartados por serem do Spectrum no corpo da
edição, apesar do sumário: Card Gambit (*Sinclair Programs*,
dezembro de 1983, p. 72, Spectrum 48K) e Carol (idem, p. 82,
Spectrum 16K/48K). Searchlight, de *Computer Spy Games*
(Usborne, 1984), também foi descartado: o livro não traz o
ZX81 entre as máquinas das listagens.

O slug `skier` estava livre no catálogo, em `repo/` e em todas
as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte revista+edição+página;
`slalom` é outro jogo, já convertido). A pasta reservada
`the-belly-and-the-members/` foi renomeada para `skier/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

Você desce a pista de neve (arena 16×9, esquiador na fileira
de baixo) e os portais, árvores e pedras descem em sua
direção. Passe pelo vão de cada portal — as duas bandeiras
vermelhas marcam o vão — para contar um portal: vale 50
pontos, mais 25 se estiver agachado ou 10 na postura normal.
Passar fora do portal custa uma vida (são 3). Árvores e pedras
também descem: desviar vale 10 pontos, bater custa uma vida,
e saltar por cima vale 25. Na metade da cota a descida acelera,
e a cada 4 portais fica um pouco mais rápida. Cumprir a cota
dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — descida mais
  rápida e surgimento mais frequente.
- **B** no título: cota de 12 ou 20 portais.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: a descida vira
arena de células com portais de vão largo, árvores e pedras
alternando com os portais; as posturas agachado/normal/freio
mudam a velocidade da descida e o valor do portal; o salto com
recarga, a pontuação, a cota com bônus, vidas, níveis, pausa e
ajuda seguem o padrão das conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** anda para esquerda/direita, **A/Z** muda a
postura (agachado/freio), **M** salta. Joystick 1:
esquerda/direita anda, cima/baixo muda a postura, fogo salta.
A tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `skier.wav` / `skier.cas` | `skier-basic.wav` / `skier-basic.cas` |
| RG6 fiel (preto sobre branco) | `skier-mono.wav` / `skier-mono.cas` | `skier-mono-basic.wav` / `skier-mono-basic.cas` |
| SG6 em blocos | `skier-sg6.wav` / `skier-sg6.cas` | `skier-sg6-basic.wav` / `skier-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| skier | $32FF |
| skier-basic | $34DD |
| skier-mono | $332B |
| skier-mono-basic | $3509 |
| skier-sg6 | $32EA |
| skier-sg6-basic | $34C8 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são redesenhadas).
Na CG6: neve amarela, esquiador e bandeiras vermelhos, árvores
verdes, postes, pedras e textos azuis. Na SG6 cada bloco tem
uma cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 91/91, RG6 92/92 (com a checagem extra de
preto sobre branco) e SG6 91/91. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte, andar
O/P, postura A/Z, salto M, descida avançando, piloto alinhando
com o vão dos portais e desviando dos obstáculos até cumprir
a cota (com metade da cota), vitória e bônus, derrota parado
no difícil até zerar as vidas, pausa com ENTER/R/T, cota 20 e
joystick 1 (inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do AY reg7 e
BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não
renderiza SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem afirmação de
teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/skier.c`, `tests/smoke_z80.py`, 6 previews e, por build
(6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
