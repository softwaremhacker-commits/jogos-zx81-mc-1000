# Solomon's Mines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 255 era **"The Birds, the Beasts and the
Bat"** (fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula e um jogo de
cartas moderno. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Solomon's Mines**, de **Stuart Green**, type-in
para o **ZX81 16K** publicado em *Sinclair Programs*, **março de
1985** (página não localizada no texto digitalizado consultado).
A descrição pública do programa diz, em resumo: cavando no
quintal, você cai numa antiga galeria de mina desativada, com
sacos de ouro espalhados pelos níveis; as teclas de cursor 5 a 8
movem pelos níveis para apanhar o ouro; é preciso coletar ouro
suficiente para passar à tela seguinte antes que o ar da tela
acabe; e cair de um nível mata e encerra o jogo.

Candidatos descartados por serem do Spectrum no corpo da edição,
apesar do sumário: Card Gambit e Carol (*Sinclair Programs*,
dezembro de 1983), Thirst e Tank Battle (maio de 1984), Hunt
Saboteurs, Safari e Ladder Attack (julho de 1984) e Blocked e
Cockpit (setembro de 1984).

O slug `solomons-mines` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte; `miner`, `manic-miner` e
`mines-of-saturn` são outros jogos). A pasta reservada
`the-birds-the-beasts-and-the-bat/` foi renomeada para
`solomons-mines/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você caiu na mina velha: quatro níveis de plataformas de pedra,
com buracos e escadas ligando um nível ao outro, e 6 sacos de
ouro espalhados pela tela. Apanhe **4 sacos** para abrir a porta
do topo e passar à tela seguinte — mas o **ar drena sem parar**
(o último número do placar) e, se acabar, você perde uma vida
(são 3) e a tela recomeça. Cair por um buraco é seguro se a
queda for curta; **queda de 3 casas ou mais** (buracos alinhados
em telas mais fundas) custa uma vida. Saco vale 50 pontos; tela
feita vale 100 mais 2 por segundo de ar restante. Na metade da
cota o ar drena o dobro. Cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — ar inicial de
  60, 45 ou 30 segundos por tela.
- **B** no título: cota de 12 ou 20 sacos de ouro.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: a mina vira 4
níveis com plataformas, buracos e escadas; os cursores 5–8 viram
O/P para andar e A/Z para subir e descer a escada, com M/fogo
pulando uma casa na direção encarada (para cruzar buraco); o
"ouro suficiente" vira 4 de 6 sacos abrindo a porta do topo; a
queda fatal do original, que encerrava o jogo, custa uma vida
quando é de 3 casas ou mais; e cota com bônus, vidas, níveis,
pausa e ajuda seguem o padrão das conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** anda, **A/Z** sobe e desce a escada, **M** pula.
Joystick 1: esquerda/direita anda, cima/baixo sobe e desce a
escada, fogo pula. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `solomons-mines.wav` / `solomons-mines.cas` | `solomons-mines-basic.wav` / `solomons-mines-basic.cas` |
| RG6 fiel (preto sobre branco) | `solomons-mines-mono.wav` / `solomons-mines-mono.cas` | `solomons-mines-mono-basic.wav` / `solomons-mines-mono-basic.cas` |
| SG6 em blocos | `solomons-mines-sg6.wav` / `solomons-mines-sg6.cas` | `solomons-mines-sg6-basic.wav` / `solomons-mines-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| solomons-mines | $3298 |
| solomons-mines-basic | $3476 |
| solomons-mines-mono | $32BE |
| solomons-mines-mono-basic | $349C |
| solomons-mines-sg6 | $32A2 |
| solomons-mines-sg6-basic | $3480 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito a cada varredura e desenho
incremental (só as células que mudam são redesenhadas). Na CG6:
fundo azul, ouro e textos amarelos, plataformas vermelhas,
escadas e mineiro verdes. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 88/88, RG6 89/89 (com a checagem extra de preto
sobre branco) e SG6 88/88. O roteiro cobre título, A nível, B
cota, H ajuda, início no teclado, Q inerte, andar O/P, pulo M,
piloto navegando a mina por caminho mais curto (escadas,
buracos, porta com 4 sacos) até cumprir a cota, com metade da
cota e telas feitas, vitória e bônus, derrota parado no difícil
até o ar zerar as vidas, pausa com ENTER/R/T, cota 20 e joystick
1 (inclusive o baixo via Q) cumprindo a cota, além de porta de
vídeo, ausência de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para hardware
real pode ser preciso recompilar sem essa opção. O comportamento
é descrito de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/solomons-mines.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
