# Space Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 271 era **"The Shepherd and
the Wolf"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título
— só a fábula. Sem edição confirmada, foi feita a
troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Space Run**, de Philip Moriarty,
type-in ZX81 1K publicado em *Home Computing
Weekly* nº 40, **6 a 12 de dezembro de 1983,
pp. 17–18** (um dos três jogos de 1K da edição).
O corpo da edição foi conferido: guiar a nave pelo
campo de asteroides pegando os alienígenas
(+10 créditos), com o combustível drenando,
depósitos de combustível valendo +20, e o jogo
encerrando ao bater num asteroide ou ficar sem
combustível; com pouco combustível a nave muda de
aspecto — não é type-in de Spectrum nem de ZX80.
Candidatos descartados: Simon (letras) e Pontoon,
da mesma edição, cuja mecânica já está convertida
no conjunto; e, de *Sinclair Programs* de dezembro
de 1983, Duck Shoot e Duck Pond, já convertidos,
e Card Gambit e Carol, que o corpo da edição
mostra serem de Spectrum.

O slug `space-run` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-shepherd-and-the-wolf/` foi renomeada para
`space-run/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

A nave voa pelo campo de asteroides. Mova com
**A/Z** (sobe/desce) e **O/P** (esquerda/direita)
e encoste nos alienígenas verdes para resgatá-los
(+100; resgate duplo vale +50 extra). O coletor,
com **M** (ou fogo), resgata quem estiver dentro
do raio e gasta 2 de combustível. Os depósitos
amarelos repõem +20 de combustível (com teto);
bater num asteroide vermelho ou deixar o tanque
zerar custa uma das 3 vidas e reabastece. O
combustível drena sem parar e, abaixo de 20, o
casco da nave muda de cor. Quanto mais resgates,
mais rápidos os objetos. No placar, **W** é o
combustível. Na metade da cota vem uma vida extra,
e cumprir a cota dá bônus de +300, mais +100 por
vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem objetos lentos, raio do coletor 1,
  tanque de 100 e dreno lento; normal, tanque de
  80; difícil, objetos rápidos, raio 0 (só
  encostando), tanque de 60 e dreno rápido.
- **B** no título: cota de 8 ou 12 resgates.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
grade 12×7 com três objetos descendo e derivando
ao mesmo tempo (alienígena, asteroide e depósito
em ciclo), encostar para resgatar/abastecer/bater,
coletor de raio gastando combustível, pontuação
por resgate, tanque com teto, batida e tanque
vazio custando vida com reabastecimento (no
original o jogo encerrava), cota com bônus,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** sobe/desce a nave, **O/P**
esquerda/direita, **M** aciona o coletor. Joystick
1: cima/baixo/esquerda/direita move a nave, fogo
aciona o coletor. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com
fita principal (gaming/TLOAD) e fita reserva
(BASIC, LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-run.wav` / `space-run.cas` | `space-run-basic.wav` / `space-run-basic.cas` |
| RG6 fiel (preto sobre branco) | `space-run-mono.wav` / `space-run-mono.cas` | `space-run-mono-basic.wav` / `space-run-mono-basic.cas` |
| SG6 em blocos | `space-run-sg6.wav` / `space-run-sg6.cas` | `space-run-sg6-basic.wav` / `space-run-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| space-run | $35E3 |
| space-run-basic | $37C1 |
| space-run-mono | $360C |
| space-run-mono-basic | $37EA |
| space-run-sg6 | $35CF |
| space-run-sg6-basic | $37AD |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que
muda é redesenhado). Na CG6: céu azul estrelado,
alienígenas verdes de olhos vermelhos, nave e
depósitos amarelos, asteroides vermelhos. Na SG6
cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo
preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 102/102, RG6 103/103
(com a checagem extra de preto sobre branco) e SG6
102/102. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, nave com A/Z e O/P, Q
inerte, coletor gastando combustível, piloto que
move a nave até o alienígena mais próximo e
resgata até cumprir a cota de 8 (com vida extra na
metade), vitória e bônus, derrota no difícil com
as vidas zerando, pausa com ENTER/R/T, cota 12 e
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

Pasta completa com 40 itens: `README.md`,
`build.sh`, `src/space-run.c`, `tests/smoke_z80.py`,
6 previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
