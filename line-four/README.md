# Line Four — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 269 era **"The Oxen and the
Axle-Trees"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Line Four**, type-in da seção ZX-81
de *Sinclair Programs*, **junho de 1983, p. 32**
(autor não consta no OCR consultado). O corpo da
edição foi conferido: o programa está na seção
ZX-81 do sumário, entre Delete the Dots (p. 29) e
Darts (p. 34), separado da seção Spectrum — não é
type-in de Spectrum nem de ZX80. É distinto do
Connect Four comercial da CDS já convertido neste
conjunto: este é o type-in da revista.

O slug `line-four` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo a variante sem hífen,
título e fonte; Aqua Attack e Space Graze, da
mesma revista, já foram convertidos — o segundo é
o Space Craze). A pasta reservada
`the-oxen-and-the-axle-trees/` foi renomeada para
`line-four/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Tabuleiro de 7 colunas por 6 fileiras contra a
CPU. Escolha a coluna com **O/P** e solte a ficha
com **M** (ou fogo): ela cai até o fundo da pilha.
Quatro fichas suas em linha — reta ou diagonal —
vencem a partida; a CPU responde a cada jogada.
Vencer vale +100, mais o tempo restante do
relógio da jogada. Deixar o relógio zerar custa
uma das 3 vidas e passa a vez; a CPU vencer a
partida também custa vida, e empate repete a
partida sem custo. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem CPU que erra metade das vezes e 45
  segundos por jogada; normal, CPU que vence e
  bloqueia, com 30 segundos; difícil, CPU que
  também evita entregar a vitória, com 15
  segundos.
- **B** no título: cota de 3 ou 5 partidas
  vencidas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
partidas contra a CPU com três níveis de força,
relógio por jogada, 3 vidas, pontuação por
partida vencida, cota com bônus, pausa e ajuda no
padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** escolhe a coluna, **M**
solta a ficha. Joystick 1: esquerda/direita
escolhe a coluna, fogo solta. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick
1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com
fita principal (gaming/TLOAD) e fita reserva
(BASIC, LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `line-four.wav` / `line-four.cas` | `line-four-basic.wav` / `line-four-basic.cas` |
| RG6 fiel (preto sobre branco) | `line-four-mono.wav` / `line-four-mono.cas` | `line-four-mono-basic.wav` / `line-four-mono-basic.cas` |
| SG6 em blocos | `line-four-sg6.wav` / `line-four-sg6.cas` | `line-four-sg6-basic.wav` / `line-four-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| line-four | $3229 |
| line-four-basic | $3407 |
| line-four-mono | $329A |
| line-four-mono-basic | $3478 |
| line-four-sg6 | $32E9 |
| line-four-sg6-basic | $34C7 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que
muda é redesenhado). Na CG6: fundo azul, grade e
textos amarelos, suas fichas vermelhas e as da CPU
verdes. Na RG6, suas fichas são pretas cheias e as
da CPU, ocas. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente:
`preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 87/87, RG6 88/88 (com
a checagem extra de preto sobre branco) e SG6
87/87. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, escolha de coluna com
O/P, Q inerte, ficha solta e resposta da CPU,
piloto minimax que vence as partidas até cumprir
a cota (com vida extra na metade), vitória e
bônus, derrota no difícil por tempo esgotado até
zerar as vidas, pausa com ENTER/R/T, cota 5 e
joystick 1 (inclusive o baixo via Q) cumprindo a
cota, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação
Z80; não prova carga de fita, som, teclado/
joystick físicos nem temporização em hardware
real. Ressalvas: a SG6 é global (não mistura texto
e blocos célula a célula) e o EMU1000 não
renderiza SG6; as fitas foram geradas com
`-Cz--fast`, e para hardware real pode ser preciso
recompilar sem essa opção. O comportamento é
descrito de forma neutra, sem afirmação de teste
em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`,
`build.sh`, `src/line-four.c`,
`tests/smoke_z80.py`, 6 previews e, por build (6),
executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
