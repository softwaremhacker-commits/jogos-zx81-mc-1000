# Fox and Chicken — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 345 da frente ZX 81 - MC 1000. Você é a raposa
no quintal: pegue a galinha que foge antes de o tempo
acabar — sem deixar o cão te pegar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the
Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Fox and Chicken** (seção *Foxing About*), de **Jim
  McCartney**, type-in para **ZX81** (BASIC + código de
  máquina);
- publicado na ***ZX Computing***, **outubro/novembro de
  1982**, **p. 20**, conforme o índice de type-ins da
  revista (código G/1/D: jogo, ZX81, BASIC+MC — o corpo
  da edição, não só o sumário).

Anti-duplicado: slug `fox-and-chicken`, título, autor e
fonte (revista+edição+página) foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
Os já convertidos **Chicken** e **Foxhunt** são outros
títulos, de outras fontes e mecânicas. A pasta reservada
`cogitado-bear-horse/` foi renomeada para
`fox-and-chicken/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 galinhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Você é a **raposa** (vermelha na CG6). **O/P** e **A/Z**
  movem pelo quintal, entre a cerca, o mato e o
  galinheiro; **M** (ou fogo) dá o **bote**: avanço de
  2 casas na direção atual, com recarga. No joystick 1,
  as direções e o fogo fazem o mesmo.
- A **galinha** cisca pelo quintal e foge quando a raposa
  se aproxima. Encostar nela pega a galinha: vale
  **50 + 25 por nível + segundos restantes**.
- O **cão** (verde na CG6) persegue a raposa; se ele te
  pegar, ou se o tempo acabar, custa uma vida.
- De tempos em tempos aparece um **ovo dourado**: pegar
  vale **50 pontos** e deixa o cão **tonto** por alguns
  segundos.
- **Nível fácil:** 30 s por galinha, galinha e cão
  lentos. **Normal:** 25 s. **Difícil:** 20 s, os dois
  mais rápidos.
- **Cota:** 6 galinhas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, galinhas/cota e vidas, o tempo
  restante e mensagens do quintal (“OVO! CAO TONTO”).

## Adaptações declaradas

- Do título vêm a raposa e a galinha no quintal; o resto
  é desenho próprio: cerca, mato, galinheiro, milho e
  flores, galinha que foge, cão perseguidor, bote de
  2 casas, ovo dourado que atordoa o cão, relógio por
  galinha, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/fox-and-chicken.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fox-and-chicken.wav` / `fox-and-chicken.cas` | `fox-and-chicken-basic.wav` / `fox-and-chicken-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fox-and-chicken-mono.wav` / `fox-and-chicken-mono.cas` | `fox-and-chicken-mono-basic.wav` / `fox-and-chicken-mono-basic.cas` |
| SG6 em blocos | `fox-and-chicken-sg6.wav` / `fox-and-chicken-sg6.cas` | `fox-and-chicken-sg6-basic.wav` / `fox-and-chicken-sg6-basic.cas` |

Na CG6, quintal azul, cerca/galinheiro/galinha amarelos,
raposa e flores vermelhas, mato, chão e cão verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `fox-and-chicken` | `$3808` |
| `fox-and-chicken-basic` | `$39E6` |
| `fox-and-chicken-mono` | `$3797` |
| `fox-and-chicken-mono-basic` | `$3975` |
| `fox-and-chicken-sg6` | `$3512` |
| `fox-and-chicken-sg6-basic` | `$36F0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as posições de raposa, galinha, cão e ovo, pega o
  ovo, caça as 6 galinhas da cota pelo teclado (com bote
  quando alinhado), perde vida parado, além de pausa,
  cota 10, nível difícil, caça e derrota pelo joystick 1:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
