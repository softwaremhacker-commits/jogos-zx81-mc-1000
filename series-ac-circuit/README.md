# Series AC Circuit — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 406 da frente ZX 81 - MC 1000. No quadro,
um circuito de corrente alternada em série: dados
R, XL, XC, V ou I, o jogador calcula o valor pedido
— impedância, corrente, fator de potência,
ressonância, reatância, watts ou volt-amperes — e
escolhe o cartão certo entre quatro, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Nurses
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Series AC Circuit** (seção **Electrical
  Circuits**), de **Thomas Ballantyne**, na
  **ZX Computing**, **outubro/novembro de 1982**,
  página **104**;
- o corpo da edição confere: programa para **ZX81
  16K** que calcula e ilustra, com diagramas de
  circuito e de fasores, as características de um
  circuito CA em série com resistência, indutância
  e capacitância, incluindo o caso de ressonância
  em série; calcula reatância, impedância, corrente,
  tensões nos componentes, fator de potência,
  potência em watts, volt-amperes e potência
  reativa, a partir de resistência (ohms), indutância
  (henries), capacitância (farads) e frequência
  (hertz) digitadas pelo usuário.

Anti-duplicado: slug `series-ac-circuit`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen,
com espaço e tudo junto — livres. Candidatos
descartados por colisão: Missile Launcher (mesmo
autor e páginas de On Target, já convertido),
Asteroid Storm, Mad Miner, Towers of Hanoi, The
Rat-Race, Resistor, Lissajous Sketchpad,
3-Dimensional Cubes, Currency Conversion, Maths
Maze, Pontoons, Sinclair Snooker e Smaug's Lair,
todos já convertidos ou variantes de convertidos.
As irmãs da 406 (cogitados The Clerks Apprentice,
The Porters Apprentice e The Watchmans Apprentice
and the Rat) reivindicam em paralelo, sem colisão
com este substituto. A pasta reservada
`cogitado-nurses-apprentice-rat/` foi renomeada para
`series-ac-circuit/` só após confirmar que o destino
estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 formas**, em
  ciclo, com os dados no quadro (linhas 10–40):
  **impedância** (Z, raiz de R²+X², com X = XL−XC),
  **corrente** (I = V/Z), **fator de potência**
  (FP×100 = R/Z×100), **ressonância** (XL = XC,
  logo Z = R), **reatância XL** (XL = VL/I),
  **potência** (P = I×I×R, em watts) e **aparente**
  (S = V×I, em volt-amperes). Os valores saem de
  ternos pitagóricos, para Z ser inteiro.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores embaralhados e distratores de erro
  comum (R+X em vez da raiz, o complementar do fator
  de potência, VA em vez de W); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e
  mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada com valores
  pequenos, normal 15 s e difícil 10 s com valores
  maiores.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas formas reatância XL e aparente VA. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um programa de cálculo e ilustração
  com diagramas de circuito e de fasores, para
  ensino de eletricidade; virou partida solo curta:
  achar o valor entre 4 cartões, 7 formas girando,
  distratores, níveis, tempo, vidas, cota, pontos e
  bônus são acréscimos do padrão da frente. Do
  original vêm o tema — circuito CA em série com
  R, L e C, ressonância e as grandezas calculadas
  (reatância, impedância, corrente, fator de
  potência, watts e volt-amperes). Os valores aqui
  são redondos, de ternos pitagóricos, para caber
  no jogo; não há entrada de L, C e frequência nem
  desenho de fasores.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/series-ac-circuit.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `series-ac-circuit.wav` / `.cas` | `series-ac-circuit-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `series-ac-circuit-mono.wav` / `.cas` | `series-ac-circuit-mono-basic.wav` / `.cas` |
| SG6 em blocos | `series-ac-circuit-sg6.wav` / `.cas` | `series-ac-circuit-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (dados, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `series-ac-circuit` | `$368C` |
| `series-ac-circuit-basic` | `$386A` |
| `series-ac-circuit-mono` | `$36AF` |
| `series-ac-circuit-mono-basic` | `$388D` |
| `series-ac-circuit-sg6` | `$3830` |
| `series-ac-circuit-sg6-basic` | `$3A0E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê forma e parâmetros, confere que o cartão
  certo satisfaz a forma (terno pitagórico, I = V/Z,
  FP×100, ressonância XL = XC, XL = VL/I, P = I²R ou
  S = V×I), move o cursor 2×2 nos quatro sentidos,
  confirma a resposta certa até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
