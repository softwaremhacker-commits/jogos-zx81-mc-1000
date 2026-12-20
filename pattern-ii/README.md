# Pattern II — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 269 era **"The One-Eyed Doe"**
(fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada
por um type-in ZX81 ainda não convertido.

**Substituto: Pattern II**, de Dominic Stocqueler,
type-in ZX81 publicado em *Home Computing Weekly*
nº 2, **15 de março de 1983, p. 28**. O índice de
type-ins da revista foi conferido: a máquina do
programa é ZX81 — não é type-in só de Spectrum nem
de ZX80. É distinto do Pattern I, das pp. 25–26 do
mesmo número, já convertido na sequência 268.

O slug `pattern-ii` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes `pattern-2` e
`pattern2`, título e fonte; Guess the Number, da
mesma revista, foi descartado por proximidade do
Guess What já convertido). A pasta reservada
`the-one-eyed-doe/` foi renomeada para `pattern-ii/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Numa grade de 8×5, um padrão assimétrico acende por
alguns segundos para memorizar e depois some:
pinte de memória o **espelho** dele (esquerda e
direita invertidas), movendo o cursor com
**O/P/A/Z** e pintando (ou despintando) com **M**
(ou fogo). Ao completar o número de casas acesas do
modelo, a conferência é na hora e o espelho certo
aparece: acerto vale +100 mais o tempo restante em
segundos; espelho errado custa uma das 3 vidas e o
modelo volta a aparecer para memorizar de novo;
deixar o relógio zerar também custa uma vida. Na
metade da cota vem uma vida extra, e cumprir a cota
dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem 8 casas acesas, 8 segundos para
  memorizar e 60 para pintar; normal, 12 casas,
  6 e 45 segundos; difícil, 16 casas, 4 e 30
  segundos.
- **B** no título: cota de 3 ou 5 padrões.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
grade 8×5 com padrão assimétrico sorteado, fase de
memorização com o modelo aceso e barra de tempo,
pintura de memória do espelho esquerda-direita com
cursor, conferência ao completar o número de
casas mostrando o espelho certo, erro e tempo
esgotado custando vida com o modelo mostrado de
novo, 3 vidas, pontuação com bônus de tempo, cota
com bônus, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move para os lados,
**A/Z** sobe e desce, **M** pinta. Joystick 1:
direções movem o cursor, fogo pinta. A tecla **Q**
é inerte no teclado, pois é o "baixo" do joystick
1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pattern-ii.wav` / `pattern-ii.cas` | `pattern-ii-basic.wav` / `pattern-ii-basic.cas` |
| RG6 fiel (preto sobre branco) | `pattern-ii-mono.wav` / `pattern-ii-mono.cas` | `pattern-ii-mono-basic.wav` / `pattern-ii-mono-basic.cas` |
| SG6 em blocos | `pattern-ii-sg6.wav` / `pattern-ii-sg6.cas` | `pattern-ii-sg6-basic.wav` / `pattern-ii-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| pattern-ii | $2BBE |
| pattern-ii-basic | $2D9C |
| pattern-ii-mono | $2BE6 |
| pattern-ii-mono-basic | $2DC4 |
| pattern-ii-sg6 | $2CE0 |
| pattern-ii-sg6-basic | $2EBE |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, textos e grade
amarelos, modelo e barra de tempo vermelhos, casas
pintadas verdes. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 101/101, RG6 102/102
(com a checagem extra de preto sobre branco) e SG6
101/101. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, alvo conferido como o
espelho do modelo com o número de casas do nível,
cursor com O/P/A/Z, Q inerte, piloto que pinta o
espelho de memória até cumprir a cota (com vida
extra na metade), vitória e bônus, derrota no
difícil por tempo esgotado e por espelhos errados
até zerar as vidas, pausa com ENTER/R/T, cota 5 e
joystick 1 (inclusive o baixo via Q) cumprindo a
cota, além de porta de vídeo, ausência de violação
de direção do AY reg7 e BSS < $4000.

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
`src/pattern-ii.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
