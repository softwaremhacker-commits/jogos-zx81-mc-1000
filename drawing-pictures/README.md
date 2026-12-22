# Drawing Pictures — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 379 da frente ZX 81 - MC 1000. A tela de
desenho vira partida: uma figura-modelo aparece em
pontinhos e a sua pena precisa **pintar todo o modelo**,
deixando rastro no modo desenha e apagando no modo
apaga. Pintura fora do modelo é **mancha** vermelha:
a figura só fecha sem nenhuma mancha, e 6 manchas — ou
o tempo esgotado — custam uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Carpenter
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Drawing Pictures**, programa **ZX81 1K** número **9**
  do Apêndice 3 (*Programs for the ZX81*) de ***ZX81
  BASIC Book***, de **Robin Norman**, editora **Newnes
  Microcomputer Books**, **1982**, página **131** (a
  variante 9a, p. 132, guarda o desenho num array no
  ZX81 16K e o repete em outra posição da tela);
- o corpo do livro confere a mecânica: cerca de **2/3 da
  tela** para desenhar, o pixel sob o controle das quatro
  setas **5/6/7/8** do teclado; **D** (draw) deixa
  **rastro contínuo** por onde o pixel passa e **R**
  (rubout) não deixa rastro e **apaga** o desenho
  anterior por onde passa.

Anti-duplicado: slug `drawing-pictures`, título e fonte
livro+programa+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `drawingpictures` e `drawing picture` — livres.
*Sketch Pad* e outros programas de desenho já convertidos
são outros jogos, de outras fontes. A pasta reservada
`cogitado-carpenter-rat/` foi renomeada para
`drawing-pictures/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 379
(`no-mans-land`, `number-base-conversion`, `peeper`) não
haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 figuras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **tela de desenho 14×9** mostra a figura-modelo em
  pontinhos. **O/P/A/Z** (ou o joystick 1) move a pena,
  que começa **apagando**, como no original. **D** põe no
  modo **desenha**, **R** volta ao modo **apaga** e **M**
  (ou fogo) **alterna** o modo — trocar de modo não pinta
  a célula atual; o rastro é ao mover. Desenhando, a pena
  pinta cada célula em que entra; apagando, apaga cada
  célula em que entra, inclusive pintura certa.
- Célula do modelo pintada vale **10 pontos** na primeira
  vez. Pintura fora do modelo é **mancha** (vermelha na
  CG6/SG6, emoldurada com ponto na RG6). A figura fecha
  quando **todo o modelo está pintado e não sobra
  mancha**, valendo **100 pontos** mais o tempo restante.
  **6 manchas** ao mesmo tempo, ou o **tempo esgotado**,
  custam **uma vida**: as manchas são limpas, a pintura
  certa fica e o tempo recomeça.
- São **8 figuras** próprias em sequência (casa, barco,
  árvore, peixe, carro, flor, sol e chave).
- **Nível (A):** figura inicial casa/árvore/carro e tempo
  por figura de 120/90/60 segundos
  (fácil/normal/difícil).
- **Cota:** 4 figuras (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, figuras/cota e vidas; a linha
  de informação mostra figura, nome, tempo, quantas
  células faltam e quantas manchas há.

## Adaptações declaradas

- O original era uma tela de desenho livre, sem modelo,
  pontuação nem tempo. O modelo fantasma de pontinhos, as
  8 figuras, as manchas com limite de 6, o tempo por
  figura, os níveis, as vidas, a cota de 4/7 figuras, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm a tela de
  desenho ocupando a maior parte da tela, a pena nas
  quatro direções e os modos **D desenha / R apaga** com
  rastro ao mover.
- As setas 5/6/7/8 do ZX81 viram O/P/A/Z (ou joystick 1)
  no MC-1000, e o M/fogo alterna o modo para quem joga de
  joystick.
- Na SG6 a tela vai em blocos (pontinho = modelo, bloco
  amarelo = pintado, vermelho = mancha, moldura azul =
  pena) e o placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/drawing-pictures.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `drawing-pictures.wav` / `drawing-pictures.cas` | `drawing-pictures-basic.wav` / `drawing-pictures-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `drawing-pictures-mono.wav` / `drawing-pictures-mono.cas` | `drawing-pictures-mono-basic.wav` / `drawing-pictures-mono-basic.cas` |
| SG6 em blocos | `drawing-pictures-sg6.wav` / `drawing-pictures-sg6.cas` | `drawing-pictures-sg6-basic.wav` / `drawing-pictures-sg6-basic.cas` |

Na CG6, tela azul com modelo em pontinhos amarelos,
pintura amarela, mancha vermelha e pena emoldurada de
vermelho. Na RG6, pontinhos e pintura pretos sobre fundo
branco, mancha emoldurada com ponto. Na SG6, a tela em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da tela
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `drawing-pictures` | `$33CA` |
| `drawing-pictures-basic` | `$35A8` |
| `drawing-pictures-mono` | `$34D5` |
| `drawing-pictures-mono-basic` | `$36B3` |
| `drawing-pictures-sg6` | `$348F` |
| `drawing-pictures-sg6-basic` | `$366D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  modelo, pintura e pena da memória e desenha as figuras
  célula a célula alternando desenha/apaga — mancha
  proposital com D e limpeza com R, cota de 4 figuras pelo
  teclado com vida extra na metade, pausa, cota 7, figura
  pelo joystick 1 e derrota por manchas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
