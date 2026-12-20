# Star Battle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 268 era **"The Nightingale
and the Hawk"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula (e a grafia invertida, "The Hawk and
the Nightingale", também é só a fábula). Sem edição
confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Star Battle**, de Michael Jennings,
type-in ZX81 expandido publicado em *Sinclair
Programs*, **novembro/dezembro de 1982, p. 35**. O
corpo da edição foi conferido: duelo de lasers
contra o Ganglion à direita da tela, sobe/desce e
atira, com cinco acertos para implodir no original
— não é type-in de Spectrum (Sky Shoot, da mesma
edição, é de Spectrum e foi descartado) nem de
ZX80.

O slug `star-battle` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte; Ghost Trekker e Spot Swat,
da mesma edição, já foram convertidos). A pasta
reservada `the-nightingale-and-the-hawk/` foi
renomeada para `star-battle/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Sua nave fica à esquerda e o Ganglion, à direita,
numa arena de 8 faixas. Suba e desça com **A/Z**,
recue e avance com **O/P** e atire o laser com
**M** (ou fogo): o tiro viaja pela faixa e só
acerta se o Ganglion ainda estiver nela na chegada.
Ele se move entre as faixas e atira de volta —
desvie do laser dele. Acerto vale +50 e destruir o
Ganglion, +100. Ser atingido ou deixar o relógio
zerar custa uma das 3 vidas (atingido, o duelo
continua com o casco como está; tempo esgotado,
começa duelo novo). Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem Ganglion com casco 3 e 50 segundos;
  normal, casco 5 (os cinco acertos do original) e
  35 segundos; difícil, casco 7, 20 segundos e
  Ganglion mais rápido no movimento e no tiro.
- **B** no título: cota de 4 ou 6 Ganglions.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
arena de 8 faixas com recuo/avanço da nave, laser
que viaja célula a célula e pode errar se o
Ganglion trocar de faixa, Ganglion que se move e
atira de volta, casco por nível, relógio por duelo,
3 vidas, pontuação por acerto e destruição, cota
com bônus, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O/P**
recua/avança, **M** atira. Joystick 1: cima/baixo
sobe/desce, esquerda/direita recua/avança, fogo
atira. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-battle.wav` / `star-battle.cas` | `star-battle-basic.wav` / `star-battle-basic.cas` |
| RG6 fiel (preto sobre branco) | `star-battle-mono.wav` / `star-battle-mono.cas` | `star-battle-mono-basic.wav` / `star-battle-mono-basic.cas` |
| SG6 em blocos | `star-battle-sg6.wav` / `star-battle-sg6.cas` | `star-battle-sg6-basic.wav` / `star-battle-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| star-battle | $2E0A |
| star-battle-basic | $2FE8 |
| star-battle-mono | $2E2F |
| star-battle-mono-basic | $300D |
| star-battle-sg6 | $2E93 |
| star-battle-sg6-basic | $3071 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul com estrelas,
nave e textos amarelos, Ganglion e laser inimigo
vermelhos. Na SG6 cada bloco tem uma cor só, então
o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 101/101, RG6 102/102
(com a checagem extra de preto sobre branco) e SG6
101/101. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, subir/descer com A/Z e
recuar/avançar com O/P, Q inerte, piloto que alinha
a faixa com a do Ganglion, desvia do laser inimigo
e atira até cumprir a cota (com vida extra na
metade), vitória e bônus, derrota no difícil por
tempo esgotado até zerar as vidas, pausa com
ENTER/R/T, cota 6 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

O smoke prova comportamento e desenho em simulação
Z80; não prova carga de fita, som, teclado/joystick
físicos nem temporização em hardware real.
Ressalvas: a SG6 é global (não mistura texto e
blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa
opção. O comportamento é descrito de forma neutra,
sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/star-battle.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
