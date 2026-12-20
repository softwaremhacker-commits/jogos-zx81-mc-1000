# Rhino — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 258 era **"The Frogs and the
Ox"** (fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula. Sem
edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Rhino**, de John Webster, type-in ZX81
(cerca de 4K) publicado em *Sinclair Programs*,
**janeiro/fevereiro de 1983, p. 30**. A descrição no
corpo da edição confirma a plataforma e a mecânica: na
planície africana, chegar ao acampamento (H) fugindo
dos rinocerontes famintos, que são burros e param de
perseguir quando há uma árvore na frente deles; a
estratégia é manter uma árvore entre você e eles.

O slug `rhino` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen, título comercial
homônimo e a fonte revista+edição+página). A pasta
reservada `the-frogs-and-the-ox/` foi renomeada para
`rhino/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

Você está numa planície cercada (16×9), sai da esquerda
e precisa chegar ao acampamento, à direita: cada
chegada vale 150 pontos. Dois rinocerontes perseguem
você passo a passo, mas são burros: a árvore na frente
deles os desvia para o outro eixo ou os para — use as
árvores como escudo. Rinoceronte que encosta custa uma
vida (são 3). Correr com M/fogo avança duas casas na
última direção, com recarga entre uma corrida e outra;
atravessar um rinoceronte correndo o espanta de volta
para o canto e vale +25. Na metade da cota eles
aceleram e um terceiro entra na planície. Cumprir a
cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  rinocerontes mais rápidos.
- **B** no título: cota de 3 ou 5 chegadas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a
planície vira arena de células com árvores sorteadas
fora do corredor central (para sempre haver caminho),
acampamento fixo à direita, rinocerontes perseguindo
passo a passo e desviando/parando diante de árvore (o
terceiro na metade da cota), corrida de duas casas com
recarga que espanta rinoceronte, pontuação, cota com
bônus, vidas, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A/Z** sobe/desce, **M** corre. Joystick 1: direções
anda, fogo corre. A tecla **Q** é inerte no teclado,
pois é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rhino.wav` / `rhino.cas` | `rhino-basic.wav` / `rhino-basic.cas` |
| RG6 fiel (preto sobre branco) | `rhino-mono.wav` / `rhino-mono.cas` | `rhino-mono-basic.wav` / `rhino-mono-basic.cas` |
| SG6 em blocos | `rhino-sg6.wav` / `rhino-sg6.cas` | `rhino-sg6-basic.wav` / `rhino-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| rhino | $355D |
| rhino-basic | $373B |
| rhino-mono | $3587 |
| rhino-mono-basic | $3765 |
| rhino-sg6 | $34FB |
| rhino-sg6-basic | $36D9 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: planície verde, você e
textos amarelos, terceiro rinoceronte e acampamento
vermelhos, rinocerontes, árvores e cerca azuis. Na SG6
cada bloco tem uma cor só, então o placar e os desenhos
são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 94/94, RG6 95/95 (com a checagem
extra de preto sobre branco) e SG6 94/94. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, árvores e corredor livre, Q inerte, andar O/P
e A/Z, correr duas casas com M e a recarga,
rinocerontes perseguindo, piloto em BFS até o
acampamento fugindo dos rinocerontes e desviando das
árvores até cumprir a cota (com metade da cota e o
terceiro rinoceronte), vitória e bônus, derrota parado
no difícil até zerar as vidas, pausa com ENTER/R/T,
cota 5 e joystick 1 (inclusive o baixo via Q)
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
`src/rhino.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
