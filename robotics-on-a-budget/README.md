# Robotics on a Budget — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 544 da frente ZX 81 - MC 1000. O robô caseiro
controlado pelo ZX81 espera os relés ligarem: responda às
perguntas do projeto escolhendo o cartão certo entre 4.

## Origem e troca declarada

O cogitado reservado da sequência era **“Baycitymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um artigo/type-in ZX81 confirmado ainda
não convertido:

- **Robotics on a Budget**, de **Bruce Taylor**, revista
  ***SYNC***, vol. 3, nº 4, **julho/agosto de 1983**,
  **pp. 18–31**;
- o corpo da edição confere a mecânica e os fatos: robô
  caseiro controlado pelo ZX81, baseado no projeto
  Radio-Electronics Unicorn-1 (“build this robot for under
  $400”), corpo de 16 polegadas de diâmetro, rodas motrizes
  na frente e bateria de 12 V atrás, 16 relés usados (as
  placas levam até 20), placas RX-81 de entrada/saída,
  para-choques com microchaves — batida à direita faz o
  robô parar, recuar e virar cerca de 30 graus à esquerda
  (e o espelho à esquerda), batida frontal vira 60 graus
  para um lado ao acaso —, a cada cerca de 9 segundos há
  1/3 de chance de uma demonstração de corpo e braço, e a
  segunda listagem pede 16K de RAM.

Anti-duplicado: slug `robotics-on-a-budget`, título,
variantes e fonte revista+edição+páginas (SYNC vol. 3 nº 4,
pp. 18–31) foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo as pastas
paralelas da sequência 544 — livres (`robot-invaders`,
`robot-missile`, `robots` e `zor-battle-of-the-robots` são
outros jogos; **Stringing along with the ZX81**, da mesma
edição da SYNC, pp. 66–72, já foi convertido e foi
descartado). A pasta reservada
`cogitado-baycitymen-apprentice-rat/` foi renomeada para
`robotics-on-a-budget/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 relés), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada sorteia uma das **10 perguntas** do artigo
  (diâmetro do corpo, bateria, relés usados, orçamento,
  para-choques, demonstração, placa RX-81, RAM da listagem
  e rodas motrizes), sem repetir a anterior, com **4
  cartões** de resposta em grade 2x2 e moldura vermelha no
  cartão escolhido. **O/P** muda a coluna, **A/Z** muda a
  fileira e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- O quadro mostra a pergunta, o número dela, o tempo
  restante, os erros (E0/3 a E2/3), as chances restantes, o
  robô com cúpula, olhos, braço e rodas, as lâmpadas dos
  relés já ligados e o tema (exemplo: `A BATERIA SYNC
  1983`).
- **Acerto** liga um relé e vale 80 pontos mais o tempo
  restante em segundos, menos 20 por erro na rodada
  (mínimo 40). **Erro** marca o cartão com X e gasta uma
  tentativa; 3 erros ou o tempo esgotado custam uma vida e
  revelam a resposta certa.
- **Níveis:** fácil perguntas 1–5 com 60 s; normal
  perguntas 1–10 com 45 s; difícil perguntas 5–10 com 30 s.
- **Cota:** 6 relés (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, relés/cota e vidas.

## Adaptações declaradas

- O artigo original é um projeto de hardware com listagens
  de controle do robô; virou partida solo curta: quiz de 4
  cartões sobre as 10 perguntas do artigo, com distratores
  vizinhos (12/20/24 polegadas, 6/9/24 V, 8/20/24 relés,
  200/600/900 dólares, viradas espelhadas e de 60 graus,
  1/2, 1/4 e 1/10 de chance, RX-80/ZX-81/AY8910,
  1K/2K/64K, rodas atrás/de lado/no centro), níveis, tempo,
  vidas, cota, pontos e bônus do padrão da frente. Do
  artigo vêm o tema, o título e os fatos (corpo de 16
  polegadas, bateria de 12 V, 16 relés, orçamento de 400
  dólares, viradas de 30/60 graus dos para-choques, 1/3 de
  demonstração a cada 9 s, placa RX-81, 16K na segunda
  listagem e rodas motrizes na frente). “AZAR60” resume a
  virada frontal de 60 graus para o lado sorteado.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/robotics-on-a-budget.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `robotics-on-a-budget.wav` / `.cas` | `robotics-on-a-budget-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `robotics-on-a-budget-mono.wav` / `.cas` | `robotics-on-a-budget-mono-basic.wav` / `.cas` |
| SG6 em blocos | `robotics-on-a-budget-sg6.wav` / `.cas` | `robotics-on-a-budget-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, quadros e cartões amarelos com moldura
verde, robô e moldura do cartão escolhido vermelhos, textos
amarelos e vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só os cartões, o quadro de
  informações e o placar alterados são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `robotics-on-a-budget` | `$33B5` |
| `robotics-on-a-budget-basic` | `$3593` |
| `robotics-on-a-budget-mono` | `$33D4` |
| `robotics-on-a-budget-mono-basic` | `$35B2` |
| `robotics-on-a-budget-sg6` | `$3490` |
| `robotics-on-a-budget-sg6-basic` | `$366E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta e os cartões, erra dois cartões marcados e acerta
  na terceira tentativa, fecha a cota de 6 relés pelo
  teclado e uma rodada pelo joystick 1, além de níveis,
  pausa, cota 10, cartão já marcado e derrota por 3 erros:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
