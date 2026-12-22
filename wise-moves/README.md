# Wise Moves — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 589 da frente ZX 81 - MC 1000. Estúdio de
animação: guie a figura pelo palco até o fantasma de
cada quadro e fixe o quadro antes que o borrão a
pegue.

## Origem e troca declarada

O cogitado reservado da sequência era **“Venetamen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Wise Moves**, de **Michael Spencer**, type-in
  ZX81 na revista *ZX Computing*, dezembro de
  1985/janeiro de 1986, p. 32;
- o corpo da edição foi conferido: é um artigo sobre
  animação no ZX81 — “maneiras de fazer as coisas se
  moverem pela tela”, como os computadores lidam com
  animação —, não é Spectrum nem ZX80. Na mesma
  revista, o *Tourist Trap* é ZX80 (verão de 1982) e
  depois Spectrum, e foi rejeitado por isso; o
  *Resistor Colour Code* da edição de dez/1984–jan/1985
  também foi rejeitado por ser a mesma matéria do
  *Resistor* já convertido.

Anti-duplicado: slug `wise-moves`, título, variantes
com e sem hífen (`wisemoves`) e fonte+edição+página
foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas das
sequências 589 e 590 — livres. A pasta reservada
`cogitado-venetamen-apprentice-rat/` foi renomeada
para `wise-moves/` logo após confirmar que o destino
não existia, como reserva imediata contra colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 cenas
  filmadas), **H** abre a ajuda com um exemplo, e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada cena é um palco de **10×6** com 6 cenários que
  bloqueiam a passagem (um por fileira e por coluna,
  nunca fechando o palco). O **fantasma** marca onde a
  figura deve estar no próximo quadro: mova a figura
  com **O/P/A/Z** (ou as direções do joystick 1) até o
  fantasma e fixe o quadro com **M** (ou fogo). Quadro
  fixado vale 50 pontos mais o tempo restante e bônus
  de sequência. Fixar fora do fantasma borra o quadro
  e custa uma vida.
- Um **borrão** persegue a figura pelo palco,
  desviando dos cenários; se ele pegar a figura, custa
  uma vida e os dois voltam aos cantos. O tempo da cena
  também corre: esgotado, custa uma vida e a cena
  recomeça com outro palco. O nível muda os quadros por
  cena (4/5/6), o tempo (50/40/30 segundos) e a
  velocidade do borrão. Fechar todos os quadros filma a
  cena (200 pontos mais bônus de tempo).
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, cenas filmadas/cota e vidas;
  as linhas de informação mostram o quadro atual, a
  cena e o tempo restante.

## Adaptações declaradas

- No original, *Wise Moves* é um artigo/utilitário de
  técnica de animação, não um jogo com placar. Aqui a
  técnica vira jogo de estúdio: a figura animada, o
  fantasma do quadro seguinte, os cenários do palco e
  o borrão que estraga a tomada são a leitura jogável
  do tema “fazer as coisas se moverem pela tela”.
- Níveis, cota 2/3, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo
  curta.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/wise-moves.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wise-moves.wav` / `wise-moves.cas` | `wise-moves-basic.wav` / `wise-moves-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wise-moves-mono.wav` / `wise-moves-mono.cas` | `wise-moves-mono-basic.wav` / `wise-moves-mono-basic.cas` |
| SG6 em blocos | `wise-moves-sg6.wav` / `wise-moves-sg6.cas` | `wise-moves-sg6-basic.wav` / `wise-moves-sg6-basic.cas` |

Na CG6, palco azul com cenários verdes de miolo
amarelo, fantasma em moldura amarela, figura vermelha
e borrão verde. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do palco
  e as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `wise-moves` | `$372B` |
| `wise-moves-basic` | `$3909` |
| `wise-moves-mono` | `$374E` |
| `wise-moves-mono-basic` | `$392C` |
| `wise-moves-sg6` | `$38B2` |
| `wise-moves-sg6-basic` | `$3A90` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere o
  palco 10×6 com 6 cenários (um por fileira e coluna),
  a coerência figura/fantasma/borrão/quadro, joga pelo
  teclado guiando a figura até cada fantasma e fixando
  os quadros até cumprir a cota de 2 cenas (com vida
  extra na metade), testa pausa/R/T, cota 3, Q inerte,
  e pelo joystick 1 fixa um quadro e depois fixa fora
  do fantasma de propósito até perder as vidas:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
