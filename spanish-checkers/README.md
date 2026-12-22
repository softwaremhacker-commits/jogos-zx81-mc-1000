# Spanish Checkers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 377 da frente ZX 81 - MC 1000. Damas espanholas
8×8 contra o computador: o homem só anda e captura para a
frente, a captura é obrigatória e encadeada, e a dama é
voadora — anda e captura a qualquer distância na diagonal.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Baker and the
Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título — é conto/fábula clássica. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Spanish Checkers**, type-in **ZX81 16K**;
- revista ***ZX Computing***, edição de **dezembro de
  1982/janeiro de 1983**, página **106** (“Board Games For
  Your Computer — Spanish and Corner Chequers”);
- o corpo da edição confere: dois jogos de tabuleiro com
  tela cheia para o ZX81 16K, com a listagem
  `REM SPANISH CHECKERS`.

Anti-duplicado: slug `spanish-checkers`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `spanish`/`chequers`/`checkers` — livres. Corner
Checkers, já convertido, é outro jogo da mesma matéria.
Candidato descartado no corpo da mesma edição: Snakes Alive
In Outer Space é programa de Spectrum, apesar do sumário.
A pasta reservada `cogitado-baker-rat/` foi renomeada para
`spanish-checkers/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada do título e das regras clássicas das
damas espanholas, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** (ou direções do joystick 1) movem o cursor;
  **M** (ou fogo) seleciona a sua peça e depois o destino.
  Os destinos legais da peça selecionada ganham um ponto;
  selecionar de novo a mesma peça cancela. Lance ilegal é
  recusado com aviso.
- **Regras espanholas:** 12 peças por lado nas casas
  escuras; o homem anda uma casa na diagonal **só para a
  frente** e também **só captura para a frente**, saltando
  a peça vizinha para a casa vazia logo atrás. A captura é
  **obrigatória**: havendo captura, nenhum lance quieto é
  aceito, e a cadeia continua com a mesma peça enquanto
  houver novo salto. Quem chega à última fileira vira
  **dama voadora** e o lance termina aí; a dama anda e
  captura a qualquer distância na diagonal, pousando em
  qualquer casa livre além da peça saltada.
- Vence a partida quem capturar todas as peças do rival ou
  deixá-lo sem lance legal. Capturar vale 50 pontos (80 se
  for dama), promover vale 30 e vencer a partida vale 500
  mais 5 por lance restante do limite.
- **Nível (A):** no fácil a CPU sorteia o lance; no normal
  é gulosa (material, promoção e avanço); no difícil também
  evita lance que entregue captura. O **limite de lances**
  por partida é 70/60/50 conforme o nível; estourado o
  limite, vence quem tiver mais material (homem 1, dama 3)
  e o empate conta como derrota.
- **Cota:** 2 partidas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; as linhas
  de informação mostram as peças de cada lado e de quem é a
  vez, com os lances restantes (`SUA VEZ L62`).

## Adaptações declaradas

- CPU por nível, cota de partidas, limite de lances com
  material decidindo, pontos, vidas e bônus — acréscimos
  do padrão da frente para partida solo curta.
- Sem a regra da maioria/qualidade da captura espanhola
  clássica (tomar o maior número de peças e, no empate, o
  maior número de damas): aqui a captura é obrigatória e
  encadeada, mas a escolha entre capturas é livre.
- Controles do MC-1000 (cursor O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/spanish-checkers.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spanish-checkers.wav` / `spanish-checkers.cas` | `spanish-checkers-basic.wav` / `spanish-checkers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spanish-checkers-mono.wav` / `spanish-checkers-mono.cas` | `spanish-checkers-mono-basic.wav` / `spanish-checkers-mono-basic.cas` |
| SG6 em blocos | `spanish-checkers-sg6.wav` / `spanish-checkers-sg6.cas` | `spanish-checkers-sg6-basic.wav` / `spanish-checkers-sg6-basic.cas` |

Na CG6, fundo azul, casas claras amarelas e escuras verdes,
suas peças vermelhas e as da CPU azuis, com ponto amarelo
no centro e coroa na dama. Na RG6, desenhos pretos sobre
fundo branco, suas peças brancas de centro preto e as da
CPU de miolo preto. Na SG6, o tabuleiro e o placar vão em
blocos sobre fundo preto.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as casas do tabuleiro alteradas
  (peça, cursor, seleção, destinos) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `spanish-checkers` | `$3C9B` |
| `spanish-checkers-basic` | `$3E79` |
| `spanish-checkers-mono` | `$3CDE` |
| `spanish-checkers-mono-basic` | `$3EBC` |
| `spanish-checkers-sg6` | `$3D6A` |
| `spanish-checkers-sg6-basic` | `$3F48` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto de
  damas que lê o tabuleiro, gera os lances legais pelas
  regras espanholas e escolhe por material, cadeia de
  captura e melhor resposta da CPU — fecha a cota de 2
  partidas pelo teclado e uma partida pelo joystick 1,
  além de seleção/desseleção, lance ilegal, peça da CPU
  recusada, Q inerte, pausa, cota 3 e derrota com
  anti-piloto no nível difícil:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
