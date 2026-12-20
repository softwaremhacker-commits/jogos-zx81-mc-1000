# Twos Up — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 255 era **"The Bull and the Goat"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o touro fugindo do leão
se esconde na caverna e o bode o ataca com os chifres). Sem
edição confirmada, foi feita a troca declarada por um type-in
ZX81 ainda não convertido.

**Substituto: Twos Up** (grafado "Two's Up" no sumário), de
T E Newham, type-in ZX81 16K publicado em *Sinclair Programs*,
setembro/outubro de **1982**, p. **30**. A descrição no corpo da
edição diz, em resumo: é o jogo australiano de apostas em que
duas moedas são giradas e aposta-se em como elas caem, em geral
par ou ímpar, levando em conta as quatro combinações
cara/coroa, com odds de 5-2 contra o acerto da combinação.

Candidato descartado por ser do Spectrum, apesar de aparecer
em lista de type-ins: Bun Fight (*Sinclair User*, janeiro de
1984, p. 147, programa para o Spectrum).

O slug `twos-up` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte revista+edição+página). A
pasta reservada `the-bull-and-the-goat/` foi renomeada para
`twos-up/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Duas moedas grandes giram na banca. Antes de girar, escolha a
combinação exata apostada (cara+cara, cara+coroa, coroa+cara
ou coroa+coroa, nas quatro caixas) e a aposta de 1 a 3 fichas.
Ao girar, as faces das moedas viram em ritmos desencontrados:
segure as moedas no instante em que as faces conferem com a
aposta. Acerto exato vale 50 pontos por ficha, mais bônus pelo
tempo que restava na barra; acertar só a paridade (iguais ou
diferentes, como na aposta par/ímpar) vale 10 por ficha, sem
contar para a cota; paridade errada, ou deixar a barra esgotar
e a moeda cair, custa uma vida (são 3) e 10 pontos por ficha.
Na metade da cota as moedas giram mais rápido. Cumprir a cota
dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — moedas
  virando mais rápido e menos tempo para segurar.
- **B** no título: cota de 8 ou 12 acertos exatos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: o jogo de
apostas para dois vira um jogador contra a banca, com o giro
controlado pelo jogador (segurar no instante certo) em vez de
sorteio puro; a aposta par/ímpar vira o prêmio de paridade e a
combinação exata das quatro é o acerto que conta para a cota;
fichas de 1 a 3 multiplicam prêmios e perdas, e cota com
bônus, vidas, níveis, pausa e ajuda seguem o padrão das
conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** escolhe a combinação, **A/Z** sobe/desce as
fichas, **M** gira e segura. Joystick 1: esquerda/direita
escolhe a combinação, cima/baixo ajusta as fichas, fogo gira e
segura. A tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `twos-up.wav` / `twos-up.cas` | `twos-up-basic.wav` / `twos-up-basic.cas` |
| RG6 fiel (preto sobre branco) | `twos-up-mono.wav` / `twos-up-mono.cas` | `twos-up-mono-basic.wav` / `twos-up-mono-basic.cas` |
| SG6 em blocos | `twos-up-sg6.wav` / `twos-up-sg6.cas` | `twos-up-sg6-basic.wav` / `twos-up-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| twos-up | $2D57 |
| twos-up-basic | $2F35 |
| twos-up-mono | $2D7F |
| twos-up-mono-basic | $2F5D |
| twos-up-sg6 | $2E72 |
| twos-up-sg6-basic | $3050 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são redesenhadas).
Na CG6: fundo azul, moedas douradas com cara verde (C) e coroa
vermelha (K), textos amarelos e barra do tempo vermelha. Na
SG6 cada bloco tem uma cor só, então o placar e os desenhos
são em blocos semigrafados, com as moedas douradas e as faces
verde/vermelha.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 90/90, RG6 91/91 (com a checagem extra de
preto sobre branco) e SG6 90/90. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte, escolha
da combinação O/P, fichas A/Z, giro com M, faces virando,
piloto segurando no exato até cumprir a cota (com metade da
cota), vitória e bônus, derrota girando sem segurar no difícil
até zerar as vidas, pausa com ENTER/R/T, cota 12 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de porta de
vídeo, ausência de violação de direção do AY reg7 e
BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não
renderiza SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem afirmação de
teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/twos-up.c`, `tests/smoke_z80.py`, 6 previews e, por build
(6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
