# Spy Time — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 375 da frente ZX 81 - MC 1000. Você é o espião de
plantão no posto de rádio: cada mensagem chega codificada,
com o número da chave, e você escolhe a tradução certa entre
quatro cartões, antes que a patrulha cruze a rua e roube seu
tempo. Decifrar a cota de mensagens cumpre a missão.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Man and the
Rat"** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Spy Time**, type-in **ZX81** de codificar e decodificar
  mensagens com número-chave;
- publicado na ***ZX Computing***, **agosto/setembro de
  1982**, **p. 74**;
- o corpo da edição confirma a máquina: "the following
  program for the ZX81" ajuda a levar mensagens de e para
  território inimigo, com exemplos de chave 193 e 192 e
  mensagem de até 32 letras, adaptado de programa ZX80 do
  livro *Stretching Your ZX81 or ZX80 to its Limit* — ou
  seja, há edição ZX81 confirmada, não é só o ZX80.

Anti-duplicado: slug `spy-time`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
`spy time`, `spy-time` e `spytime` — livres (**Spyplane**, de
outra fonte, é jogo distinto). Candidatos descartados:
**Shift** (ZX Computing, verão de 1982, p. 103) e **Sketchpad**
(idem, p. 90) são ZX80 no corpo da edição, e
**3-Dimensional Cubes** já foi convertido como
**Three-Dimensional Cubes** (dezembro de 1982/janeiro de
1983, p. 37). A pasta reservada `cogitado-man-rat/` foi
renomeada para `spy-time/` só após confirmar que o destino
não existia; nenhum outro conversor da sequência 375
reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública
(codificar/decodificar com número-chave), com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 mensagens), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra a **palavra codificada** (`COD:...`) e o
  **número da chave** (`CHAVE 3 TEMPO 30`), com o posto de
  rádio no centro, entre a colina e a casa segura, o **agente**
  andando na rua e **quatro cartões** embaixo: uma tradução
  certa e três de outras palavras do nível. Para decifrar,
  volte cada letra do código o número de casas da chave
  (ex.: código `SRQWH` com chave 3 é `PONTE`). **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** chave 1–5, palavra de 5 letras (PONTE,
  FAROL, CHAVE, SINAL, TORRE, BOLSA), 30 s por mensagem.
  **Normal:** chave 6–15, 6 letras (AGENTE, CODIGO, ESCUTA,
  PERIGO, VALISE, JANELA), 25 s. **Difícil:** chave 16–25,
  7 letras (SEGREDO, ANTENAS, BILHETE, CORREIO, DESTINO,
  PACOTES) e o sinal do posto piscando, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra certa ("ERA …").
- A **patrulha** cruza o topo de tempos em tempos (aviso
  "PATRULHA VEM!"); se chegar à casa segura antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 mensagens (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — missão cumprida.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, mensagens/cota e vidas, o código e
  a chave com o tempo (`CHAVE 3 TEMPO 30`).

## Adaptações declaradas

- Do original vêm o título, o tema de espionagem e a ideia de
  codificar/decodificar mensagens com número-chave na
  plataforma ZX81. A cifra virou deslocamento de letras pela
  chave (1–25, em vez da faixa 0–193 do original) sobre uma
  palavra por rodada, com quatro cartões de tradução; posto
  de rádio, agente, patrulha que rouba tempo, relógio por
  mensagem, pontos, vidas, cota e bônus são
  recriação/adaptação declarada no padrão da frente, com
  desenhos e textos próprios em pt-BR sem acentos (6 palavras
  por nível, 18 no total; cartões errados são outras palavras
  do mesmo nível).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/spy-time.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spy-time.wav` / `spy-time.cas` | `spy-time-basic.wav` / `spy-time-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spy-time-mono.wav` / `spy-time-mono.cas` | `spy-time-mono-basic.wav` / `spy-time-mono-basic.cas` |
| SG6 em blocos | `spy-time-sg6.wav` / `spy-time-sg6.cas` | `spy-time-sg6-basic.wav` / `spy-time-sg6-basic.cas` |

Na CG6, noite azul, posto e cartões amarelos, patrulha e
cursor vermelhos, colina e chão verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `spy-time` | `$350B` |
| `spy-time-basic` | `$36E9` |
| `spy-time-mono` | `$349A` |
| `spy-time-mono-basic` | `$3678` |
| `spy-time-sg6` | `$349E` |
| `spy-time-sg6-basic` | `$367C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a faixa da chave em cada
  nível, espera a patrulha cruzar e roubar tempo, acerta e
  erra de propósito, fecha a cota de 6 mensagens pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
