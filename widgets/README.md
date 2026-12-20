# Widgets — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 256 era **"The Dog, the Cock and the
Fox"** (fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula (o galo
canta ao amanhecer, a raposa tenta fazê-lo descer da árvore e
o cão escondido no tronco a pega). Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Widgets**, type-in ZX81 publicado em *Home
Computing Weekly* nº 4, **29 de março de 1983, p. 26** (índice
de type-ins da revista, com a máquina ZX81 registrada para o
programa; autor não registrado no índice).

O slug `widgets` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen e a fonte revista+edição+página). A
pasta reservada `the-dog-the-cock-and-the-fox/` foi renomeada
para `widgets/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

Na fábrica (arena 16×9, cesta na fileira de baixo), os widgets
— engrenagens — caem da esteira no alto. Apare cada widget com
a cesta: vale 50 pontos, mais 25 no turbo ou 10 no ritmo
normal; o widget dourado vale 100, com os mesmos acréscimos.
Widget que cai no chão quebra e custa uma vida (são 3). Bombas
caem junto: aparar uma custa uma vida, desviar vale 10. Na
metade da cota a queda acelera, e a cada 4 widgets fica um
pouco mais rápida. Cumprir a cota dá bônus de +300, mais +100
por vida restante.

- **A** no título: nível (fácil/normal/difícil) — queda mais
  rápida e surgimento mais frequente.
- **B** no título: cota de 12 ou 20 widgets.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: a fábrica vira
arena de células com esteira, widgets e bombas caindo; os
ritmos turbo/normal/freio mudam a velocidade da queda e o
valor do widget; o ímã com recarga (apara também da coluna
vizinha), a pontuação, a cota com bônus, vidas, níveis, pausa
e ajuda seguem o padrão das conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** anda para esquerda/direita, **A/Z** muda o
ritmo (turbo/freio), **M** liga o ímã. Joystick 1:
esquerda/direita anda, cima/baixo muda o ritmo, fogo liga o
ímã. A tecla **Q** é inerte no teclado, pois é o "baixo" do
joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `widgets.wav` / `widgets.cas` | `widgets-basic.wav` / `widgets-basic.cas` |
| RG6 fiel (preto sobre branco) | `widgets-mono.wav` / `widgets-mono.cas` | `widgets-mono-basic.wav` / `widgets-mono-basic.cas` |
| SG6 em blocos | `widgets-sg6.wav` / `widgets-sg6.cas` | `widgets-sg6-basic.wav` / `widgets-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| widgets | $330C |
| widgets-basic | $34EA |
| widgets-mono | $3314 |
| widgets-mono-basic | $34F2 |
| widgets-sg6 | $334D |
| widgets-sg6-basic | $352B |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são redesenhadas).
Na CG6: fábrica azul, widgets verdes, widget dourado e textos
amarelos, bomba e cesta vermelhos. Na SG6 cada bloco tem uma
cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 91/91, RG6 92/92 (com a checagem extra de
preto sobre branco) e SG6 91/91. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte, andar
O/P, ritmo A/Z, ímã M, queda avançando, piloto aparando os
widgets e desviando das bombas até cumprir a cota (com metade
da cota), vitória e bônus, derrota parado no difícil até zerar
as vidas, pausa com ENTER/R/T, cota 20 e joystick 1 (inclusive
o baixo via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não
renderiza SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem afirmação de
teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/widgets.c`, `tests/smoke_z80.py`, 6 previews e, por build
(6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.
