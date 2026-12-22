# Warp 81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 540 da frente ZX 81 - MC 1000. A base está a
1.000 milhas e o combustível é curto: escolha o warp de
cada turno, avance ou recue, despiste o satélite inimigo
que come combustível e atraque sem passar da base nem
chegar de tanque vazio.

## Origem e troca declarada

O cogitado reservado da sequência era **“Goldbeachmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Warp 81**, artigo/type-in **ZX81 (8K)** da revista
  ***SYNC***, vol. 2, n. 6, **novembro/dezembro de 1982**,
  páginas **73–78**;
- é a adaptação para o ZX81 de **Space Warp**, de Armando
  Fox (*SYNC* v2 n3, maio/junho de 1982, pp. 44–45), cujo
  corpo da edição prova ser programa de **ZX80 (ROM 4K)** —
  por isso a edição ZX81 convertida é Warp 81, não Space
  Warp;
- o corpo das edições confere a mecânica: base a 1.000
  milhas, 100 unidades de combustível, warp de 1 a 15 com
  consumo ligado à velocidade, satélite inimigo que “come”
  combustível, recuar com warp até 7 despista o satélite
  perdendo distância e combustível, e chegar à base sem
  combustível é colisão.

Anti-duplicado: slug `warp-81`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`warp81`, `warp 81`) —
livres. A pasta reservada
`cogitado-goldbeachmen-apprentice-rat/` foi renomeada para
`warp-81/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bases), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** ajusta o **warp (1–15)**, **A/Z** escolhe o
  sentido (**AVANCA**/**RECUA**) e **M** (ou fogo) executa
  o turno. No joystick 1, as direções e o fogo fazem o
  mesmo. A linha de mensagem mostra warp e sentido
  (ex.: `WARP 12 AVANCA`).
- Avançar desloca **2 × warp² milhas** (warp 7 = 98,
  warp 12 = 288, warp 15 = 450) e custa
  **warp + warp/2 + aleatório até warp/2** de combustível:
  warp alto rende mais milhas por unidade, mas arrisca
  passar da base e atrai o satélite.
- O **satélite inimigo** pode aparecer após um avanço
  (chance cresce com o warp e com o nível). Com ele
  presente, avançar faz ele **comer combustível** extra;
  **recuar com warp até 7** despista sem dano, perdendo
  metade do deslocamento em distância e pouco combustível
  (+25 pontos). Recuar sem satélite só afasta da base.
- **Atracar:** avançar até cobrir a distância restante
  com sobra de até 80 milhas e combustível acima de zero
  fecha a base (+500, +5 por combustível restante e +10
  por turno restante do prazo). Passar por mais de 80
  milhas deixa a base atrás e a distância volta a contar;
  atracar sem combustível é colisão e custa uma vida, o
  mesmo que ficar sem combustível ou estourar o prazo.
- Combustível inicial **115/100/85** e prazo de
  **24/20/16 turnos** conforme o nível; a distância é
  sempre **1.000 milhas**. Avançar vale 1 ponto por
  10 milhas.
- **Cota:** 2 bases (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bases/cota e vidas; as linhas
  de informação mostram distância e turnos (`DIST 712 T1`)
  e combustível e warp (`COMB 92 W12`).

## Adaptações declaradas

- Deslocamento fixo de 2 × warp² milhas e custo de
  combustível por turno são a leitura jogável, em turnos
  curtos, da relação velocidade/consumo do original; a
  sobra de até 80 milhas para atracar, a base que fica
  atrás ao passar demais, o prazo de turnos, os níveis, a
  cota de bases, vidas, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Do original vêm as 1.000 milhas, as 100 unidades de
  combustível no nível normal, o warp 1–15, o sentido
  avançar/recuar, o satélite que come combustível, o recuo
  com warp até 7 para despistar e a colisão ao chegar sem
  combustível.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/warp-81.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `warp-81.wav` / `warp-81.cas` | `warp-81-basic.wav` / `warp-81-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `warp-81-mono.wav` / `warp-81-mono.cas` | `warp-81-mono-basic.wav` / `warp-81-mono-basic.cas` |
| SG6 em blocos | `warp-81-sg6.wav` / `warp-81-sg6.cas` | `warp-81-sg6-basic.wav` / `warp-81-sg6-basic.cas` |

Na CG6, espaço azul, nave e base vermelhas, estrelas,
marcadores e textos amarelos, tanques e trilho verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `warp-81` | `$37BB` |
| `warp-81-basic` | `$3999` |
| `warp-81-mono` | `$375B` |
| `warp-81-mono-basic` | `$3939` |
| `warp-81-sg6` | `$374D` |
| `warp-81-sg6-basic` | `$392B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  distância/combustível/satélite, recua a warp 5 para
  despistar o satélite e avança no maior warp que não passa
  da base — fecha a cota de 2 bases pelo teclado e uma base
  pelo joystick 1, além de warp/sentido, gasto de
  combustível, pausa, cota 3 e derrota por falta de
  combustível:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
