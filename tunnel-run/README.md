# Tunnel Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 263 era **"The Man and the
Wooden God"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Tunnel Run**, type-in ZX81 publicado
em *Sinclair Programs*, **setembro de 1985, p. 40**
(índice de type-ins ZX80/81 da revista conferido;
autor não identificado nas buscas). A mecânica foi
recriada a partir do título: guiar o carro por um
túnel que avança sem parar, seguindo a abertura que
serpenteia entre as paredes.

O slug `tunnel-run` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem hífen,
título e fonte). A pasta reservada
`the-man-and-the-wooden-god/` foi renomeada para
`tunnel-run/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

O carro fica na base de um túnel de 8 colunas por 6
trechos que avança sozinho, trecho a trecho. A
abertura serpenteia de um lado para o outro: guie o
carro para ficar sempre dentro dela. Se um trecho
chegar à base com parede na sua coluna, você bate e
perde uma das 3 vidas. Cada trecho vale +10 e o
galão de combustível que desce pela abertura vale
+50. Com **A** você acelera e avança um trecho na
hora; com **Z** atrasa o próximo avanço; com **M**
(ou fogo) aciona o freio forte, 3 vezes por vida.
Na metade da cota vem uma vida extra. Cumprir a
cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — a
  abertura tem 4, 3 ou 2 colunas e o túnel avança
  cada vez mais rápido.
- **B** no título: cota de 30 ou 50 trechos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: túnel
de 8x6 desenhado na tela com paredes de tijolos,
carro na base, avanço automático por trecho,
abertura que serpenteia, aceleração e atraso do
avanço, freio forte limitado, galão de combustível,
3 vidas, pontuação, cota com bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** guia, **A** acelera, **Z**
atrasa, **M** freio forte. Joystick 1: esquerda e
direita guiam, cima acelera, baixo atrasa, fogo é o
freio forte. A tecla **Q** é inerte no teclado, pois
é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tunnel-run.wav` / `tunnel-run.cas` | `tunnel-run-basic.wav` / `tunnel-run-basic.cas` |
| RG6 fiel (preto sobre branco) | `tunnel-run-mono.wav` / `tunnel-run-mono.cas` | `tunnel-run-mono-basic.wav` / `tunnel-run-mono-basic.cas` |
| SG6 em blocos | `tunnel-run-sg6.wav` / `tunnel-run-sg6.cas` | `tunnel-run-sg6-basic.wav` / `tunnel-run-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| tunnel-run | $3019 |
| tunnel-run-basic | $31F7 |
| tunnel-run-mono | $303A |
| tunnel-run-mono-basic | $3218 |
| tunnel-run-sg6 | $2F66 |
| tunnel-run-sg6-basic | $3144 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só as células
que mudam são redesenhadas). Na CG6: túnel azul,
paredes vermelhas de tijolos, carro e textos
amarelos. Na SG6 cada bloco tem uma cor só, então o
placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 91/91, RG6 92/92 (com a
checagem extra de preto sobre branco) e SG6 91/91. O
roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, aceleração com A, atraso com Z,
freio forte com M, Q inerte, piloto que segue a
abertura até cumprir a cota (com vida extra na
metade), vitória e bônus, derrota encostando na
parede no difícil (abertura de 2) até zerar as
vidas, pausa com ENTER/R/T, cota 50 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do
AY reg7 e BSS < $4000.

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
`src/tunnel-run.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
