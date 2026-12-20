# Alphabet Timer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 260 era **"The Lamb and the
Wolf"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Alphabet Timer**, de P. Fisher, type-in
ZX81 16K publicado em *Sinclair Programs*, **julho de
1983** (página não localizada no texto digitalizado;
o programa consta na seção ZX81 de *The Best of
Sinclair Programs*, primavera/verão de 1984, p. 18, e
no registro ZX81 16K da Sinclair Library; a mecânica
pública é digitar o alfabeto sendo cronometrado).

O slug `alphabet-timer` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes
de fixar, incluindo variantes com e sem hífen e a
fonte revista+edição; não há outro Alphabet Timer).
A pasta reservada `the-lamb-and-the-wolf/` foi
renomeada para `alphabet-timer/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

A letra-alvo segue a ordem do alfabeto (A, B, C...)
e aparece no topo do quadro e na mensagem. Cinco
cartões mostram a letra certa entre as vizinhas
dela no alfabeto: mova o cursor até o cartão certo
e marque antes que a barra no topo acabe. Acertar
vale 100 pontos, mais bônus de rapidez conforme a
barra restante. Cartão errado é erro: a marca
recarrega por um tempo e a barra é cortada pela
metade. Se a barra acabar, você perde uma vida
(são 3) e a mesma letra volta. Na metade da cota a
janela aperta. Cumprir a cota dá bônus de +300,
mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  janela de tempo mais curta.
- **B** no título: cota de 26 ou 52 letras.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: digitar
o alfabeto cronometrado vira achar a letra da vez
entre cinco cartões com as vizinhas dela, janela de
tempo com barra e bônus de rapidez, erro com recarga
e corte da barra, pontuação, cota com bônus, vidas,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move o cursor entre os
cinco cartões, **M** marca. Joystick 1:
esquerda/direita move o cursor, fogo marca. A tecla
**Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphabet-timer.wav` / `alphabet-timer.cas` | `alphabet-timer-basic.wav` / `alphabet-timer-basic.cas` |
| RG6 fiel (preto sobre branco) | `alphabet-timer-mono.wav` / `alphabet-timer-mono.cas` | `alphabet-timer-mono-basic.wav` / `alphabet-timer-mono-basic.cas` |
| SG6 em blocos | `alphabet-timer-sg6.wav` / `alphabet-timer-sg6.cas` | `alphabet-timer-sg6-basic.wav` / `alphabet-timer-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| alphabet-timer | $2CEC |
| alphabet-timer-basic | $2ECA |
| alphabet-timer-mono | $2D18 |
| alphabet-timer-mono-basic | $2EF6 |
| alphabet-timer-sg6 | $2DBE |
| alphabet-timer-sg6-basic | $2F9C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só as células
que mudam são redesenhadas). Na CG6: fundo azul,
cartões e textos amarelos, base vermelha. Na SG6
cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 94/94, RG6 95/95 (com a
checagem extra de preto sobre branco) e SG6 94/94.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, cartão errado com recarga, Q
inerte, cursor O/P e A/Z inertes, piloto que move o
cursor ao cartão certo e marca até cumprir a cota
(com metade da cota), vitória e bônus, derrota
parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 52 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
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
`src/alphabet-timer.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
