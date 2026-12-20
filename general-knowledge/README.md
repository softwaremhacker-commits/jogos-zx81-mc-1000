# General Knowledge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 267 era **"The Mule and
the Bridle"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: General Knowledge**, de Ray Elder,
type-in ZX81 publicado em *Home Computing Weekly*
nº 19, **12 de julho de 1983, p. 36**. O índice de
type-ins da revista foi conferido: a máquina do
programa é ZX81 e Spectrum — é type-in dual, não
só de Spectrum, e não é de ZX80.

O slug `general-knowledge` estava livre no
catálogo, em `repo/` e em todas as `sequencia-*/`
(conferido antes de fixar, incluindo variantes com
e sem hífen, título e fonte). O candidato Cypher
(*Home Computing Weekly* nº 11, pp. 27-28) foi
descartado porque uma pasta `cypher/` de outro
conversor surgiu na sequência 267. A pasta
reservada `the-mule-and-the-bridle/` foi renomeada
para `general-knowledge/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo. Perguntas e respostas
são próprias, em pt-BR.

## Como jogar

Quiz de conhecimentos gerais numa biblioteca de
16×9 casas, com estantes e passagens alternadas. A
pergunta aparece no rodapé (capital da França,
planeta vermelho, maior oceano etc.) e os cartões
espalhados trazem letras: pise no cartão com a
**inicial da resposta certa** para acertar (+100) e
a próxima pergunta entra. Pisar em cartão errado
custa 25 pontos. Com **M** (ou fogo) você usa a
borracha nas casas vizinhas, apagando tinta e
estante (+25 cada), mas a carga é limitada — cada
acerto repõe uma carga. As manchas de tinta se
espalham pela biblioteca com o tempo (com teto por
nível) e pisar numa custa uma das 3 vidas. A porta
de saída fica sob o papel no canto superior direito
e só se revela quando a cota de respostas é
cumprida; a bússola no placar (N/S/E/O) aponta para
ela. Chegar à porta com a cota cumprida vence, com
bônus de +300, mais +100 por vida restante. Na
metade da cota vem uma vida extra.

- **A** no título: nível (fácil/normal/difícil) —
  muda a velocidade com que a tinta se espalha, o
  teto dela e o número inicial (3/5/7).
- **B** no título: cota de 8 ou 12 respostas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
quiz virado em biblioteca desenhada na tela com
estantes, pergunta no rodapé e cartões com letras
a pisar pela inicial da resposta, cartão errado
custando pontos, manchas de tinta que se espalham
casa a casa com o tempo, borracha com M/fogo
apagando tinta e estante vizinhas com carga
limitada reposta no acerto, porta sob o papel
revelada ao cumprir a cota, bússola de letras no
placar, 3 vidas, pontuação, cota com bônus, níveis,
pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** anda, **M** borracha.
Joystick 1: direções andam, fogo usa a borracha. A
tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `general-knowledge.wav` / `general-knowledge.cas` | `general-knowledge-basic.wav` / `general-knowledge-basic.cas` |
| RG6 fiel (preto sobre branco) | `general-knowledge-mono.wav` / `general-knowledge-mono.cas` | `general-knowledge-mono-basic.wav` / `general-knowledge-mono-basic.cas` |
| SG6 em blocos | `general-knowledge-sg6.wav` / `general-knowledge-sg6.cas` | `general-knowledge-sg6-basic.wav` / `general-knowledge-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| general-knowledge | $362E |
| general-knowledge-basic | $380C |
| general-knowledge-mono | $3659 |
| general-knowledge-mono-basic | $3837 |
| general-knowledge-sg6 | $3644 |
| general-knowledge-sg6-basic | $3822 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: biblioteca azul, textos
amarelos, cartões e tinta vermelhos, estantes
verdes. Na SG6 cada bloco tem uma cor só, então o
placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 94/94, RG6 95/95 (com a
checagem extra de preto sobre branco) e SG6 94/94.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, andar com Z/A, borracha gastando
carga, Q inerte, piloto que acerta os cartões pela
inicial certa por busca de caminho (apagando tinta
quando o caminho fecha) até cumprir a cota (com
vida extra na metade) e sai pela porta revelada,
vitória e bônus, derrota pisando na tinta no
difícil até zerar as vidas, pausa com ENTER/R/T,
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
`src/general-knowledge.c`, `tests/smoke_z80.py`, 6
previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
