# Star Catch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 574 da frente ZX 81 - MC 1000. Apanhe a estrela
cadente na cesta: sem tecla apertada, a cesta deriva sempre
para a direita — e encostar no lado direito da moldura faz
você explodir.

## Origem e troca declarada

O cogitado reservado da sequência era **“Talentmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Star Catch**, type-in **ZX81 16K** de **P. D. Lodge**
  (Chelmsford, Essex);
- revista ***Sinclair Programs***, **agosto de 1983**,
  página **36**, na seção ZX-81 do sumário;
- o corpo da edição confere a mecânica: apanhar a estrela
  cadente na cesta; esquerda com a tecla **1** e direita
  com a **2**; sem tecla apertada, a cesta anda
  continuamente para a direita; o jogo se passa numa área
  pequena cercada por uma moldura, e bater no lado direito
  da moldura faz o jogador explodir.

Anti-duplicado: slug `star-catch`, variante sem hífen,
título e fonte revista+edição+página foram conferidos nos
três catálogos (principal, faixa B e faixa C), em `repo/` e
em todas as pastas `sequencia-*/` das três faixas — livres,
inclusive nas pastas paralelas das sequências 573 e 574
antes de finalizar. Candidatos descartados por já estarem
convertidos sob outro título: Crazy Ballooning (= Crazy
Balloon, Sinclair Programs, dezembro de 1983), Pit with
Monsters (= Monster Pit, ZX Computing, junho/julho de
1983, p. 60), Byte Pulse (= Pulse, Sinclair Programs,
setembro de 1985) e Mind Reader (colisão com a sequência
573); Earth Attack é de Spectrum no corpo da edição. A
pasta reservada `cogitado-talentmen-apprentice-rat/` foi
renomeada para `star-catch/` logo ao decidir o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 estrelas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move a cesta (no joystick 1, esquerda/direita).
  **Sem tecla apertada, a cesta deriva para a direita**,
  como no original: corrija para a esquerda ou use o freio.
- **M** (ou fogo) **freia a deriva** por um tempo, com
  recarga mostrada na linha de informação (`FREIO OK`,
  `FREIO` ou `RECARGA`).
- Encostar na **moldura direita** explode e custa uma vida.
  A estrela cai do topo; apanhar a até 1 casa da cesta vale
  **100 pontos**. Estrela no chão ou tempo esgotado também
  custa uma vida e a rodada recomeça.
- **Cota:** 8 estrelas (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300, mais 100 por vida restante e 2 por segundo.
  O tempo da rodada é 90/75/60 segundos conforme o nível,
  que também muda a velocidade da queda e da deriva.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, estrelas/cota e vidas; as linhas
  de informação mostram estrelas e, em `RECARGA T83`, o
  estado do freio e o tempo.

## Adaptações declaradas

- A área cercada virou uma cena 20×10 com moldura nos
  quatro lados e cesta de 3 casas na fileira de baixo; a
  deriva para a direita sem tecla e a explosão na moldura
  direita são do original, com ritmo por nível.
- O freio com recarga (M/fogo), a cota de 8/12 estrelas,
  tempo por rodada, níveis, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm a estrela cadente, a cesta, a deriva e a
  moldura que explode.
- Controles do MC-1000 (O/P, M ou joystick 1), no lugar das
  teclas 1/2 do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/star-catch.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-catch.wav` / `star-catch.cas` | `star-catch-basic.wav` / `star-catch-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-catch-mono.wav` / `star-catch-mono.cas` | `star-catch-mono-basic.wav` / `star-catch-mono-basic.cas` |
| SG6 em blocos | `star-catch-sg6.wav` / `star-catch-sg6.cas` | `star-catch-sg6-basic.wav` / `star-catch-sg6-basic.cas` |

Na CG6, céu azul, estrela e textos amarelos, moldura verde
e cesta vermelha. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `star-catch` | `$2ED8` |
| `star-catch-basic` | `$30B6` |
| `star-catch-mono` | `$2EAB` |
| `star-catch-mono-basic` | `$3089` |
| `star-catch-sg6` | `$2ED2` |
| `star-catch-sg6-basic` | `$30B0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  estrela, cesta e freio, posiciona a cesta sob a estrela
  corrigindo a deriva e freia quando alinhado — fecha a
  cota de 8 estrelas pelo teclado e apanha uma pelo
  joystick 1, além de moldura, pausa, cota 12 e derrota
  empurrando a cesta na moldura direita:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
