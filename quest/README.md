# Quest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 264 era **"The Man, the Boy and
the Donkey"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Quest**, de Iain Millar, type-in ZX81 16K
publicado em *Sinclair Programs*, **novembro de 1983,
p. 18** (corpo da edição conferido: seção ZX-81, não
Spectrum). Na descrição pública, é uma brincadeira para
enganar amigos crédulos: o buscador viaja pelas seis
direções místicas (cima, baixo, trás, frente, entra e
sai) atrás do sentido da vida e da felicidade perfeita,
sem nunca chegar — o recorde citado era de 23 minutos.

O slug `quest` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen, título e fonte). A
pasta reservada `the-man-the-boy-and-the-donkey/` foi
renomeada para `quest/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você é o buscador no espaço místico, um campo de 16×9
com três profundidades. A luz dourada está numa célula e
numa profundidade: o tamanho dela mostra a profundidade,
e o anel no manto mostra a sua. Chegue à célula da luz
na mesma profundidade para achá-la: +200, mais bônus
pelos passos que sobrarem. Cada passo e cada entra/sai
conta, e o limite de passos por luz depende do nível;
ficar sem passos custa uma das 3 vidas. Três
armadilhas materiais (olhos vermelhos, uma por
profundidade) derivam pelo campo e pegam quem pisar
nelas na mesma profundidade. Na metade da cota vem uma
vida extra. Cumprir a cota dá bônus de +300, mais +100
por vida restante.

- **A** no título: nível (fácil/normal/difícil) — muda
  o limite de passos (60/45/30) e a velocidade das
  armadilhas.
- **B** no título: cota de 3 ou 5 luzes.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a luz é
alcançável (no original a busca não terminava), campo
16×9 com 3 profundidades desenhado na tela, A/Z
cima/baixo, O/P trás/frente e M/fogo entra/sai na
profundidade, passos limitados, armadilhas derivando,
3 vidas, pontuação, cota com bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** cima/baixo, **O/P**
trás/frente, **M** entra/sai. Joystick 1: direções
andam, fogo entra/sai. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `quest.wav` / `quest.cas` | `quest-basic.wav` / `quest-basic.cas` |
| RG6 fiel (preto sobre branco) | `quest-mono.wav` / `quest-mono.cas` | `quest-mono-basic.wav` / `quest-mono-basic.cas` |
| SG6 em blocos | `quest-sg6.wav` / `quest-sg6.cas` | `quest-sg6-basic.wav` / `quest-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| quest | $2F6B |
| quest-basic | $3149 |
| quest-mono | $2F94 |
| quest-mono-basic | $3172 |
| quest-sg6 | $2E99 |
| quest-sg6-basic | $3077 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só o que muda é
redesenhado). Na CG6: espaço azul, buscador verde,
luz e textos amarelos, armadilhas vermelhas. Na SG6
cada bloco tem uma cor só, então o placar e os desenhos
são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 91/91, RG6 92/92 (com a checagem
extra de preto sobre branco) e SG6 91/91. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, cima/baixo com A/Z, entra/sai com M, Q inerte,
piloto que anda até a luz nas seis direções e cumpre a
cota (com vida extra na metade), vitória e bônus,
derrota gastando os passos no difícil até zerar as
vidas, pausa com ENTER/R/T, cota 5 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do AY
reg7 e BSS < $4000.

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
`src/quest.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
