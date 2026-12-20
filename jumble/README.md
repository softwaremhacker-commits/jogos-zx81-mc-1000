# Jumble — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 261 era **"The Lion and the
Ass"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula (o leão e o burro caçam juntos; noutra versão,
o burro zomba do leão e é ignorado). Sem edição
confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Jumble**, de Ray Elder, type-in ZX81
(listagem dupla ZX81/Spectrum) publicado em *Home
Computing Weekly* nº 12, **24 de maio de 1983,
pp. 27–28** (índice de type-ins da revista conferido:
Jumble consta como ZX81 & ZX Spectrum, ou seja, o
corpo da edição não é só Spectrum; candidatos do
mesmo índice já convertidos, como Widgets, Sub Hunt,
Vortex, Picslide, Micro Bowls, Squirm e Picture
Maker, foram descartados).

O slug `jumble` estava livre no catálogo, em `repo/`
e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen e a fonte
revista+edição+página; não há outro Jumble
convertido). A pasta reservada
`the-lion-and-the-ass/` foi renomeada para `jumble/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título (palavra com
as letras embaralhadas para remontar), com as
adaptações declaradas abaixo.

## Como jogar

As letras de uma palavra estão embaralhadas em peças
num campo cercado, com sebes espalhadas. Ande com o
cursor pelo campo e pegue, com **M** (ou o fogo do
joystick), a peça com a letra da vez: cada acerto
vale 50 pontos e monta a palavra na faixa de baixo,
que traz também uma dica. Pegar a letra errada custa
25 pontos; bater em cerca ou sebe faz quicar, sem
custo. Cada palavra tem relógio, mostrado na barra
no topo: fechar a palavra vale 200 pontos mais bônus
do tempo restante; se o relógio zerar, você perde
uma vida (são 3) e vem uma palavra nova. Na metade
da cota as palavras ficam mais longas (7–8 letras,
contra 5–6 no começo). Cumprir a cota dá bônus de
+300, mais +100 por vida restante. O sorteio de cada
campo é conferido por busca de caminho: todas as
peças são sempre alcançáveis a pé.

- **A** no título: nível (fácil/normal/difícil) —
  relógio da palavra mais curto e mais sebes.
- **B** no título: cota de 4 ou 6 palavras.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: as
letras embaralhadas viram peças num campo cercado
percorrido por cursor, e entram dica, relógio por
palavra com vidas, cota de palavras com bônus,
pontuação, níveis, pausa e ajuda no padrão das
conversões. As palavras e dicas são em pt-BR sem
acentos, criadas para esta conversão.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** move, **M** pega a
peça. Joystick 1: direções movem, fogo pega. A tecla
**Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jumble.wav` / `jumble.cas` | `jumble-basic.wav` / `jumble-basic.cas` |
| RG6 fiel (preto sobre branco) | `jumble-mono.wav` / `jumble-mono.cas` | `jumble-mono-basic.wav` / `jumble-mono-basic.cas` |
| SG6 em blocos | `jumble-sg6.wav` / `jumble-sg6.cas` | `jumble-sg6-basic.wav` / `jumble-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| jumble | $376B |
| jumble-basic | $3949 |
| jumble-mono | $3793 |
| jumble-mono-basic | $3971 |
| jumble-sg6 | $384B |
| jumble-sg6-basic | $3A29 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: campo verde, peças e
cerca vermelhas, textos e peça do cursor amarelos,
sebes azuis. Na SG6 a cor é por bloco 2×3, então as
peças são letras amarelas sobre fundo preto (vermelha
sob o cursor), sem caixa atrás da letra, e o placar
é em blocos semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 87/87, RG6 88/88 (com a checagem
extra de preto sobre branco) e SG6 87/87. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, campo com cerca na borda e peças cuja soma
de letras é a palavra embaralhada, pega contada, Q
inerte, letra errada custando sem avançar a palavra,
quique na cerca, piloto que monta as palavras pegando
a letra da vez até cumprir a cota (com metade da
cota e palavras mais longas), vitória e bônus,
derrota parado no difícil até zerar as vidas, pausa
com ENTER/R/T, cota 6 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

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
`src/jumble.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
