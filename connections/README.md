# Connections — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 351 da frente ZX 81 - MC 1000. Painel de
ligações: trace o fio de cada terminal até o par da
mesma letra, sem cruzar outro fio nem outro terminal —
cruzar dá curto, e três curtos tiram uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and
the Pig”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Connections**, type-in **ZX81** de
  **Philip Jennings**;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1985**, página **52** (o índice
  de type-ins da revista marca o programa como jogo
  ZX81 em BASIC).

Anti-duplicado: slug `connections`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres
(Colourthello, da mesma revista, é Spectrum, e
Ganeymede II já foi convertido como Xylenium Search;
nenhum dos dois foi usado. Compac, cogitado nesta
sequência, já estava reivindicado por outro conversor
e foi abandonado). A pasta reservada
`cogitado-goat-pig/` foi renomeada para `connections/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 painéis), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o cursor para esquerda/direita e **A/Z**
  para cima/baixo (ou direções do joystick 1), dentro do
  painel 8×8. **M** (ou fogo) sobre um terminal
  **começa o fio** daquele par (letra A–E); andando, o
  fio é traçado célula a célula até chegar ao terminal
  da mesma letra, o que fecha a ligação.
- O fio **não cruza** outro fio nem outro terminal:
  tentar entrar numa dessas células é **curto** — o
  cursor não anda e o contador de curtos sobe. Com
  **3 curtos** no painel, perde-se uma vida e o painel
  recomeça; o mesmo acontece se o **tempo** acabar.
- **Voltar** sobre o próprio fio apaga o trecho;
  **M** com fio em curso **cancela** o fio inteiro;
  **M** sobre o terminal de uma ligação pronta
  **desliga** essa ligação (para refazer o caminho).
- **Pontos:** célula de fio vale 5, ligação fechada
  vale 100, painel completo vale 150 mais 2 por segundo
  que sobrou. Cancelar ou desligar devolve os pontos
  do fio.
- **Nível:** no fácil são 3 pares e 120 segundos; no
  normal, 4 pares e 90 segundos; no difícil, 5 pares e
  75 segundos. O desenho do painel espelha a cada
  rodada.
- **Cota:** 3 painéis (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, painéis/cota e vidas; as
  linhas de informação mostram ligações feitas, curtos
  (`LIG 1/4 CURTO 1`) e tempo e fio em curso
  (`TEMPO 85 FIO B`).

## Adaptações declaradas

- Painel 8×8 com pares de terminais por letra, fio
  traçado célula a célula, curtos, tempo, pontos, vidas
  e cota de 3/5 painéis — acréscimos do padrão da frente
  para partida solo curta. Do título vem a ideia de
  ligar os pares sem cruzar os fios.
- Na RG6 monocromática, cada fio tem um desenho próprio
  (cruz, barra, cruz com miolo, diagonal, cantos) além
  da letra nos terminais; na SG6, o par se reconhece
  pela cor e pela posição do furo no terminal.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no
  lugar das teclas do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/connections.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `connections.wav` / `connections.cas` | `connections-basic.wav` / `connections-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `connections-mono.wav` / `connections-mono.cas` | `connections-mono-basic.wav` / `connections-mono-basic.cas` |
| SG6 em blocos | `connections-sg6.wav` / `connections-sg6.cas` | `connections-sg6-basic.wav` / `connections-sg6-basic.cas` |

Na CG6, campo verde, terminais e fios amarelos, azuis
e vermelhos por par, textos amarelos e vermelhos. Na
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
| `connections` | `$397F` |
| `connections-basic` | `$3B5D` |
| `connections-mono` | `$3B14` |
| `connections-mono-basic` | `$3CF2` |
| `connections-sg6` | `$39BC` |
| `connections-sg6-basic` | `$3B9A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o painel e planeja os fios por busca de caminho
  (ordem dos pares e direções de busca) — fecha a cota
  de 3 painéis pelo teclado e um painel pelo joystick 1,
  além de traçar/apagar/cancelar fio, curto, metade com
  vida extra, pausa, cota 5 e derrota por três curtos
  em cada vida:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
- Pasta completa com 40 itens.
