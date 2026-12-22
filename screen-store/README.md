# Screen Store — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 542 da frente ZX 81 - MC 1000. A rotina que
guardava a tela do ZX81 vira jogo de memória: veja a tela
de 40 casas, guarde os sinais na cabeça e, quando algumas
casas mudarem, restaure a tela original antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Lincolnmen
Apprentice Rat"** (série Apprentice Rat). Não foi
localizada edição ZX81/TS1000 confirmada desse título nas
buscas — sem jogo ZX81 localizado com esse título. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Screen Store**, utilitário ZX81 de **Winfried
  Steinmuller**, na matéria **Toolbox Trio**, revista
  ***ZX Computing***, edição de **agosto/setembro de
  1984**, **p. 16**;
- o corpo da edição confere: a matéria apresenta três
  utilitários e diz "All three for the ZX81" — o ON
  GOTO/GOSUB de Mark Wenham e as rotinas Store e Move de
  Steinmuller, não de Spectrum nem de ZX80. A rotina
  Screen Store copia a tela inteira (22 linhas × 32
  colunas do D-FILE) para a string `A$` de 704
  caracteres, em código de máquina rápido, contra os
  cerca de 20 segundos da versão em BASIC mostrada na
  mesma página.

Anti-duplicado: slug `screen-store`, título e fonte
revista+edição+página (ZX Computing, agosto/setembro de
1984, p. 16) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen e as pastas paralelas da sequência 542 —
livres. Candidatos descartados na varredura do sumário de
type-ins da ZX Computing: Biorhythm Calculator (variante
do Biorhythms já convertido), Maths Maze, Micromouse,
Money Grabber, Quadratic Formulae, Resistor Colour Code,
Shoot-Out e Sinclair Snooker (variantes já convertidas
Math Maze, Micro Mouse, Money Grabba/Moneygrabber,
Quadratic Equations, Resistor, Shootout e Snooker), além
de Tourist Trap e Wise Moves (não são ZX81 no corpo da
edição). A pasta reservada
`cogitado-lincolnmen-apprentice-rat/` foi renomeada para
`screen-store/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 telas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada tela é uma grade **8×5 = 40 casas** com **4 sinais**
  (quadrado, cruz, duas barras e losango). Primeiro vem a
  fase **GUARDE A TELA!**: memorize os sinais; **M** (ou
  fogo) pula a observação quando já guardou.
- Depois, na fase **RESTAURE A TELA!**, algumas casas
  aparecem com o sinal trocado. **O/P/A/Z** (ou as direções
  do joystick 1) move a moldura do cursor e **M** (ou fogo)
  troca o sinal da casa, girando pelos 4. Restaurar as 40
  casas iguais às guardadas fecha a tela; o jogo não diz
  quais casas estão erradas — é a memória que manda.
- **Nível:** fácil observa 10 s, restaura em 60 s com 8
  casas mudadas e sem falhas; normal observa 7 s, restaura
  em 45 s com 12 casas mudadas e uma **falha** que muda
  uma casa a cada 20 s; difícil observa 5 s, restaura em
  30 s com 16 casas mudadas e falha a cada 12 s. Cada tela
  seguinte muda uma casa a mais (até 24). Tempo esgotado
  custa uma vida.
- Tela restaurada vale 200 pontos, mais 5 por segundo
  restante e 10 por tela da sequência. **Cota:** 4 telas
  (padrão) ou 6. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, telas/cota e vidas; a linha de
  informação mostra tela, tempo e sequência
  (`TELA1 T56 SEQ0`).

## Adaptações declaradas

- O original é um utilitário que guarda a tela numa
  string; virou partida solo curta de memória: a tela
  guardada é a grade 8×5 de sinais, as casas mudadas são o
  que a restauração precisa corrigir, e níveis, tempo,
  falhas, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o título, o tema de
  guardar/restaurar a tela e a ideia de copiar a tela
  inteira de uma vez.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/screen-store.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `screen-store.wav` / `.cas` | `screen-store-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `screen-store-mono.wav` / `.cas` | `screen-store-mono-basic.wav` / `.cas` |
| SG6 em blocos | `screen-store-sg6.wav` / `.cas` | `screen-store-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, grade azul, sinais amarelos,
vermelhos e verdes e moldura do cursor amarela. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos; o quarto sinal é a casa azul vazia.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as casas alteradas da grade 8×5
  (sinal ou moldura do cursor) e as linhas de placar
  mudadas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `screen-store` | `$31AA` |
| `screen-store-basic` | `$3388` |
| `screen-store-mono` | `$31AA` |
| `screen-store-mono-basic` | `$3388` |
| `screen-store-sg6` | `$334C` |
| `screen-store-sg6-basic` | `$352A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a tela guardada e a atual, pula a observação, move a
  moldura, troca sinais e restaura as telas até cumprir a
  cota de 4 pelo teclado (com vida extra na metade) e uma
  tela pelo joystick 1, além de nível, cota 6, pausa,
  recomeço e derrota por tempo:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
