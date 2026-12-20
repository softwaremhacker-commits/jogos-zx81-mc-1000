# Space Capsule — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 261 era **"The Lion and the
Fox"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Space Capsule**, de Colin Healey, type-in
para o ZX81 sem expansão publicado em *Sinclair
Programs*, **setembro/outubro de 1982, p. 44** (corpo da
edição conferido). Na descrição pública, a nave é lançada
embaixo da tela, sobe ao topo e cai de volta à Terra;
enquanto cai, a plataforma de pouso se move e o jogador
manobra a nave para pousar nela.

O slug `space-capsule` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen, título e
fonte; Applejack/Apple Jack, de outra edição, já estava
convertido e não é este jogo). A pasta reservada
`the-lion-and-the-fox/` foi renomeada para
`space-capsule/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

A cápsula cai fileira a fileira sobre o campo, e a
plataforma de pouso anda pelo chão, voltando nas pontas
a cada fileira de queda. Manobre a cápsula para pousar
sobre a plataforma: cada pouso vale 100 pontos e a
próxima descida é mais rápida. O retrofoguete sobe uma
fileira e vale 10 pontos, mas são só 6 por descida. Cair
fora da plataforma custa uma vida (são 3). Na metade da
cota a queda acelera. Cumprir a cota dá bônus de +300,
mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — ritmo
  de queda da cápsula.
- **B** no título: cota de 8 ou 12 pousos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: grade
16×9 com queda fileira a fileira, plataforma de duas
colunas que anda e volta nas pontas, retrofoguete com
combustível limitado por descida, pontuação, cota com
bônus, níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** manobra, **M** retrofoguete.
Joystick 1: esquerda/direita manobra, fogo é o
retrofoguete. A tecla **Q** é inerte no teclado, pois é
o "baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-capsule.wav` / `space-capsule.cas` | `space-capsule-basic.wav` / `space-capsule-basic.cas` |
| RG6 fiel (preto sobre branco) | `space-capsule-mono.wav` / `space-capsule-mono.cas` | `space-capsule-mono-basic.wav` / `space-capsule-mono-basic.cas` |
| SG6 em blocos | `space-capsule-sg6.wav` / `space-capsule-sg6.cas` | `space-capsule-sg6-basic.wav` / `space-capsule-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| space-capsule | $29F3 |
| space-capsule-basic | $2BD1 |
| space-capsule-mono | $2A1D |
| space-capsule-mono-basic | $2BFB |
| space-capsule-sg6 | $2AE5 |
| space-capsule-sg6-basic | $2CC3 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: céu azul, cápsula e
textos amarelos, plataforma vermelha. Na SG6 cada bloco
tem uma cor só, então o placar e os desenhos são em
blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, retrofoguete com recarga, Q inerte, cápsula
O/P e A/Z inertes, piloto que manobra até a plataforma
que anda (antecipando o passo final) até cumprir a cota
(com metade da cota), vitória e bônus, derrota parado
no difícil até zerar as vidas, pausa com ENTER/R/T,
cota 12 e joystick 1 (inclusive o baixo via Q)
cumprindo a cota, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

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
`src/space-capsule.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
