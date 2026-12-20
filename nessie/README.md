# Nessie — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 265 era **"The Moon and Her
Mother"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Nessie**, de Russell Wooberry, type-in
ZX81 1K publicado em *Sinclair User*, **dezembro de
1983, p. 101** (corpo da edição conferido: o monstro
do Lago Ness surge atrás de uma de quatro pedras e o
jogador aperta o número certo antes que ele
desapareça).

O slug `nessie` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-moon-and-her-mother/` foi renomeada para
`nessie/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Quatro pedras numeradas de 1 a 4 ficam no lago, em
grade 2×2. A Nessie surge atrás de uma delas por
poucos segundos: mire a pedra certa e fotografe
antes que ela suma. Foto certa vale +100, mais
bônus pelo tempo que sobrar da janela. Fotografar
a pedra errada ou deixar a Nessie sumir conta erro:
3 erros custam uma das 3 vidas. Na metade da cota
vem uma vida extra. Cumprir a cota dá bônus de
+300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — a
  Nessie fica visível por 4, 2,5 ou 1,5 segundos.
- **B** no título: cota de 8 ou 12 fotos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: as
quatro pedras numeradas ficam em grade 2×2 no lago,
com mira móvel que fotografa com M/fogo; no teclado
as teclas 1 a 4 também fotografam direto a pedra
do número, como no original. Erro que custa vida,
relógio da janela, 3 vidas, pontuação, cota com
bônus, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce a mira,
**O/P** esquerda/direita, **M** fotografa e
**1–4** fotografam a pedra do número. Joystick 1:
direções movem a mira, fogo fotografa. A tecla
**Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `nessie.wav` / `nessie.cas` | `nessie-basic.wav` / `nessie-basic.cas` |
| RG6 fiel (preto sobre branco) | `nessie-mono.wav` / `nessie-mono.cas` | `nessie-mono-basic.wav` / `nessie-mono-basic.cas` |
| SG6 em blocos | `nessie-sg6.wav` / `nessie-sg6.cas` | `nessie-sg6-basic.wav` / `nessie-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| nessie | $2A88 |
| nessie-basic | $2C66 |
| nessie-mono | $2AAF |
| nessie-mono-basic | $2C8D |
| nessie-sg6 | $2B7B |
| nessie-sg6-basic | $2D59 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a pedra
que muda é redesenhada). Na CG6: lago azul, pedras
amarelas numeradas, Nessie verde e mira vermelha.
Na SG6 cada bloco tem uma cor só, então o placar e
os desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 89/89, RG6 90/90 (com a
checagem extra de preto sobre branco) e SG6 89/89.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, mira nas quatro direções, Q
inerte, foto direta pelas teclas 1–4, piloto que
mira a pedra da Nessie e fotografa até cumprir a
cota (com vida extra na metade), vitória e bônus,
derrota fotografando a pedra errada no difícil até
zerar as vidas, pausa com ENTER/R/T, cota 12 e
joystick 1 (inclusive o baixo via Q) cumprindo a
cota, além de porta de vídeo, ausência de violação
de direção do AY reg7 e BSS < $4000.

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
`src/nessie.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
