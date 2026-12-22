# Cribboard — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 329 da frente ZX 81 - MC 1000. Corrida de pinos
no tabuleiro de cribbage: escolha a mão certa a cada turno
e feche os 121 antes do pino B — sem nunca tirar o
impossível 19.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Thieves and
the Cock”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Cribboard**, type-in **ZX81 16K** de **M. J. Bennett**;
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, página **20**;
- o corpo da edição confere a mecânica: sistema de placar
  para partidas de cribbage, com o tabuleiro exibido e o
  furo do pino apagado na posição do jogador, total
  numérico e placar de partidas; pergunta se a partida é
  *bust* ou *no-bust* (fechar exatamente em 121 ou não);
  cada lançamento vale no máximo **29**, o **19** é
  impossível e não é aceito, lança-se pela letra do
  jogador (**A** ou **B**) seguida do valor, e o primeiro
  a **121** ou mais vence.

Anti-duplicado: slug `cribboard`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Cribbage**
já convertido é outro jogo (a partida de cartas, não o
tabuleiro de placar). Candidatos descartados na conferência
do corpo das edições: Cover the Box (Sinclair Programs,
julho/agosto de 1982, p. 42) é o Shut the Box já convertido;
Wizard Wiz e Stopwatch (maio/junho de 1982) são programas de
ZX80 no corpo; Skittles e Climber (setembro/outubro de 1982)
já foram convertidos com esses títulos; Paintpad, Clearance
e Generate, da mesma edição, são programas de Spectrum;
Alphabet Sort já foi convertido como Alphabetical Sorting,
p. 46. A pasta reservada `cogitado-thieves-cock/` foi
renomeada para `cribboard/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Você é o pino **A** (trilha de cima); o computador é o
  pino **B** (trilha de baixo). A cada turno são oferecidas
  **4 mãos** com valores na linha de informação; **O/P** (ou
  **A/Z**) escolhe a mão e **M** (ou fogo) joga: o pino A
  avança esse valor e o B responde com a mão dele. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Mão vale no máximo **29** e o **19 nunca sai**, como no
  original. Jogar a mão vale 10 pontos por casa avançada;
  a mão perfeita de **29** dá bônus de 100. Quando faltam
  29 ou menos, uma das mãos é exatamente o que falta —
  ache-a para fechar.
- **Nível fácil** é o *no-bust*: 121 ou mais fecha a
  partida. **Normal e difícil** são o *bust*: só o **121
  exato** fecha, e o excesso faz o pino voltar o que passou.
  O B fica mais forte e o relógio do turno mais curto nos
  níveis altos (25/20/15 segundos); se o relógio esgotar,
  a vez passa ao B sem você jogar.
- Fechar a partida vale 500 mais 5 por segundo restante do
  turno; o B fechar custa uma vida. **Cota:** 2 partidas
  (padrão) ou 3. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; as linhas
  de informação mostram os pinos e a regra (`A 40 B 22
  LIVRE` ou `EXATO`) e as mãos com o relógio (`27 20 25 7
  T24`).

## Adaptações declaradas

- O placar do original virou corrida de pinos solo: o
  jogador A enfrenta o B do computador, escolhendo entre 4
  mãos sorteadas a cada turno, em vez de só lançar valores
  de uma partida de cartas externa. A opção *bust/no-bust*
  do original virou o nível (fácil livre, normal/difícil
  exato com retorno do excesso).
- Relógio do turno, cota de 2/3 partidas, vidas, pontos e
  bônus são acréscimos do padrão da frente para partida
  solo curta. Do original vêm o tabuleiro de furos com os
  pinos A e B, o teto de 29 por mão, o 19 impossível, o
  fechamento em 121 e o placar de partidas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cribboard.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cribboard.wav` / `cribboard.cas` | `cribboard-basic.wav` / `cribboard-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cribboard-mono.wav` / `cribboard-mono.cas` | `cribboard-mono-basic.wav` / `cribboard-mono-basic.cas` |
| SG6 em blocos | `cribboard-sg6.wav` / `cribboard-sg6.cas` | `cribboard-sg6-basic.wav` / `cribboard-sg6-basic.cas` |

Na CG6, fundo azul, tabuleiro e pino B vermelhos, furos e
trilhos verdes, mãos e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `cribboard` | `$3291` |
| `cribboard-basic` | `$346F` |
| `cribboard-mono` | `$3233` |
| `cribboard-mono-basic` | `$3411` |
| `cribboard-sg6` | `$3182` |
| `cribboard-sg6-basic` | `$3360` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  escolhe a melhor mão (a exata quando faltam 29 ou menos)
  — fecha a cota de 2 partidas pelo teclado no fácil e uma
  partida pelo joystick 1 no normal exato, além de escolha
  O/P/A/Z, mão jogada com resposta do B, pausa, cota 3 e
  derrota no difícil jogando a pior mão até o B fechar três
  vezes:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
