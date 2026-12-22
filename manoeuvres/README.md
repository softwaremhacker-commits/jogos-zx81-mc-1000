# Manoeuvres — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 374 da frente ZX 81 - MC 1000. O tanque amarelo
sai da base no canto do campo minado e precisa alcançar os
postos bandeira, um a um, antes que o relógio acabe —
desviando das minas vermelhas, das árvores e da patrulha
inimiga que cruza a via do meio. O sinalizador congela a
patrulha por alguns segundos; o comboio que cruza o topo,
ao sair, bloqueia a estrada e rouba tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Traveller and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Manoeuvres**, de **David Glover**, type-in ZX81 na
  coluna *The 1K Corral* da revista *ZX Computing*,
  **agosto/setembro de 1983**, **p. 26**;
- o índice de type-ins da revista registra o programa como
  `[G/1/B]` (jogo, ZX81, BASIC), e a coluna é a de
  programas de 1K para o ZX81 — corpo da edição conferido
  por essa via, sem confundir com *Naval Manoeuvres*
  (batalha naval, outra edição e outro jogo).

Anti-duplicado: slug `manoeuvres`, título e variantes
(`manoeuvre`, `maneuvers`, `maneuver`) e a fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados na conferência do corpo das
edições: Tourist Trap, Shift e Sketchpad são programas de
ZX80 no corpo da *ZX Computing* do verão de 1982; One
Armed Bandit é ZX80 e colide com o One-Arm Bandit já
convertido; UFO já convertido; Maths Maze colide com o
Math Maze já convertido; Pit with Monsters é o Monster
Pit já convertido; Money Grabber colide com o Money
Grabba; Missile Launcher divide as páginas com o On
Target já convertido; Elephant's Graveyard já está no
conjunto como Elephants Graveyard; Calculating VAT colide
com o VAT e Cheque Book Balancer com o Checkbook Balance.
A pasta reservada `cogitado-traveller-rat/` foi renomeada
para `manoeuvres/` só após confirmar que o destino não
existia e que nenhum outro conversor da sequência
reivindicava o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 manobras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem o tanque pelo campo 20×10 (no
  joystick 1, as direções fazem o mesmo). A bandeira
  vermelha é o posto da vez: encostar nela marca o posto
  e a próxima bandeira aparece em outro lugar. Fechar
  todos os postos da manobra antes do tempo encerra a
  manobra com bônus dos segundos restantes.
- **Nível fácil:** 3 postos, 40 s, 4 minas, 3
  sinalizadores, patrulha lenta. **Normal:** 4 postos,
  35 s, 7 minas, 3 sinalizadores. **Difícil:** 5 postos,
  30 s, 10 minas, 2 sinalizadores e patrulha rápida.
- **Mina** custa uma vida e o tanque volta à base (a
  manobra recomeça); **árvore** apenas barra a passagem;
  encostar na **patrulha** que cruza a via também custa
  uma vida. Deixar o **tempo** acabar custa uma vida.
- **M** (ou fogo) lança um **sinalizador**: a patrulha
  fica congelada por 3 s, enquanto houver estoque
  (`SINAL` no painel).
- O **comboio** cruza o topo de tempos em tempos (aviso
  “COMBOIO VEM!”); ao sair do campo, bloqueia a estrada
  e rouba **5 s** do relógio.
- Posto vale **50 + 25 por nível**. **Cota:** 3 manobras
  (padrão) ou 5. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, manobras/cota e vidas, o posto
  atual e os sinalizadores (`POSTO 1/3 SIN 2`), o tempo e
  as manobras fechadas (`TEMPO 25 MAN 1`).

## Adaptações declaradas

- Do original vêm o título e o tema — manobra em campo de
  batalha em programa de 1K. O campo 20×10 com base,
  estrada, árvores, minas sorteadas fora da via da
  patrulha, postos bandeira em sequência, patrulha que
  cruza o campo, sinalizador que a congela e comboio que
  rouba tempo são a recriação declarada para o MC-1000,
  sem copiar listagem, arte ou código.
- Relógio por manobra, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente. Desenhos são próprios,
  em pt-BR sem acentos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/manoeuvres.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `manoeuvres.wav` / `manoeuvres.cas` | `manoeuvres-basic.wav` / `manoeuvres-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `manoeuvres-mono.wav` / `manoeuvres-mono.cas` | `manoeuvres-mono-basic.wav` / `manoeuvres-mono-basic.cas` |
| SG6 em blocos | `manoeuvres-sg6.wav` / `manoeuvres-sg6.cas` | `manoeuvres-sg6-basic.wav` / `manoeuvres-sg6-basic.cas` |

Na CG6, campo verde, tanque e textos amarelos, minas,
patrulha e bandeira vermelhas, estrada e árvores azuis.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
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
| `manoeuvres` | `$37BA` |
| `manoeuvres-basic` | `$3998` |
| `manoeuvres-mono` | `$3743` |
| `manoeuvres-mono-basic` | `$3921` |
| `manoeuvres-sg6` | `$3563` |
| `manoeuvres-sg6-basic` | `$3741` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê tanque/bandeira e navega por busca em largura
  desviando de minas, árvores e patrulha: espera o
  comboio cruzar e roubar tempo, lança o sinalizador e
  confere a patrulha congelada, fecha a cota de 3
  manobras pelo teclado (com mina custando vida no
  caminho), deixa o tempo esgotar, além de pausa, cota 5,
  nível difícil com 10 minas e derrota por minas pelo
  joystick 1:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
