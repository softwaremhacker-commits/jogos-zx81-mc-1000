# Death Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 261 era **"The Lark and the
Farmer"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Death Race**, de M. D. Samuels, type-in
ZX81 16K publicado em *ZX Computing*, **outubro/novembro
de 1983, p. 91** (corpo da edição conferido). Na descrição
pública, o carro cruza a tela o maior número de vezes
possível entre bloqueios montados pelos oponentes: os
cinza, malfeitos, quebram e dão pontos; os pretos custam
uma vida. Cruzar a tela dá pontos, a cada quatro
travessias vem uma vida extra e são 5 vidas, com teclas
de subir e descer.

O slug `death-race` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen, título e
fonte; Maze Death Race é outro jogo). A pasta
reservada `the-lark-and-the-farmer/` foi renomeada
para `death-race/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

O carro avança sozinho por uma pista de 6 faixas cheia
de bloqueios. Troque de faixa para quebrar os bloqueios
cinza (+10 cada) e fugir dos pretos, que custam uma das
5 vidas. Cruzar a pista inteira vale +50 e a cada 4
travessias vem uma vida extra. Segurar o freio reduz o
ritmo de avanço pela metade. Na metade da cota o carro
acelera e os bloqueios aumentam. Cumprir a cota dá bônus
de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — ritmo
  de avanço e quantidade de bloqueios.
- **B** no título: cota de 8 ou 12 travessias.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: pista de
6 faixas com avanço automático no ritmo do nível (o
original avançava a cada passo do laço), freio segurando
M/fogo, O/P inertes, pontuação, cota com bônus, níveis,
pausa e ajuda no padrão das conversões. Na CG6 a paleta
não tem preto, então o bloqueio preto sai verde sólido e
o cinza amarelo vazado; na SG6, cinza verde, preto
vermelho e carro amarelo em blocos.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** troca de faixa, **M** freia.
Joystick 1: cima/baixo troca de faixa, fogo freia. A
tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `death-race.wav` / `death-race.cas` | `death-race-basic.wav` / `death-race-basic.cas` |
| RG6 fiel (preto sobre branco) | `death-race-mono.wav` / `death-race-mono.cas` | `death-race-mono-basic.wav` / `death-race-mono-basic.cas` |
| SG6 em blocos | `death-race-sg6.wav` / `death-race-sg6.cas` | `death-race-sg6-basic.wav` / `death-race-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| death-race | $2D37 |
| death-race-basic | $2F15 |
| death-race-mono | $2D63 |
| death-race-mono-basic | $2F41 |
| death-race-sg6 | $2D99 |
| death-race-sg6-basic | $2F77 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: céu e pista azuis,
textos e bloqueios cinza amarelos, carro vermelho e
bloqueios pretos verdes sólidos. Na SG6 cada bloco tem
uma cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, A/Z trocando de faixa, freio, Q/O/P inertes,
piloto que foge do preto e quebra cinza cruzando até a
cota (com vida extra na quarta travessia e metade da
cota), vitória e bônus, derrota procurando bloqueio
preto no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 12 e joystick 1 (inclusive o baixo via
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
`src/death-race.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
