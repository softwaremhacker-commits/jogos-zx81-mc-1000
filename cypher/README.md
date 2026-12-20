# Cypher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 267 era **"The Mouse and
the Weasel"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Cypher**, de Ray Elder, type-in ZX81
publicado em *Home Computing Weekly* nº 11, **17 de
maio de 1983, pp. 27–28**. O índice de type-ins da
revista foi conferido: a máquina do programa é
ZX81 (listado como ZX81 e Spectrum, com corpo para
ZX81; o sumário da edição anuncia "Can you crack
the code?") — não é type-in só de Spectrum nem de
ZX80.

O slug `cypher` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título, grafia `cipher` e fonte; Simon Says
e Sequences, da mesma revista, foram descartados
porque Simon e Sequence já foram convertidos). A
pasta reservada `the-mouse-and-the-weasel/` foi
renomeada para `cypher/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Uma palavra em português aparece cifrada por um
deslocamento de César secreto, de 1 a 25. Gire a
chave com **O/P** (de 1 em 1) ou **A/Z** (salto de
5): a tentativa decodificada e o alfabeto girado,
em duas metades, mudam ao vivo na tela. Quando a
palavra fizer sentido, confirme com **M** (ou
fogo). Acerto vale +100 mais o tempo restante em
segundos. Confirmar a chave errada custa uma das
3 vidas e mantém a mensagem; deixar o relógio
zerar também custa uma vida e troca a mensagem.
Na metade da cota vem uma vida extra, e cumprir a
cota dá bônus de +300, mais +100 por vida
restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem palavras de 5 letras, 50 segundos e
  pista da primeira letra; normal, 6 letras e 30
  segundos; difícil, 7 letras e 15 segundos, sem
  pista.
- **B** no título: cota de 4 ou 6 palavras.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
palavras em pt-BR sem acentos sorteadas de listas
próprias por nível, cifra de César com chave
secreta de 1 a 25, giro da chave com tentativa e
alfabeto girado ao vivo, confirmação com M/fogo,
erro e tempo esgotado custando vida, pista da
primeira letra no fácil, 3 vidas, pontuação com
bônus de tempo, cota com bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** gira a chave de 1 em 1,
**A/Z** salta 5, **M** confirma. Joystick 1:
esquerda/direita gira, cima/baixo salta 5, fogo
confirma. A tecla **Q** é inerte no teclado, pois é
o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cypher.wav` / `cypher.cas` | `cypher-basic.wav` / `cypher-basic.cas` |
| RG6 fiel (preto sobre branco) | `cypher-mono.wav` / `cypher-mono.cas` | `cypher-mono-basic.wav` / `cypher-mono-basic.cas` |
| SG6 em blocos | `cypher-sg6.wav` / `cypher-sg6.cas` | `cypher-sg6-basic.wav` / `cypher-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| cypher | $2B3D |
| cypher-basic | $2D1B |
| cypher-mono | $2B62 |
| cypher-mono-basic | $2D40 |
| cypher-sg6 | $2C6B |
| cypher-sg6-basic | $2E49 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, textos e
tentativa amarelos, cifra e alfabeto girado
vermelhos. Na SG6 cada bloco tem uma cor só, então
o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 102/102, RG6 103/103
(com a checagem extra de preto sobre branco) e SG6
102/102. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, girar a chave com P/O e
saltar com A/Z, Q inerte, piloto que gira até a
chave secreta e confirma até cumprir a cota (com
vida extra na metade), vitória e bônus, derrota no
difícil por tempo esgotado e por confirmações
erradas até zerar as vidas, pausa com ENTER/R/T,
cota 6 e joystick 1 (inclusive o baixo via Q)
cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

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
`src/cypher.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
