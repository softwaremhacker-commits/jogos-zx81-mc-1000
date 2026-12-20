# Trap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 256 era **"The Charcoal Burner and
the Fuller"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o carvoeiro convida o pisoeiro a morar junto e ouve que
a fuligem dele sujaria o pano limpo). Sem edição
confirmada, foi feita a troca declarada por um type-in
ZX81 ainda não convertido.

**Substituto: Trap**, de Dominic Stocqueler, type-in ZX81
publicado em *Home Computing Weekly* nº 2, **15 de março
de 1983, p. 25** (índice de type-ins da revista, com a
máquina ZX81 registrada para o programa; na mesma página
constam Mastermind e Starship, também ZX81).

O slug `trap` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página; `death-trap`, `mouse-trap`,
`speed-trap` e `gobble-trap` são outros jogos, já
convertidos). A pasta reservada
`the-charcoal-burner-and-the-fuller/` foi renomeada para
`trap/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o caçador num campo cercado (arena 16×9) e as
presas descem do topo. Arme armadilhas no caminho delas:
presa que pisa na armadilha é capturada e a consome.
Coelho vale 50 pontos e, se escapar pela fileira de
baixo, custa uma vida (são 3). A cada quatro presas vem
uma raposa: vale 100, desvia de lado a cada três
fileiras e escapar não custa vida. Só cabem 3
armadilhas ativas, com recarga entre uma e outra, e
armadilha velha se desarma sozinha. Encostar na presa a
espanta de lado — arme e saia da frente. Na metade da
cota as presas aceleram. Cumprir a cota dá bônus de
+300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — presas
  mais rápidas e surgimento mais frequente.
- **B** no título: cota de 8 ou 12 capturas.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a
armadilha vira arena de células com caçador livre,
coelhos e raposas descendo, limite de 3 armadilhas com
recarga e duração, espanto ao encostar, pontuação, cota
com bônus, vidas, níveis, pausa e ajuda no padrão das
conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A/Z** sobe/desce, **M** arma a armadilha. Joystick 1:
direções anda, fogo arma. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `trap.wav` / `trap.cas` | `trap-basic.wav` / `trap-basic.cas` |
| RG6 fiel (preto sobre branco) | `trap-mono.wav` / `trap-mono.cas` | `trap-mono-basic.wav` / `trap-mono-basic.cas` |
| SG6 em blocos | `trap-sg6.wav` / `trap-sg6.cas` | `trap-sg6-basic.wav` / `trap-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| trap | $3617 |
| trap-basic | $37F5 |
| trap-mono | $3643 |
| trap-mono-basic | $3821 |
| trap-sg6 | $362E |
| trap-sg6-basic | $380C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: campo verde, caçador,
cerca e armadilhas azuis, coelhos e textos amarelos,
raposas vermelhas. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 91/91, RG6 92/92 (com a checagem
extra de preto sobre branco) e SG6 91/91. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, armar armadilha com
M, presa descendo, piloto armando à frente do coelho
mais baixo ainda descoberto e saindo da frente até
cumprir a cota (com metade da cota), vitória e bônus,
derrota parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 12 e joystick 1 (inclusive o baixo via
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
`src/trap.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.
