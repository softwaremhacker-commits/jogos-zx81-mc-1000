# Junior Maths — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 267 era **"The Mouse and
the Frog"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Junior Maths**, de Dominic
Stocqueler, type-in ZX81 publicado em *Home
Computing Weekly* nº 2, **15 de março de 1983,
p. 28**. O índice de type-ins da revista foi
conferido: a máquina do programa é ZX81 — não é
type-in de Spectrum nem de ZX80.

O slug `junior-maths` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte; é distinto de Junior
Jackpot, já convertido, e de Sequence/Sequences).
A pasta reservada `the-mouse-and-the-frog/` foi
renomeada para `junior-maths/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o aluno numa sala de aula de 16×9 casas, com
carteiras e passagens alternadas. A conta aparece
na lousa embaixo (ex.: `9+5=? 14/12/15`) e três
cartões numerados 1, 2 e 3 estão espalhados pela
sala, na ordem das respostas mostradas. Encoste no
cartão da resposta certa para acertar (+100);
encostar no errado custa uma das 3 vidas, e o
tempo por pergunta também — nos últimos segundos o
placar mostra a contagem. Com **M** (ou fogo) você
usa uma dica que risca um cartão errado (+10), uma
dica por pergunta, com carga limitada (começa com
3, cada acerto repõe uma, até 5). Os borrões de
tinta se espalham pelas áreas largas da sala (com
teto por nível; no teto, um borrão seca, para a
sala nunca selar) e pisar num custa uma vida.
Cumprir a cota de acertos vence, com bônus de
+300, mais +100 por vida restante. Na metade da
cota vem uma vida extra.

- **A** no título: nível (fácil/normal/difícil) —
  muda a faixa das contas (fácil: soma e subtração
  até 10; normal: até 21 e tabuada curta; difícil:
  até 50, tabuada e divisão exata), o tempo por
  pergunta (50/35/25 s) e os borrões iniciais
  (3/5/7).
- **B** no título: cota de 8 ou 12 acertos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: sala
de aula desenhada na tela com carteiras, conta na
lousa com três respostas, cartões numerados a
encostar, dica com M/fogo riscando um cartão
errado com carga limitada reposta no acerto,
borrões de tinta que se espalham com o tempo pelas
áreas largas (corredores, passagens e entorno dos
cartões protegidos, borrão seca no teto), tempo
por pergunta, 3 vidas, pontuação, cota com bônus,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** anda, **M** dica.
Joystick 1: direções andam, fogo usa a dica. A
tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com
fita principal (gaming/TLOAD) e fita reserva
(BASIC, LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `junior-maths.wav` / `junior-maths.cas` | `junior-maths-basic.wav` / `junior-maths-basic.cas` |
| RG6 fiel (preto sobre branco) | `junior-maths-mono.wav` / `junior-maths-mono.cas` | `junior-maths-mono-basic.wav` / `junior-maths-mono-basic.cas` |
| SG6 em blocos | `junior-maths-sg6.wav` / `junior-maths-sg6.cas` | `junior-maths-sg6-basic.wav` / `junior-maths-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| junior-maths | $3933 |
| junior-maths-basic | $3B11 |
| junior-maths-mono | $3960 |
| junior-maths-mono-basic | $3B3E |
| junior-maths-sg6 | $3971 |
| junior-maths-sg6-basic | $3B4F |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que
muda é redesenhado). Na CG6: lousa verde, textos e
carteiras amarelos, borrões e detalhes vermelhos,
aluno de azul. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 99/99, RG6 100/100 (com
a checagem extra de preto sobre branco) e SG6
99/99. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, andar com Z/A, dica
riscando cartão e gastando carga, Q inerte, piloto
que encosta no cartão certo por busca de caminho
até cumprir a cota (com vida extra na metade),
vitória e bônus, derrota pisando nos borrões no
difícil até zerar as vidas, cartão errado custando
vida, pausa com ENTER/R/T, cota 12 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além
de porta de vídeo, ausência de violação de direção
do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação
Z80; não prova carga de fita, som, teclado/joystick
físicos nem temporização em hardware real.
Ressalvas: a SG6 é global (não mistura texto e
blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e
para hardware real pode ser preciso recompilar sem
essa opção. O comportamento é descrito de forma
neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`,
`build.sh`, `src/junior-maths.c`,
`tests/smoke_z80.py`, 6 previews e, por build (6),
executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
