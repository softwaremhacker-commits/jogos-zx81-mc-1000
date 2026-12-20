# Mazer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 270 era **"The Plane
Tree"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse
título — só a fábula. Sem edição confirmada,
foi feita a troca declarada por um clássico
ZX81 ainda não convertido.

**Substituto: Mazer**, jogo ZX81 1K da fita
que acompanhava o livro *ZX81/TS1000
Programming for Young Programmers*, de Linda
Hurley (McGraw-Hill, 1983), resenhado em
*Sinclair Programs*, março de 1984, p. 9, e em
*Sinclair User* nº 23, fevereiro de 1984,
p. 49: um labirinto simples em que se evita o
fantasma o maior tempo possível. Candidatos
descartados pelo corpo da edição: Card Gambit
(*Sinclair Programs*, dezembro de 1983, p. 72)
e Shore Battery, Harvester, Oil Post, Earth
Defence e Acid Run (*Sinclair Programs*,
junho de 1984) são de Spectrum, não de ZX81,
apesar de constarem de sumários mistos.

O slug `mazer` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-plane-tree/` foi renomeada para `mazer/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir da
descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você está num labirinto de 16×8 com pilares e
um fantasma persegue você pelo caminho mais
curto. Pegue as estrelas que surgem no
labirinto (+100 cada, e cada estrela devolve
10 segundos ao relógio de 60) até cumprir a
cota. O sino (**M** ou fogo) congela o
fantasma por um tempo, mas depois precisa
esperar para tocar de novo — a linha "SINO
PRONTO/ESPERE" avisa. Se o fantasma tocar em
você ou o tempo acabar, perde uma das 3
vidas. Na metade da cota vem uma vida extra, e
cumprir a cota dá bônus de +300, mais +100 por
vida restante.

- **A** no título: nível (fácil/normal/difícil)
  — o fantasma anda mais rápido conforme o
  nível, e no difícil há pilares a mais.
- **B** no título: cota de 8 ou 12 estrelas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER
  volta, R recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
labirinto com pilares que muda a cada rodada,
fantasma que persegue pelo caminho mais
curto, estrelas para pegar até a cota, sino
que congela o fantasma com espera, relógio de
60 segundos com devolução de tempo por
estrela, 3 vidas, pontuação, cota com bônus,
níveis, pausa e ajuda no padrão das conversões
(o original era só evitar o fantasma o maior
tempo possível).

Controles: quem começa escolhe o controle e
não se mistura. Teclado: **A/Z** sobe/desce,
**O/P** esquerda/direita, **M** sino.
Joystick 1: direções andam, fogo toca o sino.
A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma
com fita principal (gaming/TLOAD) e fita
reserva (BASIC, LOAD+RUN): 6 builds, 12 fitas
WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mazer.wav` / `mazer.cas` | `mazer-basic.wav` / `mazer-basic.cas` |
| RG6 fiel (preto sobre branco) | `mazer-mono.wav` / `mazer-mono.cas` | `mazer-mono-basic.wav` / `mazer-mono-basic.cas` |
| SG6 em blocos | `mazer-sg6.wav` / `mazer-sg6.cas` | `mazer-sg6-basic.wav` / `mazer-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| mazer | $2FA6 |
| mazer-basic | $3184 |
| mazer-mono | $2FC3 |
| mazer-mono-basic | $31A1 |
| mazer-sg6 | $2FB9 |
| mazer-sg6-basic | $3197 |

Modo de jogo (gaming mode), IRQ própria,
matriz de teclado direta via AY-3-8910 com
reg7 reescrito a cada varredura e desenho
incremental (só o que muda é redesenhado). Na
CG6: fundo azul, jogador e textos amarelos,
pilares e fantasma vermelhos. Na SG6 cada
bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre
fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente:
`preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`),
tudo verde nas três versões: CG6 108/108, RG6
109/109 (com a checagem extra de preto sobre
branco) e SG6 108/108. O roteiro cobre título,
A nível, B cota, H ajuda, início no teclado,
andar com A/Z e O/P, Q inerte, sino que
congela, piloto que foge do fantasma (sino e
fuga quando o sino está em espera) e segue o
caminho até cada estrela até cumprir a cota de
8 (com vida extra na metade), vitória e bônus,
derrota no difícil parado até o fantasma pegar
ou o tempo acabar e zerar as vidas, pausa com
ENTER/R/T, cota 12 e joystick 1 (inclusive o
baixo via Q) cumprindo a cota, além de porta
de vídeo, ausência de violação de direção do
AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em
simulação Z80; não prova carga de fita, som,
teclado/joystick físicos nem temporização em
hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram
geradas com `-Cz--fast`, e para hardware real
pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem
afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`,
`build.sh`, `src/mazer.c`, `tests/smoke_z80.py`,
6 previews e, por build (6), executável,
`.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado
em catálogo, `repo/` ou anexos.
