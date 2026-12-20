# Ghost Guzzler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 254 era **"The Wolf and the Shepherds"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o lobo vê os pastores
comendo carneiro e pergunta o alarido que fariam se fosse ele).
Sem edição confirmada, foi feita a troca declarada por um type-in
ZX81 ainda não convertido.

**Substituto: Ghost Guzzler**, type-in ZX81 publicado em
*Creepy Computer Games* (Usborne, **1983**; página não localizada;
o livro traz listagens para o ZX81 entre outras máquinas). A
descrição pública do programa diz, em resumo: os fantasmas estão
soltos e números avançam pela tela, cada um uma aparição tentando
invadir o computador; a defesa é a máquina devoradora, que só
devora o número quando o ajuste dela confere com o do fantasma;
uma tecla ativa a máquina, outra sobe o ajuste de 0 a 9 (voltando
a 0), e fantasma que passa rouba uma vida.

Candidato descartado por ser do Spectrum no corpo da edição,
apesar do sumário: Sheep Dog (*Sinclair Programs*, janeiro de
1984, p. 8, escrito para o Spectrum 16K).

O slug `ghost-guzzler` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte; `maze-guzzler` é outro
jogo). A pasta reservada `the-wolf-and-the-shepherds/` foi
renomeada para `ghost-guzzler/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Fantasmas-número (0 a 9) avançam por três pistas, da esquerda
para o micro na direita da tela. A máquina devoradora fica junto
ao micro, numa das pistas, mostrando o número ajustado. Iguale
pista e número ao fantasma e devore-o antes que ele chegue ao
micro: fantasma que invade custa uma vida (são 3). Devorar vale
50 pontos mais 5 por casa que o fantasma já avançou — esperar
paga mais, mas arrisca a invasão. Disparar com número errado ou
em pista sem fantasma emperra a máquina por instantes e tira 10
pontos. Na metade da cota os fantasmas aceleram, e a cada
fantasma devorado ficam um pouco mais rápidos. Cumprir a cota dá
bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — fantasmas mais
  rápidos, surgindo com mais frequência e até 3 ao mesmo tempo
  (2 no fácil).
- **B** no título: cota de 12 ou 20 fantasmas devorados.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: a pista única vira
três pistas com troca de pista da máquina; o ajuste que só subia
vira O/P para descer/subir o número (com volta de 9 para 0); o
emperro por disparo errado, a pontuação por distância, a cota
com bônus, vidas, níveis, pausa e ajuda seguem o padrão das
conversões. Na SG6 o dígito do fantasma e da máquina é desenhado
com o glifo inteiro 3×5 em blocos, porque o glifo de bloco 3×3
borraria os números — é a mecânica central e precisa ser legível
nas três versões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** desce/sobe o número, **A/Z** troca a pista,
**M** devora. Joystick 1: esquerda/direita ajusta o número,
cima/baixo troca a pista, fogo devora. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ghost-guzzler.wav` / `ghost-guzzler.cas` | `ghost-guzzler-basic.wav` / `ghost-guzzler-basic.cas` |
| RG6 fiel (preto sobre branco) | `ghost-guzzler-mono.wav` / `ghost-guzzler-mono.cas` | `ghost-guzzler-mono-basic.wav` / `ghost-guzzler-mono-basic.cas` |
| SG6 em blocos | `ghost-guzzler-sg6.wav` / `ghost-guzzler-sg6.cas` | `ghost-guzzler-sg6-basic.wav` / `ghost-guzzler-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| ghost-guzzler | $308A |
| ghost-guzzler-basic | $3268 |
| ghost-guzzler-mono | $30B2 |
| ghost-guzzler-mono-basic | $3290 |
| ghost-guzzler-sg6 | $314A |
| ghost-guzzler-sg6-basic | $3328 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito a cada varredura e desenho
incremental (só as células que mudam são redesenhadas). Na CG6:
fundo azul, máquina e textos amarelos, fantasmas vermelhos com o
número em verde, trilhos e micro verdes. Na SG6 cada bloco tem
uma cor só, então o placar e os desenhos são em blocos
semigrafados, com o fantasma como dígito vermelho e a máquina
como dígito amarelo.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 91/91, RG6 92/92 (com a checagem extra de preto
sobre branco) e SG6 91/91. O roteiro cobre título, A nível, B
cota, H ajuda, início no teclado, Q inerte, ajuste do número
O/P, troca de pista A/Z, disparo M, fantasma avançando, piloto
igualando pista e número até cumprir a cota (com metade da cota),
vitória e bônus, derrota parado no difícil até zerar as vidas,
pausa com ENTER/R/T, cota 20 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para hardware
real pode ser preciso recompilar sem essa opção. O comportamento
é descrito de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/ghost-guzzler.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
