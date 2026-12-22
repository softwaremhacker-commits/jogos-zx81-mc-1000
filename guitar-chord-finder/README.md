# Guitar Chord Finder — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 367 da frente ZX 81 - MC 1000. O violão está
deitado na tela, a luz do afinador passeia pelo braço —
e uma palheta cruza o topo para roubar seu tempo
enquanto você procura o diagrama do acorde pedido.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Guitar Chord Finder** (“Striking the Right Chord”),
  de **C. A. Read**, type-in ZX81 na ***ZX Computing***,
  **agosto/setembro de 1983**, **p. 76**;
- o índice de type-ins da revista classifica o programa
  como doméstico ZX81 em BASIC — não é type-in só de
  Spectrum nem de ZX80 — e o catálogo Sinclair Library
  lista **Guitar Chord Finder** como ZX81 16K.

Anti-duplicado: slug `guitar-chord-finder`, título e
fonte foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen (`guitar`, `chord-finder`,
`striking-the-right-chord`) — livres. A pasta reservada
`cogitado-hen-rat/` foi renomeada para
`guitar-chord-finder/` só após confirmar que o destino
não existia e que nenhum outro conversor da sequência
reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acordes), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada pede um **acorde pela cifra e pelo nome**
  (ex.: “ACORDE C / DO MAIOR”) e mostra **quatro cartões**
  embaixo com diagramas de 6 cordas, da grave para a
  aguda: **X** é corda abafada, **0** é corda solta e o
  **dígito** é a casa apertada (C = `X32010`). Um cartão
  é o certo; os outros são diagramas de acordes vizinhos
  da lista do nível. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** só acordes maiores abertos (G, C, D, A,
  E), 30 s por rodada. **Normal:** soma os menores Am, Em
  e Dm e o G7, 25 s. **Difícil:** soma A7, E7 e o F de
  pestana (`133211`), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  o diagrama certo (“ERA …”).
- A **palheta** cruza o topo de tempos em tempos (aviso
  “PALHETA VEM!”); se chegar ao fim antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acordes (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acordes/cota e vidas; o violão
  com braço, trastes, cordas e boca compõe a cena.

## Adaptações declaradas

- O buscador de acordes original virou jogo: pedido por
  cifra e nome, cartões com diagramas vizinhos, lista de
  12 acordes e nomes em pt-BR sem acentos são próprios.
  Do original vêm o tema — achar o acorde de violão no
  ZX81 — e o título. Os diagramas são as digitações
  usuais de acordes abertos, de conhecimento público.
- A palheta que rouba tempo, o relógio por rodada,
  pontos, vidas, cota e bônus são acréscimos do padrão
  da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/guitar-chord-finder.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `guitar-chord-finder.wav` / `guitar-chord-finder.cas` | `guitar-chord-finder-basic.wav` / `guitar-chord-finder-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `guitar-chord-finder-mono.wav` / `guitar-chord-finder-mono.cas` | `guitar-chord-finder-mono-basic.wav` / `guitar-chord-finder-mono-basic.cas` |
| SG6 em blocos | `guitar-chord-finder-sg6.wav` / `guitar-chord-finder-sg6.cas` | `guitar-chord-finder-sg6-basic.wav` / `guitar-chord-finder-sg6-basic.cas` |

Na CG6, fundo azul, corpo do violão vermelho, trastes
verdes, cordas amarelas e vermelhas e cartões amarelos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos e os cartões em fonte de blocos
3×5.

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
| `guitar-chord-finder` | `$344B` |
| `guitar-chord-finder-basic` | `$3629` |
| `guitar-chord-finder-mono` | `$33DA` |
| `guitar-chord-finder-mono-basic` | `$35B8` |
| `guitar-chord-finder-sg6` | `$32F1` |
| `guitar-chord-finder-sg6-basic` | `$34CF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere boca, cordas, corpo e
  trastes na grade, espera a palheta cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acordes pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick
  1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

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
