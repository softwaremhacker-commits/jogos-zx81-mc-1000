# Sine Curves — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 390 da frente ZX 81 - MC 1000. A plotagem
vira partida: a **curva senoidal** aparece em
**pontinhos** numa tela de desenho 14×9 e a pena tem
de **traçar a curva inteira**, célula a célula, sem
deixar **mancha** fora do modelo — mancha trava o
fechamento até ser apagada, e 6 manchas — ou o tempo
esgotado — custam uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Joiner and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81 confirmado ainda não
convertido:

- **Sine Curves**, programa curto de **Tony Baker** no
  livro **Getting Acquainted With Your ZX81**, de Tim
  Hartnell (Creative Computing Press, **1982**),
  página **7**, na seção *Serious Applications* (no
  sumário, entre Spiral Plot/Unplot e Double Sine
  Wave);
- o corpo da edição confere a mecânica: são programas
  curtos para demonstrar a capacidade de plotagem do
  ZX81 em modo SLOW, e o Sine Curves plota ponto a
  ponto uma curva senoidal com `PLOT` (laço de A de 2
  a 120, `PLOT A/2, SIN(B)*20+20`).

Anti-duplicado: slug `sine-curves`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as
variantes `sinecurves` e `sine-curve` — livres
(*Plotting Sine Curves*, *Cascading Sine Curves*,
*Double Sine Wave* e *Sine/Cos* são outros programas;
a página 7 desse livro estava livre para este título).
Candidatos descartados na conferência: *Building a
Library* (p. 50 do mesmo livro é só seção de conselhos
sobre fitas, sem listagem), *Nicomachus* (já convertido
de outra fonte) e *Echochamber*/*Zombie*/*Interest*
(colidem com *Echo Chamber*/*Zombies*/*Interest
Calculation* já convertidos). A pasta reservada
`cogitado-joiner-rat/` foi renomeada para
`sine-curves/` só após confirmar que o destino não
existia; as irmãs da sequência 390 reivindicam em
paralelo outros títulos, sem colisão com este.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 curvas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **tela de desenho 14×9** mostra a curva em
  pontinhos. A pena começa à **esquerda**, **apagando**.
  **O/P/A/Z** (ou o joystick 1) move a pena; **D** põe
  no modo **desenha**, **R** volta ao modo **apaga** e
  **M** (ou fogo) **alterna** o modo — trocar de modo
  não pinta a célula atual; o rastro é ao mover.
  Desenhando, a pena pinta cada célula em que entra;
  apagando, apaga cada célula em que entra, inclusive
  pintura certa.
- Pinte **todas as células da curva** sem deixar
  mancha: célula certa vale **10 pontos** na primeira
  vez (apagar e repintar não pontua de novo) e fechar a
  curva vale **100 pontos** mais o tempo restante.
  Pintura fora da curva é **mancha**: com mancha na
  tela a curva não fecha, e **6 manchas** ao mesmo
  tempo, ou o **tempo esgotado**, custam **uma vida**
  — as manchas são limpas, a pintura certa fica e o
  tempo recomeça.
- **Nível (A):** fácil, **1 curva** de amplitude 2
  (cerca de 18 células) e 120 segundos; normal, **2
  curvas** sobrepostas de amplitudes 3 e 2 (a segunda
  defasada de um quarto de volta) e 150 segundos;
  difícil, **2 curvas** de amplitudes 4 e 3, com a
  frequência da primeira **dobrada**, e 120 segundos. A
  **fase** gira um oitavo de volta a cada rodada. A
  linha de informação mostra rodada, amplitudes,
  frequência e tempo (ex.: `C1 3+2 F1 T150`) e quantas
  células faltam e quantas manchas há.
- **Cota:** 4 curvas (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, curvas/cota e vidas.

## Adaptações declaradas

- O original era um desenho sem jogador: ele só plotava
  a curva senoidal. A curva em pontinhos 14×9, a pena
  com modos desenha/apaga, a segunda curva sobreposta
  nos níveis normal/difícil, amplitude/frequência/fase
  por nível e rodada, mancha que trava o fechamento, o
  tempo por curva, as vidas, a cota de 4/7 curvas, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vem a curva
  senoidal plotada ponto a ponto.
- Na SG6 a tela vai em blocos, com curva, pena e placar
  também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/sine-curves.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sine-curves.wav` / `sine-curves.cas` | `sine-curves-basic.wav` / `sine-curves-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sine-curves-mono.wav` / `sine-curves-mono.cas` | `sine-curves-mono-basic.wav` / `sine-curves-mono-basic.cas` |
| SG6 em blocos | `sine-curves-sg6.wav` / `sine-curves-sg6.cas` | `sine-curves-sg6-basic.wav` / `sine-curves-sg6-basic.cas` |

Na CG6, fundo azul com curva e textos amarelos e os
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da tela
  14×9 e as linhas de informação/placar são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sine-curves` | `$3308` |
| `sine-curves-basic` | `$34E6` |
| `sine-curves-mono` | `$3413` |
| `sine-curves-mono-basic` | `$35F1` |
| `sine-curves-sg6` | `$33CD` |
| `sine-curves-sg6-basic` | `$35AB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê modelo/pintura da memória e traça a curva por
  busca em largura escolhendo o modo certo a cada passo
  — Q inerte no teclado, D/R, mancha e apagar mancha e
  célula certa, cota de 4 curvas pelo teclado com vida
  extra na metade, pausa, cota 7, curva pelo joystick 1
  no normal (2 curvas) e derrota por manchas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
