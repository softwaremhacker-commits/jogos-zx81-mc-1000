# Sewer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 266 era **"The Mouse and
the Bull"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Sewer**, de Dominic Stocqueler,
type-in ZX81 publicado em *Home Computing Weekly*
nº 2, **15 de março de 1983, p. 28**. O índice de
type-ins da revista foi conferido: a máquina do
programa é ZX81 — não é type-in de Spectrum nem
de ZX80.

O slug `sewer` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte; é distinto de Sewer Rat,
de *Sinclair Programs*, janeiro/fevereiro de
1983, p. 18, já convertido, e os candidatos
Armada/Armida e Weather Predictor foram
descartados por já convertidos). A pasta reservada
`the-mouse-and-the-bull/` foi renomeada para
`sewer/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o encanador numa galeria de esgoto de 16×9
casas, com paredes de lodo e passagens alternadas.
Encoste numa válvula para fechá-la (+100). Com
**M** (ou fogo) você usa a chave inglesa nas casas
vizinhas, quebrando lodo e drenando enxurrada
(+25 cada), mas a carga é limitada — cada válvula
repõe uma carga. As enxurradas se espalham pela
galeria com o tempo (com teto por nível) e pisar
numa custa uma das 3 vidas. A escada de saída fica
sob a lama no canto superior direito e só se revela
quando a cota de válvulas é cumprida; a bússola no
placar (N/S/E/O) aponta para ela. Chegar à escada
com a cota cumprida vence, com bônus de +300, mais
+100 por vida restante. Na metade da cota vem uma
vida extra.

- **A** no título: nível (fácil/normal/difícil) —
  muda a velocidade com que as enxurradas se
  espalham, o teto delas e o número inicial
  (3/5/7).
- **B** no título: cota de 8 ou 12 válvulas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
galeria desenhada na tela com paredes de lodo,
válvulas a fechar ao encostar, enxurradas que se
espalham casa a casa com o tempo, chave inglesa
com M/fogo quebrando lodo e drenando enxurrada
vizinha com carga limitada reposta na válvula,
escada sob a lama revelada ao cumprir a cota,
bússola de letras no placar, 3 vidas, pontuação,
cota com bônus, níveis, pausa e ajuda no padrão
das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** anda, **M** chave
inglesa. Joystick 1: direções andam, fogo usa a
chave. A tecla **Q** é inerte no teclado, pois é o
"baixo" do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sewer.wav` / `sewer.cas` | `sewer-basic.wav` / `sewer-basic.cas` |
| RG6 fiel (preto sobre branco) | `sewer-mono.wav` / `sewer-mono.cas` | `sewer-mono-basic.wav` / `sewer-mono-basic.cas` |
| SG6 em blocos | `sewer-sg6.wav` / `sewer-sg6.cas` | `sewer-sg6-basic.wav` / `sewer-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| sewer | $32E0 |
| sewer-basic | $34BE |
| sewer-mono | $330B |
| sewer-mono-basic | $34E9 |
| sewer-sg6 | $32D7 |
| sewer-sg6-basic | $34B5 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: galeria azul, textos e
válvulas amarelos, enxurradas e encanador
vermelhos, lodo verde. Na SG6 cada bloco tem uma
cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 94/94, RG6 95/95 (com a
checagem extra de preto sobre branco) e SG6 94/94.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, andar com Z/A, chave gastando
carga, Q inerte, piloto que fecha as válvulas por
busca de caminho (drenando enxurrada quando o
caminho fecha) até cumprir a cota (com vida extra
na metade) e sai pela escada revelada, vitória e
bônus, derrota pisando nas enxurradas no difícil
até zerar as vidas, pausa com ENTER/R/T, cota 12 e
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
`src/sewer.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
