# Knight's Move — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 317 da frente ZX 81 - MC 1000. O cavalo do xadrez
anda em L pelo tabuleiro 8×8: escolha entre as casas marcadas
e cubra o maior número de casas sem repetir nenhuma — e sem
ficar sem saída.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Rabbit and the
Weasel”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Knight's Move**, de **K M Godolphin**, type-in para
  **ZX81 16K**;
- publicado na ***Sinclair Programs***, **julho/agosto de
  1982**, **p. 29**;
- o corpo da edição foi conferido: o programa usa o movimento
  do cavalo do xadrez para tentar cobrir todas as casas de um
  quadrado, pergunta a casa inicial, marca os lances e tem
  rotina de conferência para impedir lance incorreto ou pisar
  duas vezes na mesma casa; quando não há mais casas
  visitáveis, encerra-se o passeio.

Anti-duplicado: slug `knights-move`, título e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia e slug com e sem hífen — livres.
Armadilha evitada: o sumário da mesma edição traz **Fire
Brigade** na p. 28, mas o corpo da edição mostra que ali está
**Fire Escape**, de Roy Hair, já convertido — o título do
sumário não é um jogo distinto. A pasta reservada
`cogitado-rabbit-weasel/` foi renomeada para `knights-move/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (20 ou 32 casas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O cavalo começa numa casa do tabuleiro 8×8, entre duas
  torres. As casas alcançáveis em L aparecem marcadas com um
  ponto; a casa escolhida ganha uma moldura vermelha. **O/P**
  e **A/Z** circulam a escolha entre as casas marcadas e **M**
  (ou fogo) move o cavalo. No joystick 1, as direções e o fogo
  fazem o mesmo.
- Casa visitada fica verde e **não pode repetir**, como no
  original. Cada casa nova vale **10 pontos**.
- **Nível fácil:** a casa com menos saídas seguintes (a dica
  clássica de Warnsdorff, ignorando becos de grau zero) é
  destacada e o cursor já começa nela; lance pela dica vale
  **+5**. Tempo de **20 s** por lance.
  **Normal:** sem dica, **15 s** por lance.
  **Difícil:** sem dica, **10 s** por lance e **4 pedras**
  bloqueiam casas do tabuleiro.
- Ficar **sem saída** ou deixar o tempo do lance acabar custa
  uma vida e começa outro passeio, mantendo as casas já
  contadas para a cota. Cobrir o tabuleiro inteiro vale
  **+100** e abre um passeio novo sem custo.
- **Cota:** 20 casas (padrão) ou 32. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, casas/cota e vidas, a instrução do
  nível e o tempo com as casas do passeio (`TEMPO 19 CASA 1`).

## Adaptações declaradas

- Do original vêm o passeio do cavalo cobrindo as casas de um
  quadrado, a marcação dos lances e a proibição de lance
  inválido ou casa repetida. Aqui o quadrado é o tabuleiro
  8×8, a casa inicial é sorteada a cada passeio e o lance é
  escolhido circulando entre as casas alcançáveis marcadas,
  em vez de digitar coordenadas.
- A dica de Warnsdorff no fácil, as pedras no difícil, o
  relógio por lance, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/knights-move.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `knights-move.wav` / `knights-move.cas` | `knights-move-basic.wav` / `knights-move-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `knights-move-mono.wav` / `knights-move-mono.cas` | `knights-move-mono-basic.wav` / `knights-move-mono-basic.cas` |
| SG6 em blocos | `knights-move-sg6.wav` / `knights-move-sg6.cas` | `knights-move-sg6-basic.wav` / `knights-move-sg6-basic.cas` |

Na CG6, fundo azul, casas claras amarelas, casas visitadas e
torres verdes, cavalo, moldura da escolha e pedras vermelhos.
Na RG6, tabuleiro e torres pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `knights-move` | `$3370` |
| `knights-move-basic` | `$354E` |
| `knights-move-mono` | `$3322` |
| `knights-move-mono-basic` | `$3500` |
| `knights-move-sg6` | `$334A` |
| `knights-move-sg6-basic` | `$3528` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e casas candidatas, circula a escolha com O/P, segue
  a dica do nível fácil até fechar a cota de 20 casas pelo
  teclado, deixa o tempo do lance esgotar, além de pausa,
  cota 32, nível difícil com pedras e derrota pelo
  joystick 1:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
