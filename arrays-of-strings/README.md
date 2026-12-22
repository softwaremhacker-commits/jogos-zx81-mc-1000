# Arrays of Strings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 400 da frente ZX 81 - MC 1000. Um array de
textos vira caça-níquel: `DIM B$(6,5)` guarda seis
frutas de até cinco letras — SINO, LIMAO, CEREJ, BANAN,
UVA e MACA, com cereja e banana cortadas em cinco,
como manda o último índice do DIM. Três rolos giram
mostrando membros do array; trave cada um na hora
certa e pare três iguais para o jackpot.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Butchers
Apprentice and the Rat”** (conto/fábula clássica). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente, ele
foi substituído por um capítulo ZX81 confirmado ainda
não convertido:

- **Arrays of Strings**, capítulo 26 do livro
  **ZX81 BASIC Book**, de **Robin Norman** (Newnes,
  **1982**), páginas **91-94**;
- o corpo da edição confere a mecânica: `DIM B$(7,5)`
  reserva sete textos de cinco letras, o último índice
  fixa o tamanho máximo de cada membro e texto maior é
  cortado sem erro (ELEPHANT vira ELEPH); índice extra
  tira uma letra ou fatia do membro; o exercício 26.2
  pede o caça-níquel com um array de seis frutas, três
  sorteios na tela e jackpot com três iguais.

Anti-duplicado: slug `arrays-of-strings`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres.
As irmãs da 400 reivindicaram em paralelo
`a-little-punctuation-works-wonders`,
`anyone-can-make-a-mistake` e `what-a-friendly-machine`,
sem colisão com este. A pasta reservada
`cogitado-butchers-apprentice-rat/` foi renomeada para
`arrays-of-strings/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 jackpots), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada tentativa põe os **3 rolos girando** entre as
  seis frutas do array. **O/P** (ou **A/Z**) escolhe o
  rolo, **M** trava o rolo escolhido — ou as direções e
  o fogo do joystick 1. Rolo travado ganha faixa da cor
  da fruta e a escolha salta para o próximo rolo livre.
- **Três iguais é jackpot** e conta para a cota; **um
  par** vale 50 pontos e não custa vida; **três
  diferentes** ou o tempo esgotado custa uma vida. A
  faixa de seis barras mostra os membros do array e
  acende a fruta do rolo escolhido.
- **Nível:** fácil gira os rolos devagar e dá 60 s por
  tentativa; normal gira mais rápido e dá 45 s; difícil
  gira rápido e dá 30 s.
- Jackpot vale 200 pontos, mais 2 por segundo restante
  e 20 por acerto da sequência. **Cota:** 6 jackpots
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, jackpots/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD1 T58 SEQ0`).

## Adaptações declaradas

- O capítulo do livro é um tutorial de arrays de textos
  com exercícios; virou partida solo curta: o exercício
  do caça-níquel é a mecânica central, com os rolos
  girando para o jogador travar na hora certa (no livro
  os três sorteios são aleatórios), nomes cortados em
  cinco letras como no DIM, faixa do array, níveis,
  tempo, vidas, cota, pontos e bônus do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/arrays-of-strings.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arrays-of-strings.wav` / `arrays-of-strings.cas` | `arrays-of-strings-basic.wav` / `arrays-of-strings-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arrays-of-strings-mono.wav` / `arrays-of-strings-mono.cas` | `arrays-of-strings-mono-basic.wav` / `arrays-of-strings-mono-basic.cas` |
| SG6 em blocos | `arrays-of-strings-sg6.wav` / `arrays-of-strings-sg6.cas` | `arrays-of-strings-sg6-basic.wav` / `arrays-of-strings-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o rolo que mudou de fruta, as
  linhas de estado e o placar são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `arrays-of-strings` | `$301D` |
| `arrays-of-strings-basic` | `$31FB` |
| `arrays-of-strings-mono` | `$3038` |
| `arrays-of-strings-mono-basic` | `$3216` |
| `arrays-of-strings-sg6` | `$3100` |
| `arrays-of-strings-sg6-basic` | `$32DE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as frutas dos rolos, trava par sem perder vida,
  acerta jackpots até fechar a cota de 6 pelo teclado e
  um jackpot pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota com três diferentes:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
