# Battle16 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 256 era **"The Farmer and the Snake"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o fazendeiro aquece a
cobra congelada no peito e é picado mortalmente). Sem edição
confirmada, foi feita a troca declarada por um type-in ZX81
ainda não convertido.

**Substituto: Battle16**, de Dave Carlos, type-in ZX81
publicado em *Home Computing Weekly* nº 7, **19 de abril de
1983, pp. 12-13** (índice de type-ins da revista, com a máquina
ZX81 registrada para o programa).

Na busca também foram descartados candidatos que, no corpo da
edição, são de Spectrum apesar do sumário (por exemplo, em
*Sinclair Programs*: Deer Hunt, Silverman the Sailor, Awari,
Kami e Banana Leap, setembro de 1983; Chip Raid, Thirst e Tank
Battle, maio de 1984; Follower, setembro de 1984) e títulos já
convertidos das edições examinadas.

O slug `battle16` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen — `battle-16`/`battle 16` — e a fonte
revista+edição+página; `battle`, `battleships` e
`desert-tank-battle` são outros jogos, já convertidos). A pasta
reservada `the-farmer-and-the-snake/` foi renomeada para
`battle16/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

Você comanda o tanque azul na base (arena 16×9, fileiras 6 a 8)
e os tanques inimigos vermelhos descem em sua direção. Alinhe e
atire para cima: tanque comum vale 50 pontos e blindado (com
faixa na torre) vale 75. De tempos em tempos desce um caminhão
de suprimento verde: alinhar com ele na sua fileira ou atingi-lo
vale 25 pontos, e se ele passar pela base vale 10. Inimigo que
chega à base ou bate no seu tanque custa uma vida (são 3). Na
metade da cota o avanço acelera, e a cada 4 tanques fica um
pouco mais rápido. Cumprir a cota dá bônus de +300, mais +100
por vida restante.

- **A** no título: nível (fácil/normal/difícil) — avanço mais
  rápido e surgimento mais frequente.
- **B** no título: cota de 8 ou 16 tanques.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: a batalha vira
arena de células com tanque na base atirando para cima, inimigos
descendo em colunas, blindados valendo mais e caminhão de
suprimento alternando com os inimigos; avançar/recuar entre as
fileiras 6-8, o tiro com recarga, a pontuação, a cota com
bônus, vidas, níveis, pausa e ajuda seguem o padrão das
conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** anda para esquerda/direita, **A/Z** avança/
recua de fileira, **M** atira. Joystick 1: esquerda/direita
anda, cima/baixo avança/recua, fogo atira. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `battle16.wav` / `battle16.cas` | `battle16-basic.wav` / `battle16-basic.cas` |
| RG6 fiel (preto sobre branco) | `battle16-mono.wav` / `battle16-mono.cas` | `battle16-mono-basic.wav` / `battle16-mono-basic.cas` |
| SG6 em blocos | `battle16-sg6.wav` / `battle16-sg6.cas` | `battle16-sg6-basic.wav` / `battle16-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| battle16 | $3413 |
| battle16-basic | $35F1 |
| battle16-mono | $343F |
| battle16-mono-basic | $361D |
| battle16-sg6 | $3449 |
| battle16-sg6-basic | $3627 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são redesenhadas).
Na CG6: campo amarelo, tanque e textos azuis, inimigos
vermelhos, suprimento verde. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos semigrafados sobre
fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 91/91, RG6 92/92 (com a checagem extra de
preto sobre branco) e SG6 91/91. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte, andar
O/P, avançar/recuar A/Z, tiro M, avanço dos inimigos, piloto
alinhando com o tanque inimigo mais baixo e atirando até
cumprir a cota (com metade da cota), vitória e bônus, derrota
parado no difícil até zerar as vidas, pausa com ENTER/R/T,
cota 16 e joystick 1 (inclusive o baixo via Q) cumprindo a
cota, além de porta de vídeo, ausência de violação de direção
do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não
renderiza SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem afirmação de
teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/battle16.c`, `tests/smoke_z80.py`, 6 previews e, por build
(6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
