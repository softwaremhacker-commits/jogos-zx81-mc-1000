# Arithmetic Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 316 da frente ZX 81 - MC 1000. Três corredores
na pista e uma soma no alto da tela: escolha o cartão com
o resultado certo para avançar uma casa — antes que Ana e
Bia, que correm no relógio, cruzem a linha de chegada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pine and the
Bramble”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Arithmetic Race**, de **Janet Whittaker**, type-in
  para o **ZX81 16K**;
- revista ***Sinclair User***, **nº 7, outubro de 1982**,
  página **29**, na seção *Program Printout* (pp. 27–34);
- o corpo da edição confere a mecânica: jogo educativo
  para três crianças aprenderem a somar correndo uma
  contra a outra pela tela; cada resposta certa avança o
  asterisco do jogador uma casa, até cruzar a tela.

Anti-duplicado: slug `arithmetic-race`, título, autora e
fonte revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Arithmetic
Series Quiz** e **Arithmetic with a Smile**, já convertidos,
são outros títulos, da revista SYNC. Na mesma edição,
Minefields, Ferry, Fisherman, Battleships e Calendar já
foram convertidos em outras versões. A pasta reservada
`cogitado-pine-bramble/` foi renomeada para
`arithmetic-race/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra uma **soma** no alto e **quatro
  cartões de resposta** embaixo: um certo e três errados.
  **O/P** e **A/Z** movem o cursor entre os cartões e
  **M** (ou fogo) confirma. No joystick 1, as direções e
  o fogo fazem o mesmo.
- **Nível fácil:** parcelas de 2 a 9, 30 s por soma.
  **Normal:** parcelas até 19, como no original, 25 s.
  **Difícil:** parcelas de 15 a 49, 20 s.
- Acertar avança o seu corredor **uma casa** e vale
  **50 + 25 por nível + segundos restantes**; errar ou
  deixar o tempo acabar custa uma vida e mostra o
  resultado (“ERA …”).
- **Ana e Bia** avançam uma casa, alternadas, no relógio:
  a cada 20 s no fácil, 15 s no normal e 10 s no difícil.
  Se uma rival cruzar a chegada antes de você, custa uma
  vida e as rivais voltam ao início.
- **Cota:** 8 acertos (padrão) ou 12 — é a linha de
  chegada. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  da soma traz o tempo e a posição das rivais
  (`T25 ANA1 BIA0`).

## Adaptações declaradas

- Do original vêm a corrida de somas a três, o avanço de
  uma casa por acerto e as parcelas até 19 do nível
  normal. Aqui um jogador corre contra duas rivais
  controladas pelo relógio (Ana e Bia), em vez de três
  crianças no mesmo teclado.
- A resposta é escolhida entre quatro cartões, em vez de
  digitada; os cartões errados são o resultado ±1 e +10.
- Relógio por soma, avanço das rivais, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/arithmetic-race.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arithmetic-race.wav` / `arithmetic-race.cas` | `arithmetic-race-basic.wav` / `arithmetic-race-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arithmetic-race-mono.wav` / `arithmetic-race-mono.cas` | `arithmetic-race-mono-basic.wav` / `arithmetic-race-mono-basic.cas` |
| SG6 em blocos | `arithmetic-race-sg6.wav` / `arithmetic-race-sg6.cas` | `arithmetic-race-sg6-basic.wav` / `arithmetic-race-sg6-basic.cas` |

Na CG6, céu azul, nuvens e pistas amarelas, grama verde,
você em amarelo e as rivais em vermelho, com a chegada
quadriculada. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos e os cartões em fonte de
blocos 3×5.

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
| `arithmetic-race` | `$3360` |
| `arithmetic-race-basic` | `$353E` |
| `arithmetic-race-mono` | `$32EF` |
| `arithmetic-race-mono-basic` | `$34CD` |
| `arithmetic-race-sg6` | `$3341` |
| `arithmetic-race-sg6-basic` | `$351F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê cursor/cartão certo, espera a rival avançar no
  relógio, acerta e erra de propósito, fecha a cota de
  8 acertos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 12, nível difícil e derrota pelo joystick
  1:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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
