# Blockout — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 299 da frente ZX 81 - MC 1000. Desvie dos blocos
pretos, deixe um rastro que pode ser refeito se ficar preso
e alcance o alvo à direita — bater em qualquer coisa manda
você de volta ao início, à esquerda.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boy and the
Filberts”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Blockout**, de **Tim Hartnell**, listagem para **ZX81
  1K** em ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981),
  **pp. 107–108**, seção *1K Extra Games*;
- a descrição do livro confere a mecânica: com as teclas
  **5 a 8**, desviar dos obstáculos pretos e alcançar o
  alvo à direita; ao andar, o jogador deixa um **rastro**
  que pode ser refeito se ficar preso; bater em qualquer
  coisa ou sair da borda manda de volta à posição inicial
  à esquerda, salvo sair pela borda direita, quando “o
  mundo acaba”; há uma versão **lenta** e uma **rápida**.

Anti-duplicado: slug `blockout`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (**Dodge-it**, **Dodger**
e **Dodgem Chomp**, já convertidos, são outros jogos). A
pasta reservada `the-boy-and-the-filberts/` foi renomeada
para `blockout/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 travessias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Você parte da **esquerda**, no meio da grade 20×10, e
  precisa alcançar o **alvo à direita**, desviando dos
  **blocos**. **O/P** e **A/Z** movem (no joystick 1, as
  direções fazem o mesmo) e o **rastro** marca o caminho
  já feito: pisar nele de novo é permitido, para refazer
  a rota se ficar preso. Célula nova vale **+1** ponto.
- **Blocos novos surgem** a cada poucos movimentos, em
  célula livre longe de você — mas só onde o alvo continua
  alcançável a partir da sua posição. O bloco recém-surgido
  aparece destacado.
- **Bater** num bloco ou na moldura manda você **de volta
  ao início**, com **−30** pontos e o rastro preservado,
  como no original; **3 batidas** na mesma travessia
  custam uma vida. Deixar o tempo acabar também custa
  uma vida.
- **M** (ou fogo) **detona** os blocos vizinhos, gastando
  1 de **3 cargas** por travessia; cada bloco removido
  vale **+10**. Há **2 cargas extras** apanháveis por
  travessia (+15 pontos e +1 carga cada).
- **Nível fácil:** 8 blocos iniciais, bloco novo a cada 6
  movimentos, 50 s por travessia. **Normal:** 14 blocos,
  a cada 5, 45 s. **Difícil:** 20 blocos, a cada 4, 40 s
  — é a versão rápida do original.
- Chegar ao alvo vale **80 + segundos restantes + 10 por
  carga apanhada na travessia**, com desconto de 1 ponto
  a cada 2 movimentos acima de 40 (mínimo de 30).
- **Cota:** 4 travessias (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- Bloco sorteado só fica se o alvo continuar alcançável
  (conferência por busca em largura a cada sorteio), e as
  cargas só nascem em células alcançáveis — toda
  travessia tem solução.

## Adaptações declaradas

- Do original vêm os obstáculos pretos, o alvo à direita,
  o rastro que pode ser refeito, a volta ao início ao
  bater e as versões lenta/rápida (a rápida vira o nível
  difícil). Os blocos novos surgindo durante a travessia
  seguem o espírito da listagem, em que obstáculos são
  sorteados a cada passo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas 5 a 8 do ZX81.
- Detonação com cargas, cargas apanháveis, limite de 3
  batidas por vida, relógio por travessia, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/blockout.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `blockout.wav` / `blockout.cas` | `blockout-basic.wav` / `blockout-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `blockout-mono.wav` / `blockout-mono.cas` | `blockout-mono-basic.wav` / `blockout-mono-basic.cas` |
| SG6 em blocos | `blockout-sg6.wav` / `blockout-sg6.cas` | `blockout-sg6-basic.wav` / `blockout-sg6-basic.cas` |

Na CG6, campo azul, moldura e jogador amarelos, blocos e
rastro verdes, alvo e bloco recém-surgido vermelhos,
cargas amarelas. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto — moldura, blocos e rastro verdes (a cor na SG6 é
por bloco de 2×3 elementos, e cores iguais evitam
vazamento entre células vizinhas), cargas amarelas,
jogador vermelho, alvo azul, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células do jogador e do bloco
  novo (antes/depois) são redesenhadas a cada quadro; a
  cena 20×10 inteira só é desenhada na entrada da
  travessia.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `blockout` | `$3CC7` |
| `blockout-basic` | `$3EA5` |
| `blockout-mono` | `$3C7A` |
| `blockout-mono-basic` | `$3E58` |
| `blockout-sg6` | `$3A70` |
| `blockout-sg6-basic` | `$3C4E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade e navega por busca em largura (desviando dos
  blocos): apanha carga, detona bloco vizinho, bate e
  volta ao início, fecha a cota de 4 travessias pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 6,
  nível difícil (20 blocos conferidos na grade),
  travessia pelo joystick 1 e derrota por batidas
  repetidas:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
