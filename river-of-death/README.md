# River of Death — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 266 era **"The Moth and the
Flame"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula e homônimos. Sem edição confirmada, foi feita
a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: River of Death**, de A. Reynolds (de
Chatham), type-in ZX81 publicado em *ZX Computing*,
**junho/julho de 1983, pp. 31–33** (corpo da edição
conferido: cabeçalho "ZX81 GAME" na p. 32; o sapo
pula a estrada movimentada entre os carros, alcança
a margem, cruza o rio sobre troncos e tartarugas
flutuantes e salta para a brecha na margem oposta;
teclas 5 esquerda, 8 direita e 7 frente; 10 pontos
por movimento para a frente e 100 ao alcançar a
margem do rio).

O slug `river-of-death` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título e fonte). A pasta reservada
`the-moth-and-the-flame/` foi renomeada para
`river-of-death/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

O sapo parte da margem de baixo. Atravesse as
quatro fileiras da estrada sem ser pego pelos
carros, descanse na margem do meio e cruze as
quatro fileiras do rio pulando sobre troncos e
tartarugas — o rio carrega o sapo junto com o
tronco, e as tartarugas mergulham por ciclos
(piscam em vermelho antes de mergulhar; no fácil o
ciclo é mais longo). Na margem final há cinco
brechas: salte para uma brecha livre para fechar
a travessia. Cair na água, ser pego por um carro,
bater na margem fora de uma brecha, ser levado
pelo rio para fora da grade ou deixar o relógio
da travessia zerar custa uma das 3 vidas.

Pontos como no original: +10 por fileira nova mais
avançada da travessia e +100 ao fechar a travessia
na brecha. Na metade da cota vem uma vida extra.
Cumprir a cota dá bônus de +300, mais +100 por
vida restante. Se as cinco brechas fecharem antes
da cota de 6, elas reabrem.

- **A** no título: nível (fácil/normal/difícil) —
  fileiras mais rápidas e relógio da travessia de
  75, 40 ou 30 segundos.
- **B** no título: cota de 4 ou 6 travessias.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original:
grade 16×11 com 4 fileiras de carros, margem do
meio e 4 fileiras de rio (troncos e tartarugas que
mergulham por ciclos, com aviso antes); o rio
carrega o sapo sobre o tronco; 5 brechas na margem
final e cada travessia fecha uma; relógio por
travessia; voltar para trás é permitido (no
original não havia volta), mas os 10 pontos só
valem na fileira mais avançada da travessia; 3
vidas, cota com bônus, níveis, pausa e ajuda no
padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura — ENTER/M/ESPAÇO começa no teclado
(A sobe, Z desce, O/P lados, M pula para a
frente); Q/Y/1/I/9 começa no joystick 1 (direções
e fogo pula para a frente). **Q é inerte no
teclado** (é o baixo do joystick 1). Textos em
pt-BR sem acentos.

## Versões e fitas

Mesmo fonte C (`src/river-of-death.c`) em três
versões, cada uma com fita principal em modo de
jogo (gaming/TLOAD) e reserva BASIC: 6 builds,
12 fitas WAV/CAS, com `.bin` e `.map` de cada um.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `river-of-death.wav/.cas` | `river-of-death-basic.wav/.cas` |
| RG6 fiel preto sobre branco (`-DMONO`) | `river-of-death-mono.wav/.cas` | `river-of-death-mono-basic.wav/.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `river-of-death-sg6.wav/.cas` | `river-of-death-sg6-basic.wav/.cas` |

`./build.sh` compila com o z88dk `+mc1000` local
do Freeway, `-Cz--audio -Cz--fast`, e confere
`BSS_END < $4000` em cada build:

| Build | BSS_END |
|---|---|
| river-of-death | $30C5 |
| river-of-death-basic | $32A3 |
| river-of-death-mono | $3112 |
| river-of-death-mono-basic | $32F0 |
| river-of-death-sg6 | $3195 |
| river-of-death-sg6-basic | $3373 |

Modo de jogo com IRQ própria, matriz de teclado
via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (só as fileiras
afetadas a cada pulo; o tabuleiro inteiro em
intervalos curtos). Na CG6: rio azul, troncos
amarelos, tartarugas e margens verdes, estrada
amarela com carros vermelhos e sapo vermelho de
moldura amarela. Na RG6 tudo é preto sobre branco,
com risca entre as fileiras da estrada e do rio.
Na SG6 o tabuleiro e o placar são desenhados em
blocos, no modo gráfico global do MC-1000.

## Previews e smoke test

Seis previews conferidos visualmente:
`preview.png`, `preview-mono.png`,
`preview-sg6.png` (jogo, com o sapo na estrada) e
`preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título).

Smoke `tests/smoke_z80.py`, sem pokes, verde nas
três versões: **CG6 89/89, RG6 90/90** (com a
checagem extra de preto sobre branco) **e SG6
89/89**. O roteiro cobre título e porta de vídeo,
A nível, B cota, ajuda e volta, início no teclado,
cota de 4, 3 vidas, sapo na largada, movimentos
O/P/A/Z, Q inerte, M pula para a frente, piloto
que guia o sapo pela estrada e pelo rio até a
metade da cota (vida extra) e até cumprir a cota
com o preview do jogo, placar espelhado, vitória
com bônus, derrota nos carros no nível difícil,
nova travessia no normal, pausa com ENTER/R/T,
cota de 6, joystick 1 (começa com Q, direita,
baixo, cima e piloto até a metade da cota),
BSS_END abaixo de $4000 e nenhuma violação de
direção do AY.

Limites do smoke: ele roda o binário gaming em
emulador Z80 com a matriz AY simulada; não cobre
a reserva BASIC nem a carga da fita. A SG6 é o
modo gráfico global do MC-1000, sem mistura de
texto e blocos célula a célula no hardware de
fábrica — por isso o placar da SG6 também é em
blocos. As fitas usam `-Cz--fast`; a carga em
hardware real segue o comportamento desse modo.

## Arquivos

Pasta com 40 itens: este README, `build.sh`,
`src/river-of-death.c`, `tests/smoke_z80.py`, os
6 previews e, por build (6), executável, `.bin`,
`.cas`, `.map` e `.wav`. Nada foi publicado no
GitHub; catálogo, repositório e anexos não foram
tocados.
