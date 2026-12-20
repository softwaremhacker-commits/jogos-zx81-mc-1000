# Lucky Four Digits — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 272 era **"The Silkworm and
the Spider"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Lucky Four Digits**, type-in para o
ZX81 publicado em *Sinclair Programs*, **março de
1984, p. 62** (sumário na seção ZX-81; listagem nas
pp. 61–62 em BASIC do ZX81). O corpo da edição foi
conferido: o jogador tem uma banca, faz uma aposta,
escolhe um número de quatro dígitos e concorre a
prêmios de primeiro, segundo e terceiro lugares,
*starters* e consolação. O autor não foi
identificado no OCR da edição consultada. Não é
type-in de Spectrum nem de ZX80 (na mesma edição,
os programas de Spectrum vêm listados à parte no
sumário e foram evitados; Apple Jack, da edição de
abril de 1984, já estava convertido e também foi
evitado).

O slug `lucky-four-digits` estava livre no
catálogo, em `repo/` e em todas as `sequencia-*/`
(conferido antes de fixar, incluindo variantes com
e sem hífen, título e fonte). A pasta reservada
`the-silkworm-and-the-spider/` foi renomeada para
`lucky-four-digits/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo. As fichas são fictícias, sem dinheiro real.

## Como jogar

Você começa com uma banca de 100 fichas. Escolha o
seu número de quatro dígitos com **O/P** (muda a
posição; a quinta posição é a aposta) e **A/Z**
(muda o dígito ou a aposta de 5/10/20/50) e aperte
**M** para sortear. Os dígitos do sorteio giram um
a um: aperte **M** para parar cada um, tentando
acertar o seu número na posição. Prêmios por
acertos: 2 pagam 5x a aposta, 3 pagam 25x e 4
pagam 100x; acertar o primeiro dígito junto com
prêmio dá o bônus *starter* de +2x; 1 acerto é a
consolação e devolve a aposta. Prêmio vale +100
pontos mais as fichas ganhas. Se a banca ficar
abaixo da aposta mínima, você perde uma das 3
vidas e a banca é resgatada em 50; sem vidas, a
banca quebra. Na metade da cota vem uma vida
extra, e cumprir a cota dá bônus de +300, mais
+100 por vida restante. Há tempo para apostar (a
barra no pé da tela) e o dígito para sozinho se
demorar.

- **A** no título: nível (fácil/normal/difícil) —
  muda a velocidade com que os dígitos giram.
- **B** no título: cota de 3 ou 5 prêmios.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: os
dígitos do sorteio giram e são parados pelo
jogador um a um (habilidade de tempo em vez de
sorteio puro), tabela de prêmios por acertos na
posição com bônus *starter* e consolação, banca
inicial de 100 fichas, cota de prêmios com vidas e
bônus no padrão das conversões, tempo para apostar,
parada automática do dígito, níveis, pausa e
ajuda.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** escolhe a posição,
**A/Z** muda dígito/aposta, **M** sorteia e para o
dígito. Joystick 1: esquerda/direita escolhe a
posição, cima/baixo muda dígito/aposta, fogo
sorteia e para o dígito. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lucky-four-digits.wav` / `lucky-four-digits.cas` | `lucky-four-digits-basic.wav` / `lucky-four-digits-basic.cas` |
| RG6 fiel (preto sobre branco) | `lucky-four-digits-mono.wav` / `lucky-four-digits-mono.cas` | `lucky-four-digits-mono-basic.wav` / `lucky-four-digits-mono-basic.cas` |
| SG6 em blocos | `lucky-four-digits-sg6.wav` / `lucky-four-digits-sg6.cas` | `lucky-four-digits-sg6-basic.wav` / `lucky-four-digits-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| lucky-four-digits | $2EDD |
| lucky-four-digits-basic | $30BB |
| lucky-four-digits-mono | $2F02 |
| lucky-four-digits-mono-basic | $30E0 |
| lucky-four-digits-sg6 | $3008 |
| lucky-four-digits-sg6-basic | $31E6 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a caixa do
dígito que muda é redesenhada). Na CG6: fundo azul,
seu número amarelo, dígitos parados vermelhos,
dígito girando amarelo, moldura do cursor
vermelha. Na SG6 cada bloco tem uma cor só, então o
placar e os desenhos são em blocos semigrafados
sobre fundo preto (seu número amarelo, parados
vermelhos).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 93/93, RG6 94/94
(com a checagem extra de preto sobre branco) e SG6
93/93. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, banca/aposta/número
iniciais, Q inerte, cursor e dígitos com P/A/Z/O,
sorteio com débito da aposta, piloto que lê o
dígito girando e para cada um no alvo até cumprir
a cota de 3 prêmios (com vida extra na metade),
vitória e bônus, derrota no difícil parando os
dígitos errados com aposta de 50 até a banca
quebrar e zerar as vidas, pausa com ENTER/R/T,
cota 5 e joystick 1 (inclusive o baixo via Q)
vencendo uma rodada, além de porta de vídeo,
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
`src/lucky-four-digits.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
