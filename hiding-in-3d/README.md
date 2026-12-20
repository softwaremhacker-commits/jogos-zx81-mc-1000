# Hiding in 3-D — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 302 da frente ZX 81 - MC 1000. O ZX81 se esconde
num cubo de 10×10×10 e você tem poucos palpites para achá-lo:
ajuste as três coordenadas, palpite e leia as três barras de
pista — o comprimento de cada uma é a distância naquele eixo,
sem dizer para que lado ele está.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Donkey and the
Mule”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **Hiding in 3-D**, listagem ZX81 de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982), páginas **30–31**;
- o corpo do livro confere a mecânica: o ZX81 se esconde num
  cubo de 10×10×10, o jogador entra três coordenadas e recebe
  como pista três barras com a distância em cada eixo
  (comprimentos de `|dx|`, `|dy|` e `|dz|`, sem sinal), em até
  10 palpites.

Anti-duplicado: slug `hiding-in-3d`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. É distinto de **Hunting on a Grid**,
**Hurkle** e **Lost in Space**, já convertidos de outras
fontes e com pistas de direção. Candidatos descartados do
mesmo livro: Moon Lander/Lunar Lander e Rock, Scissors, Paper
(já convertidos de outras fontes). A pasta reservada
`the-donkey-and-the-mule/` foi renomeada para `hiding-in-3d/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo do livro, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 achados), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A sonda são três mostradores **X**, **Y** e **Z**, cada um de
  1 a 10. **A/Z** escolhe o eixo (a moldura marca o eixo
  ativo), **O/P** ajusta o valor com volta nas pontas e **M**
  (ou fogo) palpita. No joystick 1, cima/baixo escolhem o
  eixo, esquerda/direita ajustam e o fogo palpita.
- Palpite errado tira **5 pontos** e mostra as três **barras
  de pista**: o comprimento de cada barra é a distância
  naquele eixo, sem dizer o lado — barra curta, perto; barra
  de um bloco só com sinal de eixo certo quando a distância é
  zero. Cruzando palpites, dá para triangular a posição.
- **Palpites por cubo** conforme o nível: **12/10/8** (o
  original usa 10). Esgotar os palpites custa uma vida e
  revela onde ele estava (sinal claro nos mostradores).
  Achar vale **100 pontos mais 20 por palpite restante**.
- **Cota:** 4 achados (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, achados/cota e vidas; as linhas de
  informação mostram palpites usados/limite (`PALPITES 1/12`)
  e cubo, eixo e valor (`CUBO 1 EIXO Z 6`).

## Adaptações declaradas

- As três coordenadas digitadas do original viraram três
  mostradores ajustáveis com eixo selecionável; a pista de
  barras por eixo e o cubo 10×10×10 são os do original.
- Níveis com limite de palpites próprio (12/10/8), cota de
  4/6 achados, vidas, pontos e bônus — acréscimos do padrão
  da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hiding-in-3d.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hiding-in-3d.wav` / `hiding-in-3d.cas` | `hiding-in-3d-basic.wav` / `hiding-in-3d-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hiding-in-3d-mono.wav` / `hiding-in-3d-mono.cas` | `hiding-in-3d-mono-basic.wav` / `hiding-in-3d-mono-basic.cas` |
| SG6 em blocos | `hiding-in-3d-sg6.wav` / `hiding-in-3d-sg6.cas` | `hiding-in-3d-sg6-basic.wav` / `hiding-in-3d-sg6-basic.cas` |

Na CG6, fundo azul, mostradores verdes com marcador vermelho,
moldura do eixo amarelo e barras de pista vermelhas. Na RG6,
desenhos pretos sobre fundo branco: mostradores pretos com
marcador branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só o mostrador do eixo mexido (e as
  barras após o palpite) é redesenhado.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hiding-in-3d` | `$2A92` |
| `hiding-in-3d-basic` | `$2C70` |
| `hiding-in-3d-mono` | `$2AB5` |
| `hiding-in-3d-mono-basic` | `$2C93` |
| `hiding-in-3d-sg6` | `$2B72` |
| `hiding-in-3d-sg6-basic` | `$2D50` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  onde o ZX81 se escondeu, monta a sonda eixo a eixo e
  palpita, fechando a cota de 4 achados pelo teclado e um
  achado pelo joystick 1, além de palpite errado com pista de
  distância 1 nos três eixos, pausa, cota 6 e derrota por
  palpites esgotados:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
