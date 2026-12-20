# Sequences — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 268 era **"The Oak and the
Reeds"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Sequences**, de Dominic Stocqueler,
type-in ZX81 publicado em *Home Computing Weekly*
nº 2, **15 de março de 1983, p. 28**. O índice de
type-ins da revista foi conferido: a máquina do
programa é ZX81 — não é type-in só de Spectrum nem
de ZX80.

Não confundir com **Sequence**, de Gavin Aitken,
*Sinclair Programs*, novembro de 1983, p. 16, já
convertido na sequência 216: outra revista, outro
autor, outra página e mecânica distinta (lá, memória
de letras e números; aqui, o próximo termo de uma
sequência numérica).

O slug `sequences` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem hífen
e a fonte). A pasta reservada
`the-oak-and-the-reeds/` foi renomeada para
`sequences/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Uma sequência numérica aparece com o próximo termo
em aberto. Descubra a regra e escolha, entre os
4 cartões (2×2), o número que continua a sequência:
**O/P** anda entre os cartões da fileira, **A/Z**
troca de fileira (o cartão marcado leva `>`), e
**M** (ou fogo) confirma. Acerto vale +100 mais o
tempo restante em segundos. Confirmar o cartão
errado custa uma das 3 vidas e mantém a sequência;
deixar o relógio zerar também custa uma vida e
troca a sequência. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante.

Regras possíveis: soma constante, dobra,
quadrados mais constante, soma dos dois termos
anteriores, soma alternada, vezes dois mais
constante e números triangulares — as mais difíceis
só entram nos níveis normal e difícil.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem 5 termos, 40 segundos e pista do tipo
  de regra; normal, 5 termos e 30 segundos;
  difícil, 4 termos e 20 segundos, sem pista.
- **B** no título: cota de 4 ou 6 sequências.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
sequências geradas por regras próprias sorteadas
por nível, 4 cartões de resposta com distratores,
escolha com O/P e A/Z e confirmação com M/fogo,
erro e tempo esgotado custando vida, pista do tipo
de regra no fácil, 3 vidas, pontuação com bônus de
tempo, cota com bônus, níveis, pausa e ajuda no
padrão das conversões. Textos em pt-BR sem acentos.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda entre cartões,
**A/Z** troca de fileira, **M** confirma. Joystick
1: esquerda/direita anda, cima/baixo troca de
fileira, fogo confirma. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sequences.wav` / `sequences.cas` | `sequences-basic.wav` / `sequences-basic.cas` |
| RG6 fiel (preto sobre branco) | `sequences-mono.wav` / `sequences-mono.cas` | `sequences-mono-basic.wav` / `sequences-mono-basic.cas` |
| SG6 em blocos | `sequences-sg6.wav` / `sequences-sg6.cas` | `sequences-sg6-basic.wav` / `sequences-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| sequences | $3001 |
| sequences-basic | $31DF |
| sequences-mono | $3026 |
| sequences-mono-basic | $3204 |
| sequences-sg6 | $312F |
| sequences-sg6-basic | $330D |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, textos amarelos,
sequência e pista vermelhas. Na SG6 cada bloco tem
uma cor só, então o placar e os desenhos são em
blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 102/102, RG6 103/103
(com a checagem extra de preto sobre branco) e SG6
102/102. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, andar entre cartões com
P/O e trocar de fileira com A/Z, Q inerte, piloto
que move até o cartão certo e confirma até cumprir
a cota (com vida extra na metade), vitória e bônus,
derrota no difícil por tempo esgotado e por
confirmações erradas até zerar as vidas, pausa com
ENTER/R/T, cota 6 e joystick 1 (inclusive o baixo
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
`src/sequences.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
