# Space Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 257 era **"The Fighting Cocks and
the Eagle"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(dois galos brigam, o vencedor canta no telhado e a águia
o leva; o derrotado sobrevive). Sem edição confirmada,
foi feita a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Space Maze**, de Dominic Stocqueler, type-in
ZX81 publicado em *Home Computing Weekly* nº 2, **15 de
março de 1983, p. 27** (índice de type-ins da revista, com
a máquina ZX81 registrada para o programa; na mesma página
consta Munch, também ZX81).

O slug `space-maze` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página; `maze`, `dragon-maze`,
`space-shuttle` e afins são outros jogos, já convertidos).
A pasta reservada `the-fighting-cocks-and-the-eagle/` foi
renomeada para `space-maze/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você pilota a nave num labirinto espacial de pilares
(arena 16×9). Pegue a estrela da vez: vale 50 pontos, e a
cada quarta estrela vem uma dourada, de 100. Três
alienígenas perseguem a nave pelo caminho mais curto;
encostar num deles custa uma vida (são 3) e a rodada
recomeça com a nave e os alienígenas nas posições
iniciais. O **M** (ou fogo) dispara um pulso que atordoa
por alguns passos os alienígenas a distância até 2 da
nave, com recarga entre um pulso e outro. Na metade da
cota os alienígenas aceleram. Cumprir a cota dá bônus de
+300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  alienígenas mais rápidos.
- **B** no título: cota de 8 ou 12 estrelas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o labirinto
vira arena de células com pilares fixos, nave livre,
estrela da vez com dourada a cada quatro, 3 alienígenas
perseguidores, pulso atordoador com recarga, pontuação,
cota com bônus, vidas, níveis, pausa e ajuda no padrão
das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A/Z** sobe/desce, **M** dispara o pulso. Joystick 1:
direções anda, fogo dispara o pulso. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1. Textos
em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-maze.wav` / `space-maze.cas` | `space-maze-basic.wav` / `space-maze-basic.cas` |
| RG6 fiel (preto sobre branco) | `space-maze-mono.wav` / `space-maze-mono.cas` | `space-maze-mono-basic.wav` / `space-maze-mono-basic.cas` |
| SG6 em blocos | `space-maze-sg6.wav` / `space-maze-sg6.cas` | `space-maze-sg6-basic.wav` / `space-maze-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| space-maze | $3403 |
| space-maze-basic | $35E1 |
| space-maze-mono | $342F |
| space-maze-mono-basic | $360D |
| space-maze-sg6 | $3474 |
| space-maze-sg6-basic | $3652 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: fundo azul, nave e
pilares verdes, estrelas e textos amarelos, alienígenas
vermelhos. Na SG6 cada bloco tem uma cor só, então o
placar e os desenhos são em blocos semigrafados sobre
fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 91/91, RG6 92/92 (com a checagem
extra de preto sobre branco) e SG6 91/91. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, pulso com M,
alienígena descendo, piloto em BFS até a estrela fugindo
dos alienígenas (com pulso quando algum cola) até cumprir
a cota (com metade da cota), vitória e bônus, derrota
parado no difícil até zerar as vidas, pausa com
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
`src/space-maze.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
