# Capitals of the World — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 343 da frente ZX 81 - MC 1000. O país aparece na
tela, o balão da volta ao mundo sobe com o tempo e a
turbulência rouba seus segundos: qual é a capital?

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca, ele foi substituído por um clássico ZX81
confirmado ainda não convertido. O primeiro substituto
cogitado, **Along the Wire**, foi abandonado sem tocar no
trabalho alheio quando outro conversor da mesma sequência
o reivindicou (a pasta reservada `cogitado-cat-wolf/` se
perdeu nessa colisão de slug); o substituto final é:

- **Capitals of the World**, de **Tim Hartnell**, type-in
  para **ZX81**;
- publicado na ***ZX Computing*** de **outubro/novembro de
  1982**, **p. 118**, na seção “Computer Aided
  Instruction”; o índice de type-ins da revista o registra
  como programa educativo ZX81 em BASIC, conferindo título,
  autor, edição, página e máquina no corpo da edição
  (outros programas da mesma edição são Spectrum ou ZX80 e
  não foram usados).

Anti-duplicado: slug `capitals-of-the-world`, título e
fonte foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. A pasta de destino foi criada só
após confirmar que não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 capitais), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra **CAPITAL DE <PAÍS>?** e o tempo, com
  o balão subindo entre nuvens e um pássaro cruzando o
  topo.
- A resposta vai em **quatro cartões** com capitais do
  mesmo nível. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** capitais famosas (Paris, Londres,
  Madrid…), 30 s por país. **Normal:** capitais do mundo
  (Tóquio, Cairo, Nairóbi…), 25 s. **Difícil:** capitais
  raras (Riga, Tallinn, Mascate…), 20 s.
- Acertar vale **25 + 10 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  capital certa (“ERA ROMA”).
- A **turbulência** cruza a tela de tempos em tempos
  (aviso “TURBULENCIA!”); se atravessar antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 capitais certas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante — e a
  volta ao mundo se completa.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, capitais/cota e vidas, o país e
  o tempo.

## Adaptações declaradas

- Do original vêm o tema educativo e a pergunta pela
  capital do país. O balão da volta ao mundo, as nuvens, o
  pássaro e o chão são a encenação desta conversão.
- A resposta digitada vira quatro cartões de capitais do
  mesmo nível, sem repetir o país da rodada anterior.
- A turbulência que rouba tempo, o relógio por país,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente. Nomes em português, sem acentos, curtos para
  caber nos cartões.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/capitals-of-the-world.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `capitals-of-the-world.wav` / `capitals-of-the-world.cas` | `capitals-of-the-world-basic.wav` / `capitals-of-the-world-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `capitals-of-the-world-mono.wav` / `capitals-of-the-world-mono.cas` | `capitals-of-the-world-mono-basic.wav` / `capitals-of-the-world-mono-basic.cas` |
| SG6 em blocos | `capitals-of-the-world-sg6.wav` / `capitals-of-the-world-sg6.cas` | `capitals-of-the-world-sg6-basic.wav` / `capitals-of-the-world-sg6-basic.cas` |

Na CG6, céu verde, nuvens e letra amarelas, balão e
pássaro vermelhos, estrelas azuis. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `capitals-of-the-world` | `$3861` |
| `capitals-of-the-world-basic` | `$3A3F` |
| `capitals-of-the-world-mono` | `$37FF` |
| `capitals-of-the-world-mono-basic` | `$39DD` |
| `capitals-of-the-world-sg6` | `$3609` |
| `capitals-of-the-world-sg6-basic` | `$37E7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere o país e o balão na grade,
  espera a turbulência cruzar e roubar tempo, acerta
  capitais, erra de propósito, fecha a cota de 6 capitais
  pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
