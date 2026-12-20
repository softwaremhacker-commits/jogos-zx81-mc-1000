# Lace Maker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 264 era **"The Man Bitten by
a Dog"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Lace Maker**, de Brown, de
Charlesworth, type-in ZX81 16K publicado em
*Sinclair Programs*, **julho de 1983, p. 12** (corpo
da edição conferido: seção ZX-81). Na descrição
pública, o programa gera padrões para gráficos de
renda punch-lace, Fair Isle e crochê filet em
máquinas de tricô domésticas, pedindo a repetição
do padrão (4 a 16 pontos) e o número de fileiras
(4 a 20), com o desenho espelhado.

O slug `lace-maker` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-man-bitten-by-a-dog/` foi renomeada para
`lace-maker/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

À esquerda fica o gráfico simétrico sorteado; à
direita, a sua renda em branco. Mova a agulha e
fure ou feche cada ponto com **M** (ou fogo) até a
renda ficar igual ao gráfico. Ponto errado conta
erro: 3 erros rasgam a renda e custam uma das 3
vidas, assim como deixar o relógio acabar. Renda
igual vale +100, mais bônus pelo tempo que sobrar.
Na metade da cota vem uma vida extra. Cumprir a
cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — o
  gráfico tem 6×4, 8×5 ou 8×6 pontos e o relógio
  dá 60, 45 ou 35 segundos por renda.
- **B** no título: cota de 3 ou 5 rendas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o
gerador de padrões vira jogo de copiar o gráfico
simétrico na renda ao lado, com agulha móvel,
ponto que fura e fecha, erro que rasga, relógio,
3 vidas, pontuação, cota com bônus, níveis, pausa
e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce, **O/P**
esquerda/direita, **M** fura o ponto. Joystick 1:
direções movem a agulha, fogo fura. A tecla **Q** é
inerte no teclado, pois é o "baixo" do joystick 1.
Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lace-maker.wav` / `lace-maker.cas` | `lace-maker-basic.wav` / `lace-maker-basic.cas` |
| RG6 fiel (preto sobre branco) | `lace-maker-mono.wav` / `lace-maker-mono.cas` | `lace-maker-mono-basic.wav` / `lace-maker-mono-basic.cas` |
| SG6 em blocos | `lace-maker-sg6.wav` / `lace-maker-sg6.cas` | `lace-maker-sg6-basic.wav` / `lace-maker-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| lace-maker | $2C97 |
| lace-maker-basic | $2E75 |
| lace-maker-mono | $2CBC |
| lace-maker-mono-basic | $2E9A |
| lace-maker-sg6 | $2D5E |
| lace-maker-sg6-basic | $2F3C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a célula
que muda é redesenhada). Na CG6: fundo azul, pontos
amarelos de centro vermelho, furos verdes e agulha
vermelha. Na SG6 cada bloco tem uma cor só, então
o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 92/92, RG6 93/93 (com a
checagem extra de preto sobre branco) e SG6 92/92.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, agulha nas quatro direções, Q
inerte, piloto que copia o gráfico ponto a ponto
até cumprir a cota (com vida extra na metade),
vitória e bônus, derrota rasgando a renda com 3
erros no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 5 e joystick 1 (inclusive o baixo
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
`src/lace-maker.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
