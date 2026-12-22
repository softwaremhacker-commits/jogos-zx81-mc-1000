# Russian Roulette — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 393 da frente ZX 81 - MC 1000. Um **tambor de
6 câmaras** com **1 ou 2 balas** ocultas: a cada decisão,
**girar o tambor** (giros limitados, embaralha a bala
entre as câmaras restantes) ou **puxar o gatilho** na
câmara atual. Clique seguro avança a câmara e vale mais
conforme o risco sobe; limpar todas as câmaras vazias dá
bônus e tambor novo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shoemaker
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Russian Roulette**, programa de jogo do livro
  **Making the Most of Your ZX81**, de Tim Hartnell
  (Reston, **1981**), página **9** do sumário; resenha da
  época do livro o cita como o jogo simples de roleta
  russa entre os primeiros programas da obra.

Anti-duplicado: slug `russian-roulette`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen/espaço e tudo junto — livres.
`reckless-russian-roulette` (Sinclair Programs, abril de
1984) é jogo distinto já convertido: lá são 5 câmaras
carregadas e 1 vazia, com escuta do eco; aqui são 1 ou 2
balas em 6 câmaras, girando ou atirando. A página 9
desse livro estava livre. A pasta reservada
`cogitado-shoemaker-rat/` foi renomeada para
`russian-roulette/` só após confirmar que o destino não
existia; as irmãs da sequência 393 reivindicaram
`simple-decision-makers`, `building-a-library` e
`random-numbers`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 disparos seguros), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe
  o controle, sem misturar.
- A tela mostra o **tambor** em duas fileiras de três
  câmaras (`-?-` fechada, `-X-` clique já dado, `>-?-` a
  câmara atual), o número de **balas** e de **giros**
  restantes, o valor do próximo clique e o tempo da
  decisão.
- **O/P/A/Z** (ou qualquer direção do joystick 1) **gira
  o tambor**: embaralha a bala entre as câmaras que
  restam, consome um giro e custa 10 pontos. **M** (ou
  fogo) **puxa o gatilho**: clique seguro vale **50
  pontos** mais 50 por disparo já feito neste tambor e 2
  por segundo restante, e a câmara avança — o risco do
  próximo tiro sobe. Limpar todas as câmaras vazias dá
  **+100** e um tambor novo. Bala ou tempo esgotado
  custa **uma vida** e zera a sequência.
- **Nível (A):** 1 bala com 3 giros e 20 segundos por
  decisão / 1 bala com 2 giros e 15 segundos / 2 balas
  com 2 giros e 10 segundos (fácil/normal/difícil).
- **Cota:** 6 disparos seguros (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, disparos seguros/cota e vidas;
  a linha de informação mostra o número do tambor, o
  tempo e a sequência de cliques.

## Adaptações declaradas

- Do original vêm o tambor, a bala oculta e a decisão de
  girar ou puxar o gatilho. Os giros limitados por
  tambor, o custo de 10 pontos por giro, o valor crescente
  do clique conforme o risco, o bônus de tambor limpo, o
  tempo por decisão, os níveis de balas/giros/tempo, as
  vidas, a cota de 6/10 disparos seguros, os pontos e os
  bônus são acréscimos do padrão da frente para partida
  solo curta.
- Na SG6 a tela vai em blocos, com tambor e placar também
  em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/russian-roulette.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `russian-roulette.wav` / `russian-roulette.cas` | `russian-roulette-basic.wav` / `russian-roulette-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `russian-roulette-mono.wav` / `russian-roulette-mono.cas` | `russian-roulette-mono-basic.wav` / `russian-roulette-mono-basic.cas` |
| SG6 em blocos | `russian-roulette-sg6.wav` / `russian-roulette-sg6.cas` | `russian-roulette-sg6-basic.wav` / `russian-roulette-sg6-basic.cas` |

Na CG6, fundo azul com tambor amarelo e destaques em
vermelho. Na RG6, tudo preto sobre fundo branco. Na SG6,
a tela em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tambor,
  informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `russian-roulette` | `$2C61` |
| `russian-roulette-basic` | `$2E3F` |
| `russian-roulette-mono` | `$2C84` |
| `russian-roulette-mono-basic` | `$2E62` |
| `russian-roulette-sg6` | `$2D8D` |
| `russian-roulette-sg6-basic` | `$2F6B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê bala, câmara, giros e tambor da memória e só atira
  em câmara segura, girando quando a bala está na câmara
  atual — Q inerte no teclado, giro pela direção, cota
  de 6 disparos seguros pelo teclado com vida extra na
  metade, pausa, cota 10, clique seguro pelo joystick 1
  e derrota por tempo esgotado:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
