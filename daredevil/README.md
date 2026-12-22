# Daredevil — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 346 da frente ZX 81 - MC 1000. Você é o
motoqueiro arrojado: acelere, salte da rampa sobre a
fila de ônibus, apanhe a estrela no ar e o troféu no
chão e cruze a bandeira antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and
the Pigeon”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula (a variante “The Pigeon and the Crow” já foi
cogitado de outra sequência). Pela regra de troca da
frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Daredevil**, de **T Jane**, type-in para **ZX81**
  (BASIC);
- publicado na ***ZX Computing***, **junho/julho de
  1983**, **p. 122**, conforme o índice de type-ins da
  revista (código G/1/B: jogo, ZX81, BASIC); o sumário
  da edição o descreve como o programa para quem se
  julga um motoqueiro arrojado (*daredevil biker*).

Anti-duplicado: slug `daredevil` (e a variante
`dare-devil`), título, autor e fonte
(revista+edição+página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
A pasta reservada `cogitado-crow-pigeon/` foi renomeada
para `daredevil/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
do sumário, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 saltos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Você é a **moto** (vermelha na CG6). **P** acelera para
  a direita, **O** volta; **M** (ou fogo) **salta** —
  o ponto certo é a **rampa** logo antes dos ônibus.
  No joystick 1, esquerda/direita e fogo fazem o mesmo.
- A **fila de ônibus** cresce a cada rodada (3 a 6
  ônibus conforme nível e rodada). Cair sobre ela, ou
  deixar o tempo acabar, custa uma vida.
- A **estrela** sobre os ônibus vale **50 pontos** se
  apanhada no ar; o **troféu** que aparece na pista
  depois da fila vale outros **50**.
- Cruzar a **bandeira** no fim da pista completa o
  salto: vale **50 + 25 por nível + 10 por ônibus +
  segundos restantes**.
- **Nível fácil:** 30 s por salto, fila mais curta.
  **Normal:** 25 s. **Difícil:** 20 s, fila mais larga.
- **Cota:** 6 saltos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, saltos/cota e vidas, o tempo
  restante e mensagens da pista (“ESTRELA! +50”,
  “CAIU NOS ONIBUS!”).

## Adaptações declaradas

- Do título e do sumário vêm o motoqueiro arrojado; o
  resto é desenho próprio: pista com bandeirinhas,
  cones e rampa, fila de ônibus que cresce, salto com
  física em fases, estrela no ar, troféu na pista,
  bandeira de chegada, relógio por salto, pontos,
  vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/daredevil.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `daredevil.wav` / `daredevil.cas` | `daredevil-basic.wav` / `daredevil-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `daredevil-mono.wav` / `daredevil-mono.cas` | `daredevil-mono-basic.wav` / `daredevil-mono-basic.cas` |
| SG6 em blocos | `daredevil-sg6.wav` / `daredevil-sg6.cas` | `daredevil-sg6-basic.wav` / `daredevil-sg6-basic.cas` |

Na CG6, céu azul, ônibus, estrela, troféu e textos
amarelos, moto e bandeirinhas vermelhas, chão verde.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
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
| `daredevil` | `$33EF` |
| `daredevil-basic` | `$35CD` |
| `daredevil-mono` | `$337A` |
| `daredevil-mono-basic` | `$3558` |
| `daredevil-sg6` | `$3046` |
| `daredevil-sg6-basic` | `$3224` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as posições de moto, estrela e troféu, espera o
  troféu, salta da rampa apanhando estrela e troféu e
  completa os 6 saltos da cota pelo teclado, cai nos
  ônibus sem saltar, além de pausa, cota 10, nível
  difícil, salto e derrota pelo joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
