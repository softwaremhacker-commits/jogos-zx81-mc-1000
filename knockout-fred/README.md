# Knockout Fred — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 260 era **"The Hunter and the
Woodman"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada por um
type-in ZX81 ainda não convertido.

**Substituto: Knockout Fred and the Circlemen**, de Neil
Cottrell, type-in ZX81 16K publicado em *Sinclair
Programs*, **março de 1985** (corpo da edição conferido;
página não localizada no OCR da edição). Na descrição
pública, Fred está perdido em túneis intergalácticos e
escapa pelos teleportes nas pontas da tela; os Circlemen
vêm em fileiras dos dois lados para barrar o caminho,
podem ser destruídos com os lasers mas voltam sempre, e
a cada teleporte ficam mais rápidos; são 3 vidas.

O slug `knockout-fred` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido antes de
fixar, incluindo variantes com e sem hífen, título e
fonte; não há outro Knockout Fred convertido). A pasta
reservada `the-hunter-and-the-woodman/` foi renomeada
para `knockout-fred/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Fred está no meio de um túnel, com um teleporte em cada
ponta e fileiras de Circlemen fechando dos dois lados.
Corra até um dos teleportes para escapar: cada teleporte
vale 100 pontos e o próximo túnel é mais rápido. O laser
derruba o Circleman da frente da fileira para que Fred
está olhando e vale 10 pontos, mas as fileiras avançam
alternadas sem parar e voltam a crescer. Se uma fileira
alcançar Fred, ele é nocauteado e perde uma vida (são
3). Na metade da cota o avanço acelera. Cumprir a cota
dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — ritmo
  de avanço das fileiras.
- **B** no título: cota de 8 ou 12 teleportes.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: um túnel
de cada vez com teleporte nas duas pontas, laser na
direção para que Fred olha (o original tinha fogo para a
esquerda e para a direita separados), avanço alternado
das fileiras, pontuação, cota com bônus, níveis, pausa e
ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda, **M** dispara o laser.
Joystick 1: esquerda/direita anda, fogo dispara. A tecla
**Q** é inerte no teclado, pois é o "baixo" do joystick
1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `knockout-fred.wav` / `knockout-fred.cas` | `knockout-fred-basic.wav` / `knockout-fred-basic.cas` |
| RG6 fiel (preto sobre branco) | `knockout-fred-mono.wav` / `knockout-fred-mono.cas` | `knockout-fred-mono-basic.wav` / `knockout-fred-mono-basic.cas` |
| SG6 em blocos | `knockout-fred-sg6.wav` / `knockout-fred-sg6.cas` | `knockout-fred-sg6-basic.wav` / `knockout-fred-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| knockout-fred | $2C6D |
| knockout-fred-basic | $2E4B |
| knockout-fred-mono | $2C95 |
| knockout-fred-mono-basic | $2E73 |
| knockout-fred-sg6 | $2CF5 |
| knockout-fred-sg6-basic | $2ED3 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: túnel azul, Fred e
textos amarelos, Circlemen e teleportes vermelhos. Na
SG6 cada bloco tem uma cor só, então o placar e os
desenhos são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, laser derrubando com recarga, Q inerte, Fred
O/P e A/Z inertes, piloto que derruba a fileira direita
e corre ao teleporte até cumprir a cota (com metade da
cota), vitória e bônus, derrota parado no difícil até
zerar as vidas, pausa com ENTER/R/T, cota 12 e joystick
1 (inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do AY
reg7 e BSS < $4000.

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
`src/knockout-fred.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
