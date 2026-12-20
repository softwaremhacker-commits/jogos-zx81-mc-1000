# Venuzian Invasion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 259 era **"The Horse and the
Donkey"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o cavalo recusa aliviar a carga do burro e acaba
carregando tudo sozinho). Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Venuzian Invasion**, type-in ZX81 16K
publicado em *Sinclair Programs*, **fevereiro de 1984,
p. 39** (o índice de type-ins ZX80/81 da revista e a
Sinclair Library registram o título para ZX81 16K;
autor não identificado nas fontes consultadas. O corpo
das edições foi conferido nos candidatos descartados:
programas do sumário como Carol e Card Gambit, de
dezembro de 1983, e Two-Stroke Engine, de novembro de
1983, são declarados Spectrum no corpo, e títulos como
Duck Shoot, Quest e Climber já estavam convertidos).

O slug `venuzian-invasion` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes
de fixar, incluindo variantes com e sem hífen, variantes
de título e a fonte revista+edição+página). A pasta
reservada `the-horse-and-the-donkey/` foi renomeada para
`venuzian-invasion/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é a nave defensora no topo de uma arena cercada
(16×9) e a gravidade de Vênus puxa a nave para baixo
sem parar. Colete os cristais de energia que surgem no
campo: valem 50 pontos, e a cada quatro cristais vem o
cristal de ouro, que vale 100 e deixa você invencível
por um tempo. Pousar na base, no fundo, vale +10 e
começa uma nova descida. Dois drones venuzianos
perseguem a nave passo a passo; drone que encosta custa
uma vida (são 3). O tiro de pulso com M/fogo vai para
cima: drone na mesma coluna acima da nave é abatido,
volta para o canto e vale +25; tiro no vazio só gasta
a recarga entre um tiro e outro. Invencível, encostar
em drone também o abate (+25). Na metade da cota a
gravidade aperta, os drones aceleram e um terceiro
entra no campo. Cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  gravidade e drones mais rápidos.
- **B** no título: cota de 10 ou 16 cristais.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a invasão
vira arena de células com a nave sob gravidade
venusiana, cristais surgindo um de cada vez, cristal de
ouro com invencibilidade, pouso na base com nova
descida, drones perseguindo passo a passo (o terceiro
na metade da cota), tiro de pulso para cima com
recarga que abate drone da mesma coluna, pontuação,
cota com bônus, vidas, níveis, pausa e ajuda no padrão
das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A** sobe contra a gravidade, **Z** desce mais rápido,
**M** dispara o pulso. Joystick 1: direções move, fogo
dispara. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `venuzian-invasion.wav` / `venuzian-invasion.cas` | `venuzian-invasion-basic.wav` / `venuzian-invasion-basic.cas` |
| RG6 fiel (preto sobre branco) | `venuzian-invasion-mono.wav` / `venuzian-invasion-mono.cas` | `venuzian-invasion-mono-basic.wav` / `venuzian-invasion-mono-basic.cas` |
| SG6 em blocos | `venuzian-invasion-sg6.wav` / `venuzian-invasion-sg6.cas` | `venuzian-invasion-sg6-basic.wav` / `venuzian-invasion-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| venuzian-invasion | $36A4 |
| venuzian-invasion-basic | $3882 |
| venuzian-invasion-mono | $36C4 |
| venuzian-invasion-mono-basic | $38A2 |
| venuzian-invasion-sg6 | $36CB |
| venuzian-invasion-sg6-basic | $38A9 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: espaço azul, nave e
textos amarelos, drones vermelhos e cristal verde. Na
SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 95/95, RG6 96/96 (com a checagem
extra de preto sobre branco) e SG6 95/95. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, tiro de pulso com M
no vazio e a recarga, a gravidade puxando a nave,
drones perseguindo, piloto em BFS até o cristal
fugindo dos drones até cumprir a cota (com metade da
cota e o terceiro drone), vitória e bônus, derrota
parado no difícil até zerar as vidas, pausa com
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
`src/venuzian-invasion.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
