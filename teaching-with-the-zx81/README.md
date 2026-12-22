# Teaching with the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 629 da frente ZX 81 - MC 1000. Sala de aula com
estante, quadro-negro e um ZX81 na mesa: responda à conta do
quadro antes que o apagador cruze a sala e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Berthoud Men /
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Teaching with the ZX81**, artigo de **Eric Deeson**;
- revista ***SYNC***, volume **2**, número **5**, edição de
  **setembro/outubro de 1982**, página **34**, seção
  SYNC in the Classroom;
- o corpo da edição confere o tema: panorama do ensino com o
  ZX81 na Inglaterra; o grupo EZUG (Educational ZX80/1 Users'
  Group) fez uma celebração tripla em janeiro — um ano de
  atividade, o assinante número mil do boletim bimestral e o
  lançamento dos primeiros 14 programas educacionais para
  ZX81.

Anti-duplicado: slug `teaching-with-the-zx81`, título,
variantes de grafia/slug com e sem hífen e fonte
revista+edição+página foram conferidos no catálogo
(`CATALOGO-ZX81.md`), em `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 629 e 630 — livres.
Candidato descartado por colisão: **Rounding Off with
Conditional Tests**, da mesma edição da *SYNC* (p. 69), já
convertido na sequência 330 como `rounding-off`;
**House of Horrors**, da mesma edição, é só ZX80 no índice
da revista, sem edição ZX81 confirmada. A pasta reservada
`cogitado-berthoudmen-apprentice-rat/` foi renomeada para
`teaching-with-the-zx81/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir do título e da descrição pública do
artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada pergunta aparece no alto, sobre o **quadro-negro**,
  entre a estante e o ZX81 da mesa, com o **professor**
  andando entre os dois e **quatro cartões numéricos**
  embaixo: um certo e três errados. **O/P** e **A/Z** movem
  o cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** somas e subtrações (7+5, 14-6, 17-9…),
  30 s por pergunta. **Normal:** multiplicações e divisões
  (6X7, 56/7, 72/8…), 25 s. **Difícil:** fatos do artigo do
  EZUG (quantos programas, número do assinante, celebração
  tripla, anos do grupo, meses do boletim, página na SYNC),
  20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- O **apagador** cruza o topo de tempos em tempos (aviso
  “APAGADOR VEM!”); se chegar ao ZX81 da mesa antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pergunta
  e o tempo com a nota (`TEMPO 25 NOTA 2`).

## Adaptações declaradas

- O artigo é um panorama do ensino com ZX81, sem listagem de
  jogo: o quiz de sala de aula é criação desta conversão,
  com perguntas próprias em pt-BR sem acentos (6 por nível,
  18 no total) e cartões errados gerados a partir da
  resposta (+1, −1, +2; +100, −100, +10 na do assinante
  mil). Do original vêm o tema da sala de aula com ZX81 e,
  no nível difícil, os fatos do EZUG narrados no artigo
  (14 programas, assinante 1000, celebração tripla, 1 ano,
  boletim de 2 meses, p. 34).
- O apagador que rouba tempo, o relógio por pergunta,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/teaching-with-the-zx81.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `teaching-with-the-zx81.wav` / `teaching-with-the-zx81.cas` | `teaching-with-the-zx81-basic.wav` / `teaching-with-the-zx81-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `teaching-with-the-zx81-mono.wav` / `teaching-with-the-zx81-mono.cas` | `teaching-with-the-zx81-mono-basic.wav` / `teaching-with-the-zx81-mono-basic.cas` |
| SG6 em blocos | `teaching-with-the-zx81-sg6.wav` / `teaching-with-the-zx81-sg6.cas` | `teaching-with-the-zx81-sg6-basic.wav` / `teaching-with-the-zx81-sg6-basic.cas` |

Na CG6, sala azul, quadro-negro e ZX81 amarelos, estante e
chão verdes, professor e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `teaching-with-the-zx81` | `$332F` |
| `teaching-with-the-zx81-basic` | `$350D` |
| `teaching-with-the-zx81-mono` | `$32BE` |
| `teaching-with-the-zx81-mono-basic` | `$349C` |
| `teaching-with-the-zx81-sg6` | `$32C2` |
| `teaching-with-the-zx81-sg6-basic` | `$34A0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o apagador cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
