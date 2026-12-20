# Starship — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 258 era **"The Goat and the
Vine"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(a cabra come as folhas da videira, que promete ainda
ter suco para o vinho do sacrifício dela). Sem edição
confirmada, foi feita a troca declarada por um type-in
ZX81 ainda não convertido.

**Substituto: Starship**, de Dominic Stocqueler, type-in
ZX81 publicado em *Home Computing Weekly* nº 2, **15 de
março de 1983, p. 25** (índice de type-ins da revista,
com a máquina ZX81 registrada para o programa; na mesma
página constam Trap, Mastermind e Chemistry, também
ZX81). É distinto de Starship Trojan e de Starship
Takeoff, já convertidos.

O slug `starship` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página). A pasta reservada
`the-goat-and-the-vine/` foi renomeada para `starship/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você pilota a nave na base de uma arena espacial (16×9)
e atira para cima nas naves inimigas que descem
derivando para a sua coluna: cada abate vale 50 pontos,
e a cada quatro surge a nave de ouro, que vale 100 e dá
um escudo temporário — com escudo, inimiga que encosta
é espantada de volta ao topo e vale +25. Inimiga que
pousa na fileira de baixo ou bate na sua nave custa uma
vida (são 3). O tiro tem recarga entre um disparo e
outro. Na metade da cota as inimigas aceleram e uma
terceira entra no campo. Cumprir a cota dá bônus de
+300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) —
  descida mais rápida.
- **B** no título: cota de 12 ou 20 abates.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a nave
vira arena de células com duas inimigas descendo passo
a passo (a terceira na metade da cota), tiro vertical
com recarga, nave de ouro com escudo, pontuação, cota
com bônus, vidas, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A/Z** sobe/desce, **M** atira. Joystick 1: direções
anda, fogo atira. A tecla **Q** é inerte no teclado,
pois é o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `starship.wav` / `starship.cas` | `starship-basic.wav` / `starship-basic.cas` |
| RG6 fiel (preto sobre branco) | `starship-mono.wav` / `starship-mono.cas` | `starship-mono-basic.wav` / `starship-mono-basic.cas` |
| SG6 em blocos | `starship-sg6.wav` / `starship-sg6.cas` | `starship-sg6-basic.wav` / `starship-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| starship | $33F2 |
| starship-basic | $35D0 |
| starship-mono | $3418 |
| starship-mono-basic | $35F6 |
| starship-sg6 | $33E2 |
| starship-sg6-basic | $35C0 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: espaço azul, nave e
textos amarelos, inimigas vermelhas, nave de ouro
amarela, postes verdes. Na SG6 cada bloco tem uma cor
só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 92/92, RG6 93/93 (com a checagem
extra de preto sobre branco) e SG6 92/92. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, atirar com M e a
recarga, inimigas descendo, piloto alinhando e atirando
na inimiga mais baixa até cumprir a cota (com metade da
cota e a terceira nave), vitória e bônus, derrota parado
no difícil até zerar as vidas, pausa com ENTER/R/T,
cota 20 e joystick 1 (inclusive o baixo via Q)
cumprindo a cota, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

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
`src/starship.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
