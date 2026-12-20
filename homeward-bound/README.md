# Homeward Bound — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 254 era **"The Ass and the Lapdog"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o burro imita o cãozinho de
colo, quebra a mesa e a louça e é expulso a pauladas). Sem edição
confirmada, foi feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Homeward Bound**, type-in para **1K ZX81** publicado
na seção "1K ZX81 Programs" de *ZX Computing*, **abril/maio de
1984** (página não localizada no texto digitalizado; conferido no
corpo da edição, sob o cabeçalho da seção, com a listagem
intitulada "Home Sweet Home" e a missão cumprida ao alcançar o
alvo no alto da tela; o autor não está legível com segurança no
OCR da edição digitalizada, por isso não é citado).

Candidatos descartados por serem do Spectrum no corpo da edição,
apesar de constarem na seção ZX-81 do sumário: Acid Run, Shore
Battery, Harvester, Letter Box e Oil Post (*Sinclair Programs*,
junho de 1984); Square Game e Air Drop (abril de 1984); Safari,
Ladder Attack, Dinosaur Muncher e Chirper (julho de 1984); e
Convict, Wolf Attack e Harriet Dodges the Spiders (maio de 1984,
edição especial de joystick). Computer Car (junho de 1984, p. 25)
e Satellite Collector (julho de 1984, p. 12, grafado "Satellite
Collection" no sumário) são ZX81 confirmados, mas já estavam
convertidos.

O slug `homeward-bound` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a variante "home sweet home"). A pasta
reservada `the-ass-and-the-lapdog/` foi renomeada para
`homeward-bound/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública da revista,
com as adaptações declaradas abaixo.

## Como jogar

Você é o viajante amarelo, que parte de baixo de uma arena de
16×9 e deve chegar à casa amarela no alto da tela antes de
anoitecer. Dois cães vermelhos partem dos cantos inferiores e
perseguem você passo a passo, sempre em sua direção. Todos deixam
pegadas: as suas, verdes; as deles, vermelhas. Cruzar pegadas é
permitido. Você é mais rápido que os cães; se um cão encostar, ou
se o prazo acabar, perde uma vida (são 3).

Chegar à casa vale +300 pontos e conta uma chegada; chegue até
cumprir a cota. Pontos também por segundo de caminho (+2). O
assobio (M/fogo) espanta os cães próximos (até 5 casas) de volta
aos cantos, +25 por cão, com recarga de 5 segundos. Na metade da
cota os cães aceleram, e a cada chegada ficam um pouco mais
rápidos. Cumprir a cota dá bônus de +300, mais +100 por vida
restante e +2 por segundo restante do prazo.

- **A** no título: nível (fácil/normal/difícil) — prazo de
  45/35/25 segundos por rodada e cães mais rápidos no nível alto.
- **B** no título: cota de 3 ou 5 chegadas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original de 1K: a subida até
o alvo vira arena de 16×9 com a casa em coluna sorteada no alto;
os dois cães perseguidores, as pegadas, o assobio, o prazo até
anoitecer, vidas, níveis, cota, pausa, ajuda e bônus são
acréscimos no molde da frente. As pegadas permanecem durante a
rodada e são limpas na rodada seguinte.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** esquerda/direita, **A/Z** cima/baixo, **M**
assobio. Joystick 1: direções e fogo (assobio). A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `homeward-bound.wav` / `homeward-bound.cas` | `homeward-bound-basic.wav` / `homeward-bound-basic.cas` |
| RG6 fiel (preto sobre branco) | `homeward-bound-mono.wav` / `homeward-bound-mono.cas` | `homeward-bound-mono-basic.wav` / `homeward-bound-mono-basic.cas` |
| SG6 em blocos | `homeward-bound-sg6.wav` / `homeward-bound-sg6.cas` | `homeward-bound-sg6-basic.wav` / `homeward-bound-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| homeward-bound | $3133 |
| homeward-bound-basic | $3311 |
| homeward-bound-mono | $3159 |
| homeward-bound-mono-basic | $3337 |
| homeward-bound-sg6 | $30D5 |
| homeward-bound-sg6-basic | $32B3 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito a cada varredura e desenho
incremental (só as células que mudam são redesenhadas). Na CG6:
fundo azul, viajante, casa e textos amarelos, cães vermelhos,
pegadas do jogador verdes e dos cães vermelhas. Na SG6 cada
bloco tem uma cor só, então o placar e os desenhos são em blocos
semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 92/92, RG6 93/93 (com a checagem extra de preto
sobre branco) e SG6 92/92. O roteiro cobre título, A nível, B
cota, H ajuda, início no teclado, casa no alto, Q inerte,
movimentos O/P/A/Z, pegadas deixadas, assobio, prazo drenando,
cão perseguindo, piloto chegando em casa até cumprir a cota (com
metade da cota), vitória e bônus, derrota parado no difícil até
zerar as vidas, pausa com ENTER/R/T, cota 5 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de porta de
vídeo, ausência de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para hardware
real pode ser preciso recompilar sem essa opção. O comportamento
é descrito de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/homeward-bound.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
