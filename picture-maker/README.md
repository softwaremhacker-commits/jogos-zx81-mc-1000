# Picture Maker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 257 era **"The Fisherman and the
Little Fish"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula (o
peixinho pede para ser solto e crescer, e o pescador prefere
o ganho certo ao incerto). Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não convertido.

**Substituto: Picture Maker**, de Nick Godwin, type-in ZX81
publicado em *Home Computing Weekly* nº 15, **14 de junho de
1983, pp. 19-20** (índice de type-ins da revista, com a
máquina ZX81 registrada para o programa).

O slug `picture-maker` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página). A pasta reservada
`the-fisherman-and-the-little-fish/` foi renomeada para
`picture-maker/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

No cavalete (tela 16×9, potes de tinta embaixo), o desenho do
quadro aparece marcado em contorno: 6 células formando casa,
peixe, estrela, barco, flor ou árvore. Ande com o pincel e
pinte cada célula marcada: vale 50 pontos, a célula dourada
vale 100. Pintar fora do desenho faz borrão e custa uma vida
(são 3). Fechar o quadro dá bônus de +150 e traz o próximo
desenho. Cada quadro tem relógio — fácil 90s, normal 60s,
difícil 40s — e o tempo esgotado também custa uma vida. Na
metade da cota o relógio dos quadros seguintes encurta 10s.
Cumprir a cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — muda o
  relógio de cada quadro.
- **B** no título: cota de 12 ou 20 células pintadas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: o fazedor de
quadros vira jogo de pintar o contorno célula a célula no
cavalete, com desenhos próprios de 6 células, célula dourada,
borrão custando vida, relógio por quadro, pontuação, cota com
bônus, vidas, níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** anda para esquerda/direita, **A/Z** sobe e
desce, **M** pinta a célula. Joystick 1: direções andam com o
pincel, fogo pinta. A tecla **Q** é inerte no teclado, pois é
o "baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `picture-maker.wav` / `picture-maker.cas` | `picture-maker-basic.wav` / `picture-maker-basic.cas` |
| RG6 fiel (preto sobre branco) | `picture-maker-mono.wav` / `picture-maker-mono.cas` | `picture-maker-mono-basic.wav` / `picture-maker-mono-basic.cas` |
| SG6 em blocos | `picture-maker-sg6.wav` / `picture-maker-sg6.cas` | `picture-maker-sg6-basic.wav` / `picture-maker-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| picture-maker | $2EF8 |
| picture-maker-basic | $30D6 |
| picture-maker-mono | $2F00 |
| picture-maker-mono-basic | $30DE |
| picture-maker-sg6 | $2F62 |
| picture-maker-sg6-basic | $3140 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são redesenhadas).
Na CG6: ateliê azul, pintura verde, célula dourada e textos
amarelos, borrão e pincel vermelhos. Na SG6 cada bloco tem uma
cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 91/91, RG6 92/92 (com a checagem extra de
preto sobre branco) e SG6 91/91. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte, andar
O/P, subir/descer A/Z, relógio andando, piloto pintando as
células marcadas até cumprir a cota (com metade da cota),
vitória e bônus, derrota por borrões no difícil até zerar as
vidas, pausa com ENTER/R/T, cota 20 e joystick 1 (inclusive
o baixo via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e BSS < $4000.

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
`src/picture-maker.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
