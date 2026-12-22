# Decision Maker — Mark II — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 398 da frente ZX 81 - MC 1000. A pista aparece
na tela — chuva forte, prova amanhã, pneu furado — e o
jogador completa a frase “DEVO ... ?” com o cartão que
combina, antes que o tempo acabe. O oráculo responde
em frase: faça isso, não faça, tanto faz ou nem pense.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cartwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Decision Maker — Mark II**, de **Tim Hartnell**, no
  livro **Making the Most of Your ZX81** (Reston,
  **1981**), página **21**;
- o corpo da edição confere a mecânica: é o programa de
  decisão mais complexo que o simples decision maker do
  início do livro; mostra como strings formam frases
  completas no ZX81 e um uso econômico do gerador de
  números aleatórios; pede o nome do jogador, manda
  completar a frase “SHOULD I...” sem usar as palavras
  I, ME ou MINE, sorteia uma de quatro respostas em
  frase completa e pergunta se quer outra decisão.

Anti-duplicado: slug `decision-maker-mark-ii`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço, tudo junto e as grafias
`mark-2`/`mark-11` — livres. É distinto de *Decision
Maker* (Sinclair Programs, fevereiro de 1984, p. 19) e
de *Simple Decision Makers* (mesmo livro, p. 7), já
convertidos. As irmãs da 398 reivindicaram em paralelo
`debugging-your-programs`, `graphics-ride-again` e
`playing-with-strings`, sem colisão com este. A pasta
reservada `cogitado-cartwright-rat/` foi renomeada para
`decision-maker-mark-ii/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
frases e dilemas próprios em português e as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 decisões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra uma **pista** (um de 16 dilemas em
  ciclo, a partir de ponto sorteado), a frase **DEVO
  ... ?**, a bola de cristal do oráculo e **4 cartões**
  de complemento embaralhados. Só um complemento combina
  com a pista.
- **O/P** anda cartão a cartão, **A/Z** sobe/desce dois
  cartões (ou as direções do joystick 1); **M** (ou fogo)
  escolhe. Acerto mostra o veredito sorteado do oráculo
  em frase; erro ou tempo esgotado custa uma vida e
  mostra o complemento certo.
- **Nível:** fácil dá 20 s por rodada e marca o cartão
  certo com um ponto; normal dá 15 s, sem marca; difícil
  dá 10 s, com o oráculo calado.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras quando o
  veredito é “FACA ISSO!”. **Cota:** 8 decisões (padrão)
  ou 12. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa do livro é um oráculo conversacional: nome
  digitado, frase livre completada pelo jogador e
  resposta sorteada entre quatro frases. Virou partida
  solo curta: 16 dilemas próprios com pista e 4 cartões
  de complemento (um combina), veredito do oráculo
  sorteado entre quatro frases próprias em português,
  níveis, tempo, vidas, cota, pontos e bônus do padrão
  da frente. Nenhuma frase da listagem foi copiada.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/decision-maker-mark-ii.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `decision-maker-mark-ii.wav` / `decision-maker-mark-ii.cas` | `decision-maker-mark-ii-basic.wav` / `decision-maker-mark-ii-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `decision-maker-mark-ii-mono.wav` / `decision-maker-mark-ii-mono.cas` | `decision-maker-mark-ii-mono-basic.wav` / `decision-maker-mark-ii-mono-basic.cas` |
| SG6 em blocos | `decision-maker-mark-ii-sg6.wav` / `decision-maker-mark-ii-sg6.cas` | `decision-maker-mark-ii-sg6-basic.wav` / `decision-maker-mark-ii-sg6-basic.cas` |

Na CG6, fundo azul, textos e bola de cristal amarelos e
destaques vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pista,
  cartões do cursor, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `decision-maker-mark-ii` | `$30A5` |
| `decision-maker-mark-ii-basic` | `$3283` |
| `decision-maker-mark-ii-mono` | `$30C8` |
| `decision-maker-mark-ii-mono-basic` | `$32A6` |
| `decision-maker-mark-ii-sg6` | `$31B9` |
| `decision-maker-mark-ii-sg6-basic` | `$3397` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê dilema, veredito e cartões, confere que os 4
  cartões são permutação das opções com a certa na
  posição indicada, move o cursor nos quatro sentidos,
  acerta até fechar a cota de 8 pelo teclado e um acerto
  pelo joystick 1, além de Q inerte, pausa, cota 12 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
