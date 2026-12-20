# Inferno — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 264 era **"The Mercury and the
Woodman"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Inferno**, de Robert Caldecott, type-in
ZX81 16K publicado em *Sinclair Programs*, **maio de
1985** (página não localizada no texto digitalizado;
corpo da edição conferido). Na descrição pública, o
prédio mais alto de Londres está em chamas, com pessoas
presas no 17º andar e o 16º já pegando fogo; conforme o
jogo avança, mais fumaça e chamas vão rompendo. O
bombeiro anda pela tela com as teclas 5 a 8, recolhe o
máximo de pessoas e depois vai para a saída, escondida
pela fumaça, tendo de confiar na sorte e na bússola
para escapar.

O slug `inferno` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen, título e fonte). A
pasta reservada `the-mercury-and-the-woodman/` foi
renomeada para `inferno/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você é o bombeiro num andar de 16×9 casas com móveis,
pessoas presas e chamas que se espalham com o tempo.
Encoste numa pessoa para resgatá-la (+100). Com **M**
(ou fogo) você esguicha água e apaga as chamas das
casas vizinhas (+25 cada), mas a carga é limitada —
cada resgate repõe uma carga. Pisar numa chama custa
uma das 3 vidas. A saída fica sob a fumaça no canto
superior direito e só se revela quando a cota de
resgates é cumprida; a bússola no placar (N/S/E/O)
aponta para ela. Chegar à saída com a cota cumprida
vence, com bônus de +300, mais +100 por vida restante.
Na metade da cota vem uma vida extra.

- **A** no título: nível (fácil/normal/difícil) — muda
  a velocidade com que o fogo se espalha e o número de
  chamas iniciais (3/5/7).
- **B** no título: cota de 4 ou 6 resgates.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: andar
desenhado na tela com móveis, resgate ao encostar na
pessoa, chamas que se espalham casa a casa com o tempo,
água com M/fogo apagando as chamas vizinhas com carga
limitada reposta no resgate, saída sob fumaça revelada
ao cumprir a cota, bússola de letras no placar, 3 vidas,
pontuação, cota com bônus, níveis, pausa e ajuda no
padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** anda, **M** água.
Joystick 1: direções andam, fogo esguicha. A tecla **Q**
é inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `inferno.wav` / `inferno.cas` | `inferno-basic.wav` / `inferno-basic.cas` |
| RG6 fiel (preto sobre branco) | `inferno-mono.wav` / `inferno-mono.cas` | `inferno-mono-basic.wav` / `inferno-mono-basic.cas` |
| SG6 em blocos | `inferno-sg6.wav` / `inferno-sg6.cas` | `inferno-sg6-basic.wav` / `inferno-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| inferno | $31D0 |
| inferno-basic | $33AE |
| inferno-mono | $31FF |
| inferno-mono-basic | $33DD |
| inferno-sg6 | $31F1 |
| inferno-sg6-basic | $33CF |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só o que muda é
redesenhado). Na CG6: interior azul, textos e fumaça
amarelos, chamas e pessoas vermelhas, móveis verdes. Na
SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 94/94, RG6 95/95 (com a checagem
extra de preto sobre branco) e SG6 94/94. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, andar com Z/A, esguicho gastando água, Q
inerte, piloto que resgata por busca de caminho até
cumprir a cota (com vida extra na metade) e sai pela
saída revelada, vitória e bônus, derrota pisando nas
chamas no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 6 e joystick 1 (inclusive o baixo via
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
`src/inferno.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
