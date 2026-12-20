# Binomial Distribution — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 271 era **"The Rivers and
the Sea"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Binomial Distribution**, de P. R.
Scott, type-in ZX81 16K publicado em *Sinclair
Programs*, **novembro/dezembro de 1982, p. 19**.
O corpo da edição foi conferido: a bolinha cai por
uma matriz triangular de pinos, rebate para a
esquerda ou para a direita ao acaso a cada pino e a
posição final é registrada, formando a distribuição
binomial — não é type-in de Spectrum nem de ZX80.
Candidatos da mesma revista descartados: Spotswat
(p. 28, já convertido como Spot Swat), Ghosttrekker
(p. 26, já convertido como Ghost Trekker) e
Clockman (p. 18, é de Spectrum, conforme o corpo da
edição).

O slug `binomial-distribution` estava livre no
catálogo, em `repo/` e em todas as `sequencia-*/`
(conferido antes de fixar, incluindo variantes com
e sem hífen, título e fonte). A pasta reservada
`the-rivers-and-the-sea/` foi renomeada para
`binomial-distribution/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

A bolinha cai pela tábua de pinos (8 fileiras),
desviando para a esquerda ou para a direita ao
acaso a cada pino, rumo a um dos 9 compartimentos.
Mova o copo com **O/P** e apanhe a bolinha no
compartimento certo (+100); cada queda enche o
histograma do compartimento onde ela pousou. Se
cair fora do copo, custa uma das 3 vidas. **M** (ou
fogo) solta a bolinha e, com ela caindo, sopra
desviando-a um passo para o lado do copo — os
sopros são contados (no placar, **S** é o estoque).
Na metade da cota vem uma vida extra, e cumprir a
cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem queda lenta, raio do copo 1 (apanha
  também no compartimento vizinho) e mais sopros;
  normal, queda média e raio 1; difícil, queda
  rápida, raio 0 (só o compartimento exato) e menos
  sopros.
- **B** no título: cota de 12 ou 20 bolinhas
  apanhadas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o
type-in era uma demonstração passiva da
distribuição; aqui entraram o copo móvel entre 9
compartimentos, soltar e soprar a bolinha com
sopros contados, apanhar valendo pontos, cair fora
custando vida, histograma desenhado nos
compartimentos, cota com bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move o copo, **M** solta
e sopra. Joystick 1: esquerda/direita move o copo,
fogo solta e sopra. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `binomial.wav` / `binomial.cas` | `binomial-basic.wav` / `binomial-basic.cas` |
| RG6 fiel (preto sobre branco) | `binomial-mono.wav` / `binomial-mono.cas` | `binomial-mono-basic.wav` / `binomial-mono-basic.cas` |
| SG6 em blocos | `binomial-sg6.wav` / `binomial-sg6.cas` | `binomial-sg6-basic.wav` / `binomial-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| binomial | $2DBF |
| binomial-basic | $2F9D |
| binomial-mono | $2DE4 |
| binomial-mono-basic | $2FC2 |
| binomial-sg6 | $2EB5 |
| binomial-sg6-basic | $3093 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, pinos e copo
amarelos, bolinha vermelha, histograma verde. Na
SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 103/103, RG6 104/104
(com a checagem extra de preto sobre branco) e SG6
103/103. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, copo com O/P, Q inerte,
soltar a bolinha, soprar gastando sopro, piloto que
acompanha a bolinha com o copo até cumprir a cota
de 12 (com vida extra na metade), vitória e bônus,
derrota no difícil com as bolinhas caindo fora do
copo no canto zerando as vidas, pausa com ENTER/R/T,
cota 20 e joystick 1 (inclusive o baixo via Q)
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
`src/binomial.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
