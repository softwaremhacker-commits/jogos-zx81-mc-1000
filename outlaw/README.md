# Outlaw — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 259 era **"The Hawk and the
Nightingale"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o falcão pega o rouxinol e recusa soltá-lo pela promessa
de uma presa maior). Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não convertido.

**Substituto: Outlaw**, de D G Lomas, type-in ZX81 16K
publicado em *Sinclair Programs*, **novembro/dezembro de
1982, p. 40** (corpo da edição conferido: jogo de reação
com cinco vilões que levam a mão à arma em ordem
aleatória; apertar a tecla certa antes que matem você,
com os bandidos caindo mortos redesenhados em animação
lenta. Na mesma edição, Card Gambit e Carol são do
Spectrum, e foram descartados por isso).

O slug `outlaw` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página; não há outro Outlaw convertido).
A pasta reservada `the-hawk-and-the-nightingale/` foi
renomeada para `outlaw/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Cinco bandidos esperam na rua e, um de cada vez, um
deles leva a mão à arma depois de uma espera aleatória.
Quando ele saca (braço estendido, arma à mostra e "!"
sobre o chapéu), abre a janela de reação, mostrada na
barra no topo da rua: mova a mira até ele e atire antes
que a barra acabe. Abater vale 100 pontos, mais bônus
de rapidez conforme a barra restante. Se a janela
fechar, o bandido atira primeiro e você perde uma vida
(são 3). Tiro antes de sacar, ou no bandido errado, é
erro e a arma recarrega por um tempo — errar o alvo com
ele já de arma na mão ainda corta a janela pela metade.
Às vezes é finta: o bandido levanta as mãos ao alto, e
atirar nele custa uma vida; esperar a finta passar vale
+25. Na metade da cota as fintas ficam frequentes e a
janela aperta. Cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  espera e janela de reação mais curtas.
- **B** no título: cota de 10 ou 16 abatidos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a tecla
certa de cada vilão vira mira móvel entre os cinco com
tiro, janela de reação com barra e bônus de rapidez,
tiro cedo/errado com recarga (erro no alvo corta a
janela), finta de mãos ao alto que não se deve atirar,
pontuação, cota com bônus, vidas, níveis, pausa e ajuda
no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move a mira entre os cinco
bandidos, **M** atira. Joystick 1: esquerda/direita move
a mira, fogo atira. A tecla **Q** é inerte no teclado,
pois é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `outlaw.wav` / `outlaw.cas` | `outlaw-basic.wav` / `outlaw-basic.cas` |
| RG6 fiel (preto sobre branco) | `outlaw-mono.wav` / `outlaw-mono.cas` | `outlaw-mono-basic.wav` / `outlaw-mono-basic.cas` |
| SG6 em blocos | `outlaw-sg6.wav` / `outlaw-sg6.cas` | `outlaw-sg6-basic.wav` / `outlaw-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| outlaw | $3088 |
| outlaw-basic | $3266 |
| outlaw-mono | $30B6 |
| outlaw-mono-basic | $3294 |
| outlaw-sg6 | $2F8D |
| outlaw-sg6-basic | $316B |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: céu azul, mira e
textos amarelos, bandidos e chão vermelhos. Na SG6
cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, tiro cedo com recarga, Q inerte, mira O/P e
A/Z inertes, piloto que mira no bandido ativo, espera
sacar sem atirar na finta e abate até cumprir a cota
(com metade da cota e finta surgindo), vitória e bônus,
derrota parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 16 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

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
`src/outlaw.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
