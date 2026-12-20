# Space Taxi — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 272 era **"The Shipwrecked
Man and the Sea"** (fábula de Esopo). Nas buscas
não apareceu edição ZX81/TS1000 confirmada desse
título — só a fábula. Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda
não convertido.

**Substituto: Space Taxi**, type-in para o ZX81
publicado na revista *SYNC*, **v2 n5, setembro/
outubro de 1982, p. 77** (o autor não consta no
índice consultado). O corpo da edição foi
conferido: em 2081, o piloto do táxi espacial já
pegou o passageiro, que precisa alcançar a nave
para Zeta Chi LXXXI, com gorjeta grande se chegar
inteiro; o táxi avança sem parar e o piloto sobe
e desce com as teclas 7 e 6 para desviar dos
prédios e do outro trânsito (parado, de tão rápido
que o táxi vai); bater antes do espaçporto mostra
no odômetro quantas quadras foram passadas. Não é
type-in de Spectrum nem de ZX80 (na mesma edição,
House of Horrors é de ZX80 e foi evitado).

O slug `space-taxi` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-shipwrecked-man-and-the-sea/` foi renomeada
para `space-taxi/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

O táxi avança sozinho, quadra a quadra, por uma
cidade 20×10 de prédios que sobem do chão e
trânsito parado, até o espaçporto na última
coluna. Suba e desça com **A/Z** para não bater
nos prédios nem no trânsito, segure **O** para
frear, **P** para acelerar e **M** (ou fogo) para
o turbo. Bater — ou deixar o tempo (**W** do
placar) acabar — custa uma das 3 vidas e a corrida
recomeça. Cada corrida completa vale +100, mais
+1 por quadra do odômetro e +25 por gorjeta
(moeda) apanhada no caminho. Na metade da cota
vem uma vida extra, e cumprir a cota dá bônus de
+300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  sobem a velocidade do táxi e a quantidade de
  trânsito, e cai o tempo de cada corrida.
- **B** no título: cota de 4 ou 6 corridas
  completas (no original, era uma corrida só, com
  o odômetro dizendo até onde se chegou).
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
arena 20×10 em seções com prédios gerados a cada
corrida, cota de corridas com vidas, tempo por
corrida, gorjetas, freio/acelerador/turbo, níveis,
pausa e ajuda, no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O** freia,
**P** acelera, **M** turbo. Joystick 1:
cima/baixo sobe/desce, esquerda freia, direita
acelera, fogo turbo. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-taxi.wav` / `space-taxi.cas` | `space-taxi-basic.wav` / `space-taxi-basic.cas` |
| RG6 fiel (preto sobre branco) | `space-taxi-mono.wav` / `space-taxi-mono.cas` | `space-taxi-mono-basic.wav` / `space-taxi-mono-basic.cas` |
| SG6 em blocos | `space-taxi-sg6.wav` / `space-taxi-sg6.cas` | `space-taxi-sg6-basic.wav` / `space-taxi-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| space-taxi | $2FEE |
| space-taxi-basic | $31CC |
| space-taxi-mono | $300F |
| space-taxi-mono-basic | $31ED |
| space-taxi-sg6 | $300A |
| space-taxi-sg6-basic | $31E8 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a casa
antiga e o táxi novo são desenhados). Na CG6: céu
azul, prédios verdes, trânsito e espaçporto
vermelhos, táxi e gorjetas amarelos, moldura
amarela. Na SG6 cada bloco tem uma cor só, então o
placar e os desenhos são em blocos semigrafados
sobre fundo preto (prédios azuis, trânsito e
espaçporto vermelhos, táxi amarelo, gorjetas
verdes).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 94/94, RG6 95/95
(com a checagem extra de preto sobre branco) e SG6
94/94. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, posição inicial, grade
com prédios/trânsito/gorjetas/espaçporto, Q inerte,
subir e descer com A/Z, freio com O, acelerador
com P, turbo com M, piloto que lê a grade e escolhe
a fileira segura da próxima coluna até cumprir a
cota de 4 corridas (com vida extra na metade),
vitória e bônus, derrota no difícil batendo até
zerar as vidas, pausa com ENTER/R/T, cota 6 e
joystick 1 (inclusive o baixo via Q) completando
uma corrida, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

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
`src/space-taxi.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
