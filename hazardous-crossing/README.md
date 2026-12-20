# Hazardous Crossing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 262 era **"The Lion and the
Three Bulls"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Hazardous Crossing**, de Michael Woodruff,
type-in ZX81 1K publicado em *Sinclair Programs*,
**setembro/outubro de 1982, p. 31** (corpo da edição
conferido). Na descrição pública, o jogador sai da linha
F, no topo da grade, e tenta chegar à linha A, embaixo,
andando de ponto em ponto; o computador se esconde em
algum lugar da grade, move-se com regularidade que dá
para aprender jogando e precisa ser evitado para alcançar
a linha de segurança. Como o programa cabia em 1K, não
havia gráficos: a grade era desenhada à parte e a posição
marcada com moeda ou contador, e duas linhas extras
podiam ser acrescentadas para mostrar os movimentos do
computador.

O slug `hazardous-crossing` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen, título e
fonte; Hazard, The Crossing e Channel Crossing são outros
jogos). A pasta reservada `the-lion-and-the-three-bulls/`
foi renomeada para `hazardous-crossing/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você começa na linha **F** de uma grade de 8 colunas por
6 linhas (F, E, D, C, B, A) e precisa chegar à linha
**A**. Um guardião invisível patrulha uma das fileiras do
meio, andando de um lado para o outro com regularidade —
aprenda o ritmo dele e escolha a hora de passar. Se você
pisar na casa dele, ou ele pisar na sua, perde uma das 3
vidas. Com **M** (ou fogo) você espia o guardião por
instantes, 3 vezes por travessia, como as linhas extras
do original que mostravam o computador. Chegar à linha A
vale +100, mais bônus por poucos passos; na metade da
cota vem uma vida extra. Cumprir a cota dá bônus de +300,
mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — no
  fácil o guardião anda a cada dois passos seus; no
  difícil são dois guardiões.
- **B** no título: cota de 5 ou 8 travessias.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: grade 8x6
desenhada na tela com letras F..A e colunas 1..8 (o
original usava grade de papel e entrada por referência,
número antes da letra), passo com O/P/A/Z ou joystick,
incluindo diagonais combinando direções, guardião em
patrulha horizontal regular numa fileira (dois no
difícil), espiada limitada a 3 por travessia, 3 vidas,
pontuação, cota com bônus, níveis, pausa e ajuda no
padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** esquerda/direita, **A/Z**
cima/baixo, **M** espia. Joystick 1: direções andam,
fogo espia. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hazardous-crossing.wav` / `hazardous-crossing.cas` | `hazardous-crossing-basic.wav` / `hazardous-crossing-basic.cas` |
| RG6 fiel (preto sobre branco) | `hazardous-crossing-mono.wav` / `hazardous-crossing-mono.cas` | `hazardous-crossing-mono-basic.wav` / `hazardous-crossing-mono-basic.cas` |
| SG6 em blocos | `hazardous-crossing-sg6.wav` / `hazardous-crossing-sg6.cas` | `hazardous-crossing-sg6-basic.wav` / `hazardous-crossing-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| hazardous-crossing | $2DC5 |
| hazardous-crossing-basic | $2FA3 |
| hazardous-crossing-mono | $2DEC |
| hazardous-crossing-mono-basic | $2FCA |
| hazardous-crossing-sg6 | $2E40 |
| hazardous-crossing-sg6-basic | $301E |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: fundo azul, grade e
textos amarelos, jogador vermelho e verde, linha F
vermelha e linha A amarela. Na SG6 cada bloco tem uma cor
só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 91/91, RG6 92/92 (com a checagem
extra de preto sobre branco) e SG6 91/91. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, passos com Z/A, espiada com M, Q inerte,
piloto que desce de F até A fugindo do guardião até
cumprir a cota (com vida extra na metade), vitória e
bônus, derrota procurando o guardião no difícil (dois
guardiões) até zerar as vidas, pausa com ENTER/R/T,
cota 8 e joystick 1 (inclusive o baixo via Q) cumprindo
a cota, além de porta de vídeo, ausência de violação de
direção do AY reg7 e BSS < $4000.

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
`src/hazardous-crossing.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
