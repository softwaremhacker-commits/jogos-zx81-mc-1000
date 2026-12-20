# Hyperdrive — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 269 era **"The Old Woman
and the Doctor"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Hyperdrive**, de Terry Dean, type-in
ZX81 1K publicado em *Home Computing Weekly* nº 47,
**31 de janeiro a 6 de fevereiro de 1984, pp.
42–43**. O corpo da edição foi conferido: jogo
espacial para o ZX81 sem expansão, em que se guia a
nave para cima e para baixo para negociar o Star
Gate com precisão, em cinco tentativas — não é
type-in de Spectrum nem de ZX80. Candidatos
descartados pelo corpo da edição: Brick Bucket e
Save the Dam (*Sinclair User*, janeiro de 1983)
são de Spectrum 16K, apesar de constarem de listas
mistas ZX80/81.

O slug `hyperdrive` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-old-woman-and-the-doctor/` foi renomeada para
`hyperdrive/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Sua nave fica à esquerda e o portal vem da direita:
uma barreira com uma abertura numa das 8 faixas.
Suba e desça com **A/Z** para alinhar a nave com a
abertura, recue e avance com **O/P** e ligue o
turbo com **M** (ou fogo) — o portal chega mais
rápido e a travessia vale +50 extra. Atravessar
pela abertura vale +100; bater na barreira custa
uma das 3 vidas. No placar, **D** é a distância do
portal. Na metade da cota vem uma vida extra, e
cumprir a cota dá bônus de +300, mais +100 por vida
restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem abertura de 3 faixas e portal lento;
  normal, abertura de 2; difícil, abertura de 1
  faixa e portal rápido.
- **B** no título: cota de 8 ou 12 portais.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
barreira de portal que avança célula a célula com
abertura sorteada, recuo/avanço da nave, turbo com
bônus, 3 vidas, pontuação por travessia, cota com
bônus, níveis, pausa e ajuda no padrão das
conversões (o original tinha cinco tentativas e
placar de fugas/erros).

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O/P**
recua/avança, **M** turbo. Joystick 1: cima/baixo
sobe/desce, esquerda/direita recua/avança, fogo
turbo. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hyperdrive.wav` / `hyperdrive.cas` | `hyperdrive-basic.wav` / `hyperdrive-basic.cas` |
| RG6 fiel (preto sobre branco) | `hyperdrive-mono.wav` / `hyperdrive-mono.cas` | `hyperdrive-mono-basic.wav` / `hyperdrive-mono-basic.cas` |
| SG6 em blocos | `hyperdrive-sg6.wav` / `hyperdrive-sg6.cas` | `hyperdrive-sg6-basic.wav` / `hyperdrive-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| hyperdrive | $2B8F |
| hyperdrive-basic | $2D6D |
| hyperdrive-mono | $2BB4 |
| hyperdrive-mono-basic | $2D92 |
| hyperdrive-sg6 | $2C5E |
| hyperdrive-sg6-basic | $2E3C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul com estrelas,
nave e textos amarelos, barreira do portal
vermelha. Na SG6 cada bloco tem uma cor só, então
o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 109/109, RG6 110/110
(com a checagem extra de preto sobre branco) e SG6
109/109. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, subir/descer com A/Z e
recuar/avançar com O/P, Q inerte, piloto que alinha
a faixa com a abertura, liga o turbo e atravessa
até cumprir a cota de 8 (com vida extra na metade),
vitória e bônus, derrota no difícil batendo no
portal até zerar as vidas, pausa com ENTER/R/T,
cota 12 e joystick 1 (inclusive o baixo via Q)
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
`src/hyperdrive.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
