# Pig Latin Generator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 270 era **"The Pig and the
Sheep"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Pig Latin Generator**, type-in ZX81 1K
publicado em *ZX Computing*, **agosto/setembro de
1982, p. 51**. O sumário grafa "Pig Latin" e o corpo
da edição foi conferido: programa de 1K para o ZX81
que ensina o ZX81 a falar Pig Latin, convertendo o
texto em inglês palavra por palavra — não é type-in
de Spectrum nem de ZX80. O autor não foi identificado
com segurança no OCR da edição.

O slug `pig-latin-generator` estava livre no
catálogo, em `repo/` e em todas as `sequencia-*/`
(conferido antes de fixar, incluindo variantes com e
sem hífen, título e fonte). A pasta reservada
`the-pig-and-the-sheep/` foi renomeada para
`pig-latin-generator/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Uma palavra em inglês aparece no topo e quatro
cartões mostram opções em Pig Latin. Mova o cursor
com **O/P/A/Z** e confirme com **M** (ou fogo) o
cartão certo: o grupo inicial de consoantes vai
para o fim da palavra seguido de **AY** (PIG vira
IGPAY; SHEEP vira EEPSHAY) e palavra que começa
com vogal ganha **WAY** (EGG vira EGGWAY). Acerto
vale +100 mais o tempo restante; cartão errado ou
relógio zerado custa uma das 3 vidas e mostra a
forma certa. Na metade da cota vem uma vida extra,
e cumprir a cota dá bônus de +300, mais +100 por
vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem palavras de uma consoante inicial e
  40 s; normal, grupos de consoantes e vogais
  iniciais e 30 s; difícil, grupos longos e 20 s.
- **B** no título: cota de 8 ou 12 acertos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: em
vez de digitar as palavras para o gerador
converter, o jogo vira prova de cartões com
palavra sorteada de lista própria, opções erradas
geradas por regras vizinhas (AY sem mover o grupo,
grupo movido sem AY, AY no meio), relógio, 3
vidas, pontuação, cota com bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P/A/Z** move o cursor, **M**
confirma. Joystick 1: direções movem o cursor, fogo
confirma. A tecla **Q** é inerte no teclado, pois é
o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pig-latin-generator.wav` / `pig-latin-generator.cas` | `pig-latin-generator-basic.wav` / `pig-latin-generator-basic.cas` |
| RG6 fiel (preto sobre branco) | `pig-latin-generator-mono.wav` / `pig-latin-generator-mono.cas` | `pig-latin-generator-mono-basic.wav` / `pig-latin-generator-mono-basic.cas` |
| SG6 em blocos | `pig-latin-generator-sg6.wav` / `pig-latin-generator-sg6.cas` | `pig-latin-generator-sg6-basic.wav` / `pig-latin-generator-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| pig-latin-generator | $2DD8 |
| pig-latin-generator-basic | $2FB6 |
| pig-latin-generator-mono | $2E06 |
| pig-latin-generator-mono-basic | $2FE4 |
| pig-latin-generator-sg6 | $2E92 |
| pig-latin-generator-sg6-basic | $3070 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: campo verde, textos
amarelos, destaques vermelhos. Na SG6 cada bloco
tem uma cor só, então o placar e os desenhos são em
blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 118/118, RG6 119/119
(com a checagem extra de preto sobre branco) e SG6
118/118. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, cursor com O/P/A/Z, Q
inerte, conferência da palavra e do cartão certo
pela regra do Pig Latin nos três níveis, piloto
acertando até a cota de 8 (com vida extra na
metade), vitória e bônus, tempo esgotado e erros
no difícil até zerar as vidas, pausa com ENTER/R/T,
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
`src/pig-latin-generator.c`, `tests/smoke_z80.py`,
6 previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
