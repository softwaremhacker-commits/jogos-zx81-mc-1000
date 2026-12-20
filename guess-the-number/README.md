# Guess the Number — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 273 era **"The Thrush and
the Swallow"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse
título — só a fábula. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Guess the Number**, de Dominic
Stocqueler, type-in para o ZX81 publicado na
revista *Home Computing Weekly*, **nº 2, 15 de
março de 1983, p. 26**. O índice de type-ins da
revista confirma a máquina ZX81 (não é type-in de
Spectrum nem de ZX80); na mesma edição e página
saíram outros programas curtos do mesmo autor, já
convertidos em sequências anteriores, mas este
título ainda não tinha sido convertido.

O slug `guess-the-number` estava livre no catálogo,
em `repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte; `guess-what` e
`guess-that-animal` são outros jogos). A pasta
reservada `the-thrush-and-the-swallow/` foi
renomeada para `guess-the-number/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Um número secreto está escondido num quadro de
20×10 casas (a casa vale fileira×20 + coluna + 1).
Mova o cursor com **A/Z** (sobe/desce uma fileira,
±20) e **O/P** (esquerda/direita, ±1) e chute com
**M** (ou fogo). A linha de estado mostra o número
sob o cursor, as tentativas restantes (**T**) e a
faixa ainda viva. Errando, o jogo diz **MAIOR!** ou
**MENOR!** e pinta de vermelho a faixa eliminada;
as casas verdes são as ainda possíveis e os pontos
são os números fora do alcance do nível. Chutar de
novo um número já eliminado gasta tentativa.
Acertar vale +100, mais +10 por tentativa
restante. Ficar sem tentativas ou sem tempo
(**W** do placar) custa uma das 3 vidas e um novo
segredo é sorteado. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  alcance do segredo 50/100/200, tentativas 7/8/8
  e tempo por segredo de 90/45/35 segundos.
- **B** no título: cota de 6 ou 10 segredos
  acertados.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
quadro visual 20×10 com faixa eliminada pintada,
alcance/tentativas/tempo por nível, cota de
segredos com vidas, pontuação, pausa e ajuda, no
padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O/P**
esquerda/direita, **M** chuta. Joystick 1:
cima/baixo/esquerda/direita move, fogo chuta. A
tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `guess-the-number.wav` / `guess-the-number.cas` | `guess-the-number-basic.wav` / `guess-the-number-basic.cas` |
| RG6 fiel (preto sobre branco) | `guess-the-number-mono.wav` / `guess-the-number-mono.cas` | `guess-the-number-mono-basic.wav` / `guess-the-number-mono-basic.cas` |
| SG6 em blocos | `guess-the-number-sg6.wav` / `guess-the-number-sg6.cas` | `guess-the-number-sg6-basic.wav` / `guess-the-number-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| guess-the-number | $2DB5 |
| guess-the-number-basic | $2F93 |
| guess-the-number-mono | $2DE0 |
| guess-the-number-mono-basic | $2FBE |
| guess-the-number-sg6 | $2DF7 |
| guess-the-number-sg6-basic | $2FD5 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a casa
antiga e o cursor novo são desenhados; a faixa
eliminada é pintada uma vez, no chute). Na CG6:
fundo azul, casas possíveis verdes, faixa
eliminada vermelha, cursor e moldura amarelos,
pontos fora do alcance amarelos. Na SG6 cada bloco
tem uma cor só, então o placar e os desenhos são em
blocos semigrafados sobre fundo preto (possíveis
verdes, eliminadas vermelhas, cursor amarelo).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 100/100, RG6 101/101
(com a checagem extra de preto sobre branco) e SG6
100/100. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, cursor no meio da faixa,
faixa viva e tentativas do nível, grade com casas
possíveis e fora do alcance, Q inerte, mover com
A/Z/O/P, chutar com M, piloto de busca binária
lendo a faixa viva dos espelhos até cumprir a cota
de 6 segredos (com vida extra na metade), vitória
e bônus, derrota no difícil chutando até zerar as
vidas, alcance normal, pausa com ENTER/R/T, cota
10 e joystick 1 (inclusive o baixo via Q)
acertando um segredo, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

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
`src/guess-the-number.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
