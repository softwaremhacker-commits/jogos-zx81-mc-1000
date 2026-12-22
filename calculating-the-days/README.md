# Calculating the Days — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 334 da frente ZX 81 - MC 1000. Duas datas no
painel, um calendário no centro da tela e quatro cartões:
quantos dias vão de uma data à outra — antes que a folha
voadora do calendário roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bees, the
Drones and the Wasp”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Calculating the Days**, de **Ronald Paludan**, type-in
  para o **ZX81** (ROM 8K, 1K de RAM; a listagem 2 adapta o
  programa para a ROM 4K do ZX80);
- publicado na ***SYNC***, volume **3**, número **1**,
  **janeiro/fevereiro de 1983**, **p. 36**;
- a descrição pública confere a mecânica: saber o número de
  dias entre duas datas, para calcular juros, ratear despesas
  ou por curiosidade — quantos dias faltam para uma data
  importante, quantos dias entre datas históricas e até
  quantos dias já vivemos.

Anti-duplicado: slug `calculating-the-days`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados na conferência do corpo das
edições: Paintpad, Clearance, Generate e Cube Rotate são de
Spectrum (Sinclair Programs, setembro/outubro de 1982);
Alphabet Sort é o Alphabetical Sorting já convertido (mesma
edição, p. 46); Cover the Box é o Shut the Box já convertido
e Fire Brigade é o Fire Escape já convertido (Sinclair
Programs, julho/agosto de 1982, pp. 42 e 28); Ol'Faithful é
programa de ZX80. A pasta reservada
`cogitado-bees-drones-wasp/` foi renomeada para
`calculating-the-days/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra **DE dd/mm/aa** e **ATE dd/mm/aa** no
  painel, o calendário no centro entre pilhas de folhas, com
  o **sol** andando no topo, e **quatro cartões de dias**
  embaixo: um certo e três próximos. A resposta é a diferença
  entre as datas (de 03/03 a 18/03 são 15 dias). **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** as duas datas no mesmo mês, 30 s por
  pergunta. **Normal:** virada de mês ou de ano, incluindo
  fevereiro de ano bissexto (20/02/80 a 05/03/80 são 14 dias),
  25 s. **Difícil:** intervalos longos, de 182 a 366 dias
  (01/02/80 a 01/02/81 são 366), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta (“ERA 15 DIAS”).
- A **folha voadora** cruza o topo de tempos em tempos (aviso
  “FOLHA VEM!”); se chegar ao bloco do calendário antes da
  sua resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota, vidas e tempo
  restante (`T`).

## Adaptações declaradas

- As datas são próprias (6 pares por nível, 18 no total,
  anos de 1980 a 1983, mostrados com dois dígitos); os
  cartões errados são gerados somando ou tirando 1, 7 ou 30
  dias da resposta certa. Do original vêm o cálculo de dias
  entre duas datas e o uso por curiosidade e para prazos.
- A folha que rouba tempo, o relógio por pergunta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/calculating-the-days.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `calculating-the-days.wav` / `calculating-the-days.cas` | `calculating-the-days-basic.wav` / `calculating-the-days-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `calculating-the-days-mono.wav` / `calculating-the-days-mono.cas` | `calculating-the-days-mono-basic.wav` / `calculating-the-days-mono-basic.cas` |
| SG6 em blocos | `calculating-the-days-sg6.wav` / `calculating-the-days-sg6.cas` | `calculating-the-days-sg6-basic.wav` / `calculating-the-days-sg6-basic.cas` |

Na CG6, céu azul, calendário e sol amarelos com a faixa do
mês vermelha, folhas e chão verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os cartões
em fonte de blocos 3×5.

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
| `calculating-the-days` | `$34FD` |
| `calculating-the-days-basic` | `$36DB` |
| `calculating-the-days-mono` | `$348C` |
| `calculating-the-days-mono-basic` | `$366A` |
| `calculating-the-days-sg6` | `$3490` |
| `calculating-the-days-sg6-basic` | `$366E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a folha cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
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
