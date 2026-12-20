# Master Code — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 266 era **"The Mouse and
the Cat"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 distinta confirmada
desse título — só a fábula e jogos de gato e rato
de outras máquinas. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Master Code**, de **Derek Sorensen**,
type-in ZX81 publicado em *Home Computing Weekly*
**nº 4, 29 de março de 1983, p. 43** (linha do
índice compilado dos type-ins das 19 primeiras
edições da revista: `830329,004,43,Master Code,
Derek Sorensen,ZX81` — corpo ZX81, não type-in de
Spectrum nem de ZX80). É título e fonte distintos
do Mastermind já convertido na sequência 20.

O slug `master-code` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte revista+edição+página). A
pasta reservada `the-mouse-and-the-cat/` foi
renomeada para `master-code/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a descrição detalhada do original não foi
localizada, então a mecânica foi recriada a partir
do título/gênero (quebra de código), com as
adaptações declaradas abaixo.

## Como jogar

Um código secreto de **4 peças** fica coberto no
topo da tela; peças podem se repetir. Monte sua
tentativa na linha atual: **O/P** escolhe a peça,
**A/Z** troca o símbolo dela (cada símbolo tem
forma própria, legível também no preto e branco),
e **M** sobre o botão OK envia a tentativa. Você
tem **8 tentativas** e um relógio por código.

A resposta vem em pinos à direita da linha e na
mensagem: pino **cheio** é peça certa no lugar
certo (+10 cada), pino **vazado** é peça certa fora
do lugar. Quebrar o código vale +200, mais +25 por
tentativa restante, e revela o segredo. Ficar sem
tentativas ou sem tempo custa uma das 3 vidas e
também revela o segredo. Cumprir a cota de códigos
vence, com bônus de +300, mais +100 por vida
restante. Na metade da cota vem uma vida extra.

- **A** no título: nível (fácil/normal/difícil) —
  muda o número de símbolos possíveis (4/5/6) e o
  relógio por código (240/180/120 s).
- **B** no título: cota de 3 ou 5 códigos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
código de 4 peças com repetição, 8 tentativas,
pinos cheios/vazados, relógio por código, 3 vidas,
pontuação, cota com bônus, vida extra na metade,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** escolhe a peça, **A/Z**
troca o símbolo, **M** troca a peça ou envia no OK.
Joystick 1: esquerda/direita escolhe, cima/baixo
troca, fogo troca ou envia no OK. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `master-code.wav` / `master-code.cas` | `master-code-basic.wav` / `master-code-basic.cas` |
| RG6 fiel (preto sobre branco) | `master-code-mono.wav` / `master-code-mono.cas` | `master-code-mono-basic.wav` / `master-code-mono-basic.cas` |
| SG6 em blocos | `master-code-sg6.wav` / `master-code-sg6.cas` | `master-code-sg6-basic.wav` / `master-code-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| master-code | $31D1 |
| master-code-basic | $33AF |
| master-code-mono | $31F1 |
| master-code-mono-basic | $33CF |
| master-code-sg6 | $31FA |
| master-code-sg6-basic | $33D8 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, textos amarelos,
peças e pinos em cores próprias por símbolo. Na SG6
cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 100/100, RG6 101/101
(com a checagem extra de preto sobre branco) e SG6
100/100. O roteiro cobre título, A nível, B cota,
H ajuda, início no teclado, escolher peça com O/P,
trocar símbolo com A/Z, Q inerte, envio errado com
pinos e queda das tentativas, piloto que monta a
tentativa certa lendo o estado (sem pokes) e quebra
os 3 códigos da cota (com vida extra na metade),
vitória e bônus, derrota no difícil falhando três
códigos até zerar as vidas, pausa com ENTER/R/T,
cota 5 e joystick 1 (inclusive o baixo via Q
trocando a peça) quebrando a cota, além de porta de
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
`src/master-code.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
