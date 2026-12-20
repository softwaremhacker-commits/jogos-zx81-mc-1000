# Gotcha — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 253 era **"The Wild Boar and the Fox"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o javali afia as presas na
árvore; moral: preparar-se é a melhor garantia de paz). Sem edição
confirmada, foi feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Gotcha**, de **Paul Sutton**, type-in para **1K
ZX-81** publicado em *Sinclair Programs*, **julho de 1983, p. 29**
(seção ZX-81 do sumário, conferido no corpo da edição, que o
apresenta como jogo para o 1K ZX-81). A descrição pública da
revista diz, em resumo: você é um asterisco e deve evitar os dois
fantasmas inteligentes (asteriscos inversos) pelo maior tempo
possível; como todos deixam rastro, pode ficar impossível
enxergar os fantasmas por longos períodos; pode-se cruzar o
próprio rastro e o dos fantasmas, mover-se só na metade superior
da tela e mover-se mais rápido que os fantasmas, com as teclas de
cursor.

Candidatos descartados por serem do Spectrum no corpo da edição,
apesar do sumário: Pipeline (*Sinclair Programs*, maio de 1983,
p. 30, Programa do Mês para 48K) e Card Gambit e Carol (dezembro
de 1983, pp. 72 e 82).

O slug `gotcha` estava livre no catálogo, em `repo/` e em todas as
`sequencia-*/` (conferido antes de fixar, incluindo variantes com
e sem hífen e a fonte revista+edição+página). A pasta reservada
`the-wild-boar-and-the-fox/` foi renomeada para `gotcha/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública da revista,
com as adaptações declaradas abaixo.

## Como jogar

Você é o asterisco amarelo numa arena de 16×9. Os dois fantasmas
vermelhos perseguem você passo a passo, sempre em sua direção.
Todos deixam rastro: o seu, verde; o deles, vermelho. Cruzar
rastros é permitido — mas é neles que os fantasmas se escondem.
Você é mais rápido que eles; se um fantasma encostar, perde uma
vida (são 3).

Sobreviva à meta de segundos da rodada para vencê-la (+300
pontos) e vença rodadas até cumprir a cota. Pontos também por
segundo sobrevivido (+10). A estrela que surge na arena vale +50
e dá 3 segundos de invencibilidade: fantasma que encosta nesse
período volta ao canto dele (+50). O clarão (M/fogo) empurra os
fantasmas próximos (até 5 casas) de volta aos cantos, +25 por
fantasma, com recarga de 5 segundos. Na metade da cota os
fantasmas aceleram, e a cada rodada vencida ficam um pouco mais
rápidos. Cumprir a cota dá bônus de +300, mais +100 por vida
restante e +2 por segundo restante da meta.

- **A** no título: nível (fácil/normal/difícil) — meta de
  15/25/40 segundos por rodada e fantasmas mais rápidos no nível
  alto.
- **B** no título: cota de 3 ou 5 rodadas vencidas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original de 1K: a "metade
superior da tela" vira a arena inteira de 16×9; a sobrevivência
livre vira meta de segundos por rodada com cota de rodadas
vencidas no molde da frente; a estrela de invencibilidade e o
clarão são acréscimos; vidas, níveis, pausa, ajuda e bônus
seguem o padrão das conversões. Os rastros permanecem durante a
rodada e são limpos na rodada seguinte.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** esquerda/direita, **A/Z** cima/baixo, **M**
clarão. Joystick 1: direções e fogo (clarão). A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `gotcha.wav` / `gotcha.cas` | `gotcha-basic.wav` / `gotcha-basic.cas` |
| RG6 fiel (preto sobre branco) | `gotcha-mono.wav` / `gotcha-mono.cas` | `gotcha-mono-basic.wav` / `gotcha-mono-basic.cas` |
| SG6 em blocos | `gotcha-sg6.wav` / `gotcha-sg6.cas` | `gotcha-sg6-basic.wav` / `gotcha-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| gotcha | $3277 |
| gotcha-basic | $3455 |
| gotcha-mono | $3299 |
| gotcha-mono-basic | $3477 |
| gotcha-sg6 | $3246 |
| gotcha-sg6-basic | $3424 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito a cada varredura e desenho
incremental (só as células que mudam são redesenhadas). Na CG6:
fundo azul, asterisco e textos amarelos, fantasmas vermelhos,
rastro do jogador verde e dos fantasmas vermelho. Na SG6 cada
bloco tem uma cor só, então o placar e os desenhos são em blocos
semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 92/92, RG6 93/93 (com a checagem extra de preto
sobre branco) e SG6 92/92. O roteiro cobre título, A nível, B
cota, H ajuda, início no teclado, Q inerte, movimentos O/P/A/Z,
rastro deixado, clarão, meta drenando, fantasma perseguindo,
piloto fugindo em círculo até cumprir a cota (com metade da cota
e estrela surgindo), vitória e bônus, derrota parado no difícil
até zerar as vidas, pausa com ENTER/R/T, cota 5 e joystick 1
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
`src/gotcha.c`, `tests/smoke_z80.py`, 6 previews e, por build
(6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
