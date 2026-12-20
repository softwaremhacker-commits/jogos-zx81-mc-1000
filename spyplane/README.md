# Spyplane — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 263 era **"The Lioness"** (fábula
de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula. Sem edição
confirmada, foi feita a troca declarada por um type-in
ZX81 ainda não convertido. Um primeiro substituto
cogitado, Shooting Range, já tinha pasta de outro
conversor na mesma sequência e foi abandonado sem
escrita nela.

**Substituto: Spyplane**, de J Corney, type-in ZX81 1K
publicado em *Sinclair Programs*, **novembro/dezembro de
1982, p. 17** (corpo da edição conferido). Na descrição
pública, o piloto de um avião de reconhecimento sobrevoa
o território inimigo e só fotografa as instalações com
elas a menos de duas posições de impressão à frente da
câmera do nariz, ganhando ou perdendo altura com as
teclas 6 e 7 e tomando cuidado para não bater; 10
fotografias ou mais era a marca de um verdadeiro
temerário.

O slug `spyplane` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen, título e fonte). A
pasta reservada `the-lioness/` foi renomeada para
`spyplane/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você voa sobre um terreno inimigo que rola da direita
para a esquerda, com uma instalação (torre) por vez.
Alinhe a altitude com o topo da torre e dispare a
câmera com **M** (ou fogo) quando ela estiver 1 ou 2
colunas à frente do nariz e a até 1 fileira da sua
altura: foto boa vale +100, mais bônus por altura
exata. Torre que passa sem foto conta como falha, e 3
falhas derrubam o avião. Bater no terreno ou na torre
custa uma das 3 vidas. Na metade da cota vem uma vida
extra. Cumprir a cota dá bônus de +300, mais +100 por
vida restante.

- **A** no título: nível (fácil/normal/difícil) — muda
  a velocidade da rolagem e a altura do terreno.
- **B** no título: cota de 6 ou 10 fotos (10 é a marca
  de temerário do original).
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: terreno
rolando desenhado na tela com uma instalação por vez,
altitude com A/Z e posição com O/P ou joystick, disparo
manual da câmera com M/fogo (no original a foto era
automática na passagem, com as teclas 6 e 7 só para a
altura), janela de foto de 1–2 colunas à frente e até 1
fileira de diferença de altura, 3 falhas derrubando o
avião, 3 vidas, pontuação, cota com bônus, níveis,
pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **A/Z** altitude, **O/P** posição,
**M** câmera. Joystick 1: direções voam, fogo fotografa.
A tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spyplane.wav` / `spyplane.cas` | `spyplane-basic.wav` / `spyplane-basic.cas` |
| RG6 fiel (preto sobre branco) | `spyplane-mono.wav` / `spyplane-mono.cas` | `spyplane-mono-basic.wav` / `spyplane-mono-basic.cas` |
| SG6 em blocos | `spyplane-sg6.wav` / `spyplane-sg6.cas` | `spyplane-sg6-basic.wav` / `spyplane-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| spyplane | $2DF2 |
| spyplane-basic | $2FD0 |
| spyplane-mono | $2E1B |
| spyplane-mono-basic | $2FF9 |
| spyplane-sg6 | $2DD4 |
| spyplane-sg6-basic | $2FB2 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só o que muda é
redesenhado; o campo rola em faixas por coluna). Na
CG6: céu azul, terreno verde, avião e textos amarelos,
torre vermelha. Na SG6 cada bloco tem uma cor só, então
o placar e os desenhos são em blocos semigrafados sobre
fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 90/90, RG6 91/91 (com a checagem
extra de preto sobre branco) e SG6 90/90. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, altitude com Z/A, disparo da câmera, Q inerte,
piloto que alinha a altitude com o topo da torre e
fotografa até cumprir a cota (com vida extra na
metade), vitória e bônus, derrota descendo até bater no
chão no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 10 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80;
não prova carga de fita, som, teclado/joystick físicos
nem temporização em hardware real. Ressalvas: a SG6 é
global (não mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram geradas com
`-Cz--fast`, e para hardware real pode ser preciso
recompilar sem essa opção. O comportamento é descrito
de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/spyplane.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
