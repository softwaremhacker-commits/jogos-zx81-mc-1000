# Shooting Range — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 263 era **"The Man and the
Satyr"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Shooting Range**, de Christopher Wysocki,
type-in ZX81 publicado em *Sinclair Programs*,
**setembro/outubro de 1982, p. 11** (corpo da edição
conferido: na mesma edição, Bean Cup é programa de ZX80 e
Earth Defence/Amaze são da seção Spectrum, por isso não
foram usados). Na descrição pública, atira-se numa
fileira de letras que muda sem parar, com valores de 1
para A até 26 para Z, buscando a maior pontuação; um
quadrado cinzento viaja pela fileira como limite de
tempo e o jogo acaba se ele não for derrubado antes de
chegar ao fim das fileiras. O canhão move-se para a
direita e para a esquerda com as teclas de cursor, a
tecla de cursor para cima atira, e só um tiro pode ser
disparado por vez — é preciso antecipar a posição do
alvo.

O slug `shooting-range` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen, título e
fonte; Shooting Gallery e Sharp Shooter são outros
jogos). A pasta reservada `the-man-and-the-satyr/` foi
renomeada para `shooting-range/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Duas fileiras de letras rolam para a esquerda no topo da
tela. Mova o canhão na base e atire para cima: cada
letra derrubada vale sua posição no alfabeto (A=1 até
Z=26), mas a letra da fileira de baixo bloqueia o tiro
para a de cima. De tempos em tempos surge o **quadrado
cinzento** numa das fileiras, viajando com a rolagem:
derrube-o para +50, antecipando o tiro; se ele sair pela
esquerda, perde uma das 3 vidas. Na metade da cota vem
uma vida extra. Cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — muda a
  velocidade da rolagem das fileiras.
- **B** no título: cota de 5 ou 8 quadrados cinzentos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: duas
fileiras de 16 letras rolando para a esquerda (o original
usava fileiras de letras em constante mudança), canhão
com O/P ou joystick, M/fogo atira com um tiro por vez,
quadrado cinzento valendo +50 e custando uma das 3 vidas
ao escapar (no original ele encerrava o jogo), cota de
5/8 cinzentos com bônus, níveis, pausa e ajuda no padrão
das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** esquerda/direita, **M** atira.
Joystick 1: esquerda/direita movem, fogo atira. A tecla
**Q** é inerte no teclado, pois é o "baixo" do joystick
1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `shooting-range.wav` / `shooting-range.cas` | `shooting-range-basic.wav` / `shooting-range-basic.cas` |
| RG6 fiel (preto sobre branco) | `shooting-range-mono.wav` / `shooting-range-mono.cas` | `shooting-range-mono-basic.wav` / `shooting-range-mono-basic.cas` |
| SG6 em blocos | `shooting-range-sg6.wav` / `shooting-range-sg6.cas` | `shooting-range-sg6-basic.wav` / `shooting-range-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| shooting-range | $2B99 |
| shooting-range-basic | $2D77 |
| shooting-range-mono | $2BBE |
| shooting-range-mono-basic | $2D9C |
| shooting-range-sg6 | $2C2E |
| shooting-range-sg6-basic | $2E0C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: fundo azul, letras e
textos amarelos, canhão e tiro vermelhos e quadrado
cinzento verde. Na SG6 cada bloco tem uma cor só, então
o placar e os desenhos são em blocos semigrafados sobre
fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 88/88, RG6 89/89 (com a checagem
extra de preto sobre branco) e SG6 88/88. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, canhão com O/P, tiro com M, Q inerte, piloto
que mira no quadrado cinzento antecipando a rolagem até
cumprir a cota (com vida extra na metade), vitória e
bônus, derrota deixando o cinzento escapar no difícil
até zerar as vidas, pausa com ENTER/R/T, cota 8 e
joystick 1 (inclusive o baixo via Q) cumprindo a cota,
além de porta de vídeo, ausência de violação de direção
do AY reg7 e BSS < $4000.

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
`src/shooting-range.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
