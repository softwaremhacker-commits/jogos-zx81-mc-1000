# Bun Fight — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 299 da frente ZX 81 - MC 1000. A fornada de
scones está na bandeja, entre o balcão e o forno: você e o
ZX81 comem a vez — e quem comer o último scone perde.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Butcher and
His Customers”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Bun Fight**, de **Tim Hartnell**, em ***Getting
  Acquainted With Your ZX81*** (Creative Computing Press,
  **1982**), **p. 46**;
- a descrição do livro confere a mecânica: o gerador de
  aleatórios assa uma fornada de scones, que você e o ZX81
  comem a vez; há um limite de quantos se pode comer de
  cada vez e o perdedor é quem come o último scone; o
  programa tem falibilidade embutida de propósito — um
  programa que nunca perdesse ficaria chato —, mas ainda
  vence mais da metade das partidas.

Anti-duplicado: slug `bun-fight`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. A pasta reservada
`the-butcher-and-his-customers/` foi renomeada para
`bun-fight/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fornadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada fornada põe de **18 a 38 scones** na bandeja, entre
  o balcão e o forno, com o padeiro andando no topo. Os
  cartões embaixo mostram quantos comer: **O/P** (ou
  **A/Z**) escolhe de 1 até o máximo da vez — os scones
  escolhidos ficam vermelhos e o último da bandeja, verde
  — e **M** (ou fogo) come. Aí o ZX81 come a vez dele e
  avisa quantos comeu. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Quem come o último scone perde a fornada** e uma vida.
  Se o ZX81 ficar com o último, a fornada é sua.
- **Nível fácil:** máximo de 3 scones por vez, 30 s para
  decidir e o ZX81 bem falível. **Normal:** máximo 4,
  25 s, falibilidade média. **Difícil:** máximo 5, 20 s e
  o ZX81 quase perfeito. Deixar o tempo acabar custa uma
  vida.
- Scone comido vale **10 pontos**; fornada vencida vale
  **50 + 25 por nível + segundos restantes**.
- A **fumaça do forno** cruza o topo de tempos em tempos
  (aviso “FUMACA VEM!”); se chegar à chaminé antes da sua
  jogada, rouba **5 s** do relógio.
- **Cota:** 6 fornadas vencidas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fornadas/cota e vidas, os scones
  na bandeja com o máximo da vez e o tempo com as fornadas
  vencidas (`TEMPO 14 FORN 0`).

## Adaptações declaradas

- Do original vêm a fornada aleatória de scones, o limite
  por vez, perder quem come o último e a falibilidade
  embutida do ZX81. O máximo da listagem (3 a 5, sorteado
  por fornada) virou o nível **A**: 3 no fácil, 4 no
  normal, 5 no difícil, com a falibilidade maior no fácil
  e quase nula no difícil; o ZX81 nunca come o último
  scone se houver alternativa, como na listagem.
- A fornada inicial é ajustada em 1 scone quando nasceria
  perdida contra jogo perfeito (resto 1), para a partida
  não começar decidida.
- Bandeja desenhada com os scones, balcão, forno, padeiro,
  a fumaça que rouba tempo, o relógio por vez, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/bun-fight.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bun-fight.wav` / `bun-fight.cas` | `bun-fight-basic.wav` / `bun-fight-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bun-fight-mono.wav` / `bun-fight-mono.cas` | `bun-fight-mono-basic.wav` / `bun-fight-mono-basic.cas` |
| SG6 em blocos | `bun-fight-sg6.wav` / `bun-fight-sg6.cas` | `bun-fight-sg6-basic.wav` / `bun-fight-sg6-basic.cas` |

Na CG6, padaria azul, scones e bandeja amarelos, scones
escolhidos e forno vermelhos, último scone, balcão e chão
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos e os cartões em fonte de blocos
3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bun-fight` | `$34BA` |
| `bun-fight-basic` | `$3698` |
| `bun-fight-mono` | `$344D` |
| `bun-fight-mono-basic` | `$362B` |
| `bun-fight-sg6` | `$330D` |
| `bun-fight-sg6-basic` | `$34EB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  bandeja/máximo/escolha, espera a fumaça cruzar e roubar
  tempo, vence fornadas deixando o resto 1 para o ZX81,
  perde uma de propósito comendo o último, fecha a cota de
  6 fornadas pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
