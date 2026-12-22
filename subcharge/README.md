# Subcharge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 352 da frente ZX 81 - MC 1000. Comande o navio
na superfície, ajuste a espoleta da carga de profundidade
e afunde os submarinos que navegam lá embaixo — desviando
dos torpedos que eles lançam de volta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sheep and the
Goat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Subcharge**, type-in **ZX81** de **Jonathon Almond**;
- revista ***ZX Computing***, edição de
  **junho/julho de 1983**, página **106** (seção
  *The ZX81 At Play*; o índice de type-ins da revista
  confirma jogo ZX81 em BASIC).

Anti-duplicado: slug `subcharge`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-sheep-goat/` foi renomeada para
`subcharge/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 submarinos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o navio na superfície, **A/Z** ajusta a
  **profundidade da espoleta** (1 a 6, marcadores nas
  bordas da fileira escolhida) e **M** (ou fogo) solta a
  carga. No joystick 1, as direções e o fogo fazem o
  mesmo.
- A carga afunda até a fileira marcada e **explode**:
  acertar a fileira do submarino a até 1 casa do centro
  **afunda** o submarino (100 pontos mais 10 por nível de
  espoleta). Explodir na fileira vizinha é **raspão**:
  +25 pontos e o submarino muda de rumo e profundidade,
  espantado.
- O submarino navega de um lado a outro, **muda de
  profundidade** de tempos em tempos e lança **torpedos**
  que sobem em linha reta: se um alcança o navio, custa
  uma vida; desviar vale +10 pontos. Depois de atingido,
  o navio volta ao centro com alguns segundos de
  invulnerabilidade.
- **Nível (A):** o submarino anda mais rápido, troca de
  profundidade mais seguido e lança torpedos em
  intervalos menores (fácil/normal/difícil).
- **Cota:** 8 submarinos (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, submarinos/cota e vidas; as
  linhas de informação mostram a profundidade da
  espoleta, os submarinos afundados, as cargas soltas e
  as vidas.

## Adaptações declaradas

- Do título vêm o navio, as cargas de profundidade e o
  submarino. A espoleta ajustável de 1 a 6 com
  marcadores, o raspão que espanta, o torpedo reto de
  revide, o desvio premiado, a invulnerabilidade após o
  acerto, os níveis, a cota de 8/12, as vidas, os pontos
  e o bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/subcharge.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `subcharge.wav` / `subcharge.cas` | `subcharge-basic.wav` / `subcharge-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `subcharge-mono.wav` / `subcharge-mono.cas` | `subcharge-mono-basic.wav` / `subcharge-mono-basic.cas` |
| SG6 em blocos | `subcharge-sg6.wav` / `subcharge-sg6.cas` | `subcharge-sg6-basic.wav` / `subcharge-sg6-basic.cas` |

Na CG6, mar azul, navio e torpedo vermelhos, cabine,
carga e explosão amarelas, submarino e ondas verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `subcharge` | `$3310` |
| `subcharge-basic` | `$34EE` |
| `subcharge-mono` | `$32B1` |
| `subcharge-mono-basic` | `$348F` |
| `subcharge-sg6` | `$32FB` |
| `subcharge-sg6-basic` | `$34D9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  ajusta a espoleta à profundidade do submarino, mira
  com antecipação do rumo dele, desvia dos torpedos e
  fecha a cota de 8 pelo teclado; pelo joystick 1, no
  difícil, afunda um submarino e depois fica sob os
  torpedos até perder as 3 vidas — além de Q inerte,
  pausa, cota 12 e recomeço:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
