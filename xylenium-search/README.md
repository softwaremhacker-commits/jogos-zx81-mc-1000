# Xylenium Search — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 271 era **"The Reed and
the Olive Tree"** (fábula de Esopo). Nas buscas
não apareceu edição ZX81/TS1000 confirmada
desse título — só a fábula. Sem edição
confirmada, foi feita a troca declarada por um
clássico ZX81 ainda não convertido.

**Substituto: Xylenium Search**, de Nick
Wilson, type-in ZX81 16K em *ZX Computing*,
agosto/setembro de 1982, p. 18 (sumário p. 4;
corpo pp. 18–21): você desce às cavernas do
planeta Ganeymede II para coletar cristais de
xylenium — um milhão de libras por cristal
trazido de volta à Terra. O planeta é um
labirinto subterrâneo de 400 salas; durante a
jornada há relatos do conteúdo das salas
vizinhas e, de vez em quando, um mapa da
superfície. Os perigos são salas trancadas
(barricadas intransponíveis), monstros (que
podem dar ou tomar cristais e, raramente,
devorar você), transportadores de matéria que
jogam você em outra sala ao acaso, poços sem
fundo e salas com saída para a superfície —
sair com menos de 30 cristais é ficar em
Ganeymede para morrer. Candidatos descartados
pelo corpo da edição: Hurkle, Clearance, Manic
Axe, Jam Search, Shipwreck, Safari e Dalek
Raid são de Spectrum, e Bean Cup é de ZX80
(*Sinclair Programs*), apesar de constarem de
sumários mistos.

O slug `xylenium-search` estava livre no
catálogo, em `repo/` e em todas as
`sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen, título e
fonte; `ganeymede-ii` também estava livre). A
pasta reservada `the-reed-and-the-olive-tree/`
foi renomeada para `xylenium-search/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir da
descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você explora uma caverna de 16×8 salas sob
névoa: só vê as salas visitadas e o relato
(ícone pequeno) das salas vizinhas. Salas com
cristais (cruz amarela) rendem de 1 a 3
cristais, +25 pontos cada e 5 segundos de
oxigênio de volta. Junte a cota de cristais e
alcance uma saída (seta verde) para voltar à
Terra — entrar na saída antes da cota custa
uma vida. Sala trancada (bloco vermelho) é
barricada: não entra nem atravessa. Monstro
(vermelho) pode estar dormindo, dar cristais,
tomar cristais ou, raramente, devorar você.
Transportador (cruz verde) joga você numa sala
vazia ao acaso. Poço sem fundo (anel verde)
custa uma das 3 vidas, assim como o fim do
oxigênio. O mapa (**M** ou fogo) revela a
caverna inteira por instantes, mas depois
precisa esperar para usar de novo — a linha
"MAPA PRONTO/ESPERE" avisa; com a cota
cumprida ela vira "SAIDA ABERTA!". Na metade
da cota vem uma vida extra, e voltar com a
cota dá bônus de +300, mais +100 por vida
restante.

- **A** no título: nível (fácil/normal/difícil)
  — mais salas trancadas, monstros e poços e
  menos oxigênio (150/120/90 s) conforme o
  nível.
- **B** no título: cota de 20 ou 30 cristais
  (30 é a cota do original).
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER
  volta, R recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
caverna de 16×8 salas visível com névoa e
relato das vizinhas (o original tinha 400
salas em texto), mapa temporário acionável com
espera (no original o mapa aparecia ao acaso),
salas de 1 a 3 cristais, cota de 20 ou 30 com
saída que só vence com a cota (cedo custa
vida, em vez de encerrar), monstro que dorme,
dá, toma ou devora, transportador para sala
vazia, poço que custa vida, relógio de
oxigênio por nível com devolução por cristal,
3 vidas, pontuação, bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e
não se mistura. Teclado: **A/Z** sobe/desce,
**O/P** esquerda/direita, **M** mapa.
Joystick 1: direções andam, fogo mostra o
mapa. A tecla **Q** é inerte no teclado, pois
é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma
com fita principal (gaming/TLOAD) e fita
reserva (BASIC, LOAD+RUN): 6 builds, 12 fitas
WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `xylenium-search.wav` / `xylenium-search.cas` | `xylenium-search-basic.wav` / `xylenium-search-basic.cas` |
| RG6 fiel (preto sobre branco) | `xylenium-search-mono.wav` / `xylenium-search-mono.cas` | `xylenium-search-mono-basic.wav` / `xylenium-search-mono-basic.cas` |
| SG6 em blocos | `xylenium-search-sg6.wav` / `xylenium-search-sg6.cas` | `xylenium-search-sg6-basic.wav` / `xylenium-search-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| xylenium-search | $3D33 |
| xylenium-search-basic | $3F11 |
| xylenium-search-mono | $3D58 |
| xylenium-search-mono-basic | $3F36 |
| xylenium-search-sg6 | $3CD1 |
| xylenium-search-sg6-basic | $3EAF |

Modo de jogo (gaming mode), IRQ própria,
matriz de teclado direta via AY-3-8910 com
reg7 reescrito a cada varredura e desenho
incremental (só o que muda é redesenhado). Na
CG6: fundo azul, jogador, textos e cristais
amarelos, salas trancadas e monstros
vermelhos, saída, transportador e poço
verdes. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente:
`preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`),
tudo verde nas três versões: CG6 101/101, RG6
102/102 (com a checagem extra de preto sobre
branco) e SG6 101/101. O roteiro cobre título,
A nível, B cota, H ajuda, início no teclado,
andar com A/Z e O/P, Q inerte, mapa que revela
a caverna, piloto BFS que evita trancadas,
monstros, transportadores, poços e saída até
cumprir a cota de 20 (com vida extra na
metade) e alcançar a saída, vitória e bônus,
derrota no difícil caindo em poços até zerar
as vidas, pausa com ENTER/R/T, cota 30 e
joystick 1 (inclusive o baixo via Q) cumprindo
a cota e achando a saída, além de porta de
vídeo, ausência de violação de direção do AY
reg7 e BSS < $4000.

O smoke prova comportamento e desenho em
simulação Z80; não prova carga de fita, som,
teclado/joystick físicos nem temporização em
hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram
geradas com `-Cz--fast`, e para hardware real
pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem
afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`,
`build.sh`, `src/xylenium-search.c`,
`tests/smoke_z80.py`, 6 previews e, por build
(6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado
em catálogo, `repo/` ou anexos.
