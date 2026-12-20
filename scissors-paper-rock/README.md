# Scissors Paper Rock — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 254 era **"The Woodcutter and the Trees"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda não convertido.

**Substituto: Scissors Paper Rock**, type-in para **1K ZX-81**
publicado em *Sinclair Programs*, **fevereiro de 1985**, seção
Beginners (conferido no corpo da edição, que o apresenta com
"Challenge your 1K ZX-81 to a game of Scissors, Paper, Rock";
autor e página não localizados no texto digitalizado). A
descrição pública da revista diz, em resumo: escolha tesoura,
papel ou pedra com S, P ou R; o computador também escolhe;
tesoura corta papel, papel embrulha pedra e pedra quebra
tesoura; quem vence o lance ganha um ponto, empate não pontua e
vence a partida quem fizer dez pontos primeiro.

O slug `scissors-paper-rock` estava livre no catálogo, em `repo/`
e em todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte revista+edição+seção; não
confundir com Marbles, de outra fonte). A pasta reservada
`the-woodcutter-and-the-trees/` foi renomeada para
`scissors-paper-rock/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública da revista,
com as adaptações declaradas abaixo.

## Como jogar

A cada lance, a mão da CPU aparece como **dica breve** e some:
memorize e jogue a mão que vence — tesoura corta papel, papel
embrulha pedra, pedra quebra tesoura. Empate vale +10 e não
pontua na partida; lance vencido vale +100, com bônus de
sequência (+20 por vitória seguida além da primeira). Quem fizer
**10 pontos** primeiro vence a partida (+500); vença partidas até
cumprir a cota. Partida perdida custa uma das 3 vidas. Cumprir a
cota dá bônus de +300, mais +100 por vida restante e +50 por
vitória na sequência atual. Na metade da cota, o jogo sinaliza.

- **A** no título: nível (fácil/normal/difícil) — dica de
  2/1/0,5 segundos e tempo para escolher de 15/10/6 segundos;
  estourar o tempo dá o ponto à CPU.
- **B** no título: cota de 2 ou 3 partidas vencidas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original de 1K: a escolha da
CPU, sorteada no original, aparece como dica breve para
memorizar, e o lance vira memória contra o relógio; tempo para
escolher e dica mais curta no nível alto; a partida até 10
pontos é a do original, com cota de partidas vencidas, vidas,
sequência com bônus, metade da cota, níveis, pausa, ajuda e
bônus no molde da frente.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **S** tesoura, **P** papel, **R** pedra, como no
original. Joystick 1: esquerda tesoura, cima papel, direita
pedra. A tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `scissors-paper-rock.wav` / `scissors-paper-rock.cas` | `scissors-paper-rock-basic.wav` / `scissors-paper-rock-basic.cas` |
| RG6 fiel (preto sobre branco) | `scissors-paper-rock-mono.wav` / `scissors-paper-rock-mono.cas` | `scissors-paper-rock-mono-basic.wav` / `scissors-paper-rock-mono-basic.cas` |
| SG6 em blocos | `scissors-paper-rock-sg6.wav` / `scissors-paper-rock-sg6.cas` | `scissors-paper-rock-sg6-basic.wav` / `scissors-paper-rock-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| scissors-paper-rock | $29FF |
| scissors-paper-rock-basic | $2BDD |
| scissors-paper-rock-mono | $2A1E |
| scissors-paper-rock-mono-basic | $2BFC |
| scissors-paper-rock-sg6 | $2A86 |
| scissors-paper-rock-sg6-basic | $2C64 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito a cada varredura e desenho
incremental (só as células que mudam são redesenhadas). Na CG6:
fundo azul, sua mão amarela, mão da CPU vermelha e dica em
vermelho. Na SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 88/88, RG6 89/89 (com a checagem extra de preto
sobre branco) e SG6 88/88. O roteiro cobre título, A nível, B
cota, H ajuda, início no teclado, Q inerte, empate, lances
vencidos com sequência e bônus, piloto lendo a dica (a mesma que
o jogador memoriza) até vencer a partida, metade da cota e
cumprir a cota, vitória e bônus, derrota no difícil jogando a
mão que perde até zerar as vidas, pausa com ENTER/R/T, cota 3 e
joystick 1 (inclusive o baixo via Q, que não joga) cumprindo a
cota, além de porta de vídeo, ausência de violação de direção do
AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para hardware
real pode ser preciso recompilar sem essa opção. O comportamento
é descrito de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/scissors-paper-rock.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
