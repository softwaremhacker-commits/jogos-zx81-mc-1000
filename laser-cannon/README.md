# Laser Cannon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 262 era **"The Lion, the Fox
and the Ass"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula (leão, raposa e burro caçam juntos e
dividem o espólio). Sem edição confirmada, foi feita
a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Laser Cannon**, de C. I. Barnatt,
type-in ZX81 1K publicado em *Sinclair Programs*,
**setembro/outubro de 1982, p. 47** (corpo da edição
conferido no texto da revista: frota de 20 naves X
atacando, destruir pelo menos 15 ou ser destruído,
canhão movido para cima e para baixo, tecla de fogo
dispara o laser e cada movimento ou tiro gasta 1
das 200 unidades de combustível; candidatos do mesmo
sumário já convertidos ou variantes de título já
usado, como Sharpshooter/Sharp Shooter, Climber,
Skittles e Space Capsule, foram descartados).

O slug `laser-cannon` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes
de fixar, incluindo variantes com e sem hífen e a
fonte revista+edição+página; Laser Bases e Laser
Blast são outros títulos já convertidos). A pasta
reservada `the-lion-the-fox-and-the-ass/` foi
renomeada para `laser-cannon/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública
do original, com as adaptações declaradas abaixo.

## Como jogar

Uma frota de 20 naves X ataca, uma a uma, vindo da
direita numa fileira sorteada e avançando para a
base. O canhão de laser fica no trilho da esquerda:
alinhe a fileira e dispare com **M** (ou o fogo do
joystick) para destruir a nave, valendo 100 pontos.
Se a nave chegar à base, ela escapa. Mover e atirar
gasta 1 unidade do tanque de 200, mostrado no placar
e na barra no topo; tanque vazio é derrota. Cumprir
a cota de 15 destruídas (ou 18, na cota maior) vence:
na cota 15, a 6ª fuga é derrota; na de 18, a 3ª. Na
metade da cota as naves ficam mais rápidas. Cumprir
a cota dá bônus de +300, mais +2 por unidade de
combustível restante e +100 por fuga evitada além da
permitida.

- **A** no título: nível (fácil/normal/difícil) —
  velocidade das naves.
- **B** no título: cota de 15 ou 18 naves destruídas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: as
naves vêm uma a uma em fileira sorteada num campo
com estrelas, o feixe do laser é desenhado na
fileira, entram cota 15/18 com limite de fugas,
metade da cota acelerando as naves, pontuação com
bônus, níveis, pausa e ajuda no padrão das
conversões. Textos em pt-BR sem acentos.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** move o canhão, **M**
dispara. Joystick 1: cima/baixo move, fogo dispara.
A tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `laser-cannon.wav` / `laser-cannon.cas` | `laser-cannon-basic.wav` / `laser-cannon-basic.cas` |
| RG6 fiel (preto sobre branco) | `laser-cannon-mono.wav` / `laser-cannon-mono.cas` | `laser-cannon-mono-basic.wav` / `laser-cannon-mono-basic.cas` |
| SG6 em blocos | `laser-cannon-sg6.wav` / `laser-cannon-sg6.cas` | `laser-cannon-sg6-basic.wav` / `laser-cannon-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| laser-cannon | $2AAB |
| laser-cannon-basic | $2C89 |
| laser-cannon-mono | $2AD3 |
| laser-cannon-mono-basic | $2CB1 |
| laser-cannon-sg6 | $2C19 |
| laser-cannon-sg6-basic | $2DF7 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: espaço azul, textos
e canhão amarelos, naves X, feixe e trilho vermelhos.
Na SG6 a nave é a letra X em blocos e o placar é em
blocos semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 88/88, RG6 89/89 (com a checagem
extra de preto sobre branco) e SG6 88/88. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, canhão no trilho, nave X no campo, tanque
de 200, tiro contado, Q inerte, tiro errado custando
combustível sem destruir, fim do trilho quicando,
piloto que alinha a fileira e destrói as naves até
cumprir a cota (com metade da cota), vitória e bônus,
derrota parado no difícil até as fugas zerarem, pausa
com ENTER/R/T, cota 18 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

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
`src/laser-cannon.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
