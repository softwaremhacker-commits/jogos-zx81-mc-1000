# The Number Wizard — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 255 era **"The Cat and the Birds"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o gato se disfarça de
médico para apanhar as aves doentes, que não caem no truque).
Sem edição confirmada, foi feita a troca declarada por um type-in
ZX81 ainda não convertido.

**Substituto: The Number Wizard**, type-in ZX81 publicado em
*Creepy Computer Games* (Usborne, **1983**; página não localizada;
o livro traz listagens para o ZX81 entre outras máquinas). A
descrição pública do programa diz, em resumo: o mago conjura os
números de 1 a 9 no ar e rola dois dados encantados; o jogador
escolhe dois números que somem o total dos dados, número usado
some para o resto do jogo, o zero pode ser reusado à vontade,
duplo dá turnos extras e usar todos os números antes de os
turnos acabarem vence o mago.

Candidatos descartados: Climber, Duckshoot/Duck Shoot e
Duckpond/Duck Pond já convertidos (variantes de grafia do mesmo
type-in); Card Gambit (*Sinclair Programs*, dezembro de 1983,
p. 72) e Carol (idem, p. 82) são do Spectrum 48K/16K-48K no corpo
da edição, apesar de constarem no sumário.

O slug `the-number-wizard` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte; `wizard-of-akyrz` é outro
jogo). A pasta reservada `the-cat-and-the-birds/` foi renomeada
para `the-number-wizard/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Os números de 0 a 9 ficam em fichas na tela e o mago rola dois
dados. Escolha dois números que somem o total dos dados: o par
certo some do ar (o zero fica e pode ser reusado), par errado
custa o turno do mesmo jeito. Usar todos os números de 1 a 9
vence o duelo; ficar sem turnos custa uma vida (são 3). Duplo
nos dados dá +1 turno. Par certo vale 50 pontos mais 10 por
ponto do total; duelo vencido vale 200 mais 25 por turno
restante. Cumprir a cota dá bônus de +300, mais +100 por vida
restante. Cuidado para não deixar o 1 sozinho no fim: sem par
que o gaste, o duelo fica impossível.

- **A** no título: nível (fácil/normal/difícil) — 12, 10 ou 8
  turnos por duelo.
- **B** no título: cota de 2 ou 3 duelos vencidos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: os números viram
fichas com cursor (O/P move, M/fogo escolhe); A/cima passa e rola
de novo — a passada custa 1 turno se houver par possível, e sem
par possível a nova rolagem é livre; Z/baixo cancela a primeira
escolha; turnos por nível (12/10/8, o original usa 8), pontuação,
cota com bônus, vidas, pausa e ajuda seguem o padrão das
conversões. Na SG6 o dígito da ficha e do dado é desenhado com o
glifo inteiro 3×5 em blocos, porque o glifo de bloco 3×3
borraria os números — é a mecânica central e precisa ser legível
nas três versões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** move o cursor, **M** escolhe o número, **A**
passa/rola de novo, **Z** cancela a escolha. Joystick 1:
esquerda/direita move o cursor, fogo escolhe, cima passa, baixo
cancela. A tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-number-wizard.wav` / `the-number-wizard.cas` | `the-number-wizard-basic.wav` / `the-number-wizard-basic.cas` |
| RG6 fiel (preto sobre branco) | `the-number-wizard-mono.wav` / `the-number-wizard-mono.cas` | `the-number-wizard-mono-basic.wav` / `the-number-wizard-mono-basic.cas` |
| SG6 em blocos | `the-number-wizard-sg6.wav` / `the-number-wizard-sg6.cas` | `the-number-wizard-sg6-basic.wav` / `the-number-wizard-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| the-number-wizard | $2E4D |
| the-number-wizard-basic | $302B |
| the-number-wizard-mono | $2E73 |
| the-number-wizard-mono-basic | $3051 |
| the-number-wizard-sg6 | $2F58 |
| the-number-wizard-sg6-basic | $3136 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
via AY-3-8910 com reg7 reescrito a cada varredura e desenho
incremental (só as células que mudam são redesenhadas). Na CG6:
fundo azul, fichas e textos amarelos, mago e dados vermelhos,
moldura verde. Na SG6 cada bloco tem uma cor só, então o placar
e os desenhos são em blocos semigrafados, com as fichas como
dígitos amarelos e os dados como dígitos vermelhos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas três
versões: CG6 90/90, RG6 91/91 (com a checagem extra de preto
sobre branco) e SG6 90/90. O roteiro cobre título, A nível, B
cota, H ajuda, início no teclado, Q inerte, cursor O/P, passada
A, escolha M e cancelamento Z, piloto escolhendo pares que somam
os dados até cumprir a cota (com metade da cota), vitória e
bônus, derrota passando sempre no difícil até zerar as vidas,
pausa com ENTER/R/T, cota 3 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência de
violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para hardware
real pode ser preciso recompilar sem essa opção. O comportamento
é descrito de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/the-number-wizard.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
