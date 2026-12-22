# Helmet — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 337 da frente ZX 81 - MC 1000. Corra da esquerda
até a casa à direita desviando das ferramentas que caem das
árvores — e só entre se a porta estiver aberta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hare and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Helmet**, type-in para **ZX81 16K** de **Takahiro
  Ishiyama**, publicado na revista japonesa ***Micom BASIC***,
  **agosto de 1982** (página não localizada; registro, scans e
  tradução do artigo no Gaming Alexandria). Saiu no mesmo
  artigo do Batsman Game, já convertido em outra sequência;
- a descrição pública confere a mecânica: é a versão ZX do
  Game & Watch Helmet; desviar dos invasores que caem das
  árvores e refugiar-se na casa à direita, entrando só com a
  porta aberta; a porta abre e fecha ao acaso, cada passo à
  frente vale 1 ponto, chegar vale 100, dá para voltar, são
  3 tentativas e os invasores caem todos ao mesmo tempo, com
  velocidade variando ao acaso.

Anti-duplicado: slug `helmet`, título e fonte (revista +
edição) foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres (o Batsman Game, do mesmo artigo, é outro
programa e já tinha sido convertido). A pasta reservada
`cogitado-hare-dog/` foi renomeada para `helmet/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 chegadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** andam para a esquerda/direita (no joystick 1, as
  direções fazem o mesmo). Passo à frente vale **1 ponto**,
  voltar custa 1 e chegar na casa vale **100**, como no
  original.
- As ferramentas caem das árvores **todas ao mesmo tempo**,
  com velocidade variando ao acaso; nascem até 3/4/5 ativas
  conforme o nível, caindo mais rápido no difícil. Ser
  atingido custa uma vida e o homem volta ao início.
- A **porta** da casa abre e fecha ao acaso: encostado nela
  com a porta fechada, é preciso esperar (ou recuar). A linha
  de informação mostra `PORTA ABERTA!`/`PORTA FECHADA` e
  quantas ferramentas estão caindo (`CAINDO 1`).
- **M** (ou fogo) **segura o capacete** por um instante:
  ferramenta que bate nele **rebate e vale 5 pontos**, com
  recarga de alguns segundos.
- **Cota:** 3 chegadas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, chegadas/cota e vidas.

## Adaptações declaradas

- Do original vêm a travessia até a casa, as ferramentas
  caindo das árvores ao mesmo tempo com velocidade ao acaso,
  a porta que abre e fecha ao acaso, o passo à frente valendo
  1, a chegada valendo 100, poder voltar e as 3 tentativas.
- Segurar o capacete com M/fogo rebatendo por 5 pontos (com
  recarga), voltar custando 1 ponto, níveis, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/helmet.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `helmet.wav` / `helmet.cas` | `helmet-basic.wav` / `helmet-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `helmet-mono.wav` / `helmet-mono.cas` | `helmet-mono-basic.wav` / `helmet-mono-basic.cas` |
| SG6 em blocos | `helmet-sg6.wav` / `helmet-sg6.cas` | `helmet-sg6-basic.wav` / `helmet-sg6-basic.cas` |

Na CG6, céu azul, árvores e chão verdes, casa amarela com
telhado e porta vermelhos, ferramentas amarelas e homem
vermelho de capacete amarelo. Na RG6, desenho preto sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `helmet` | `$3374` |
| `helmet-basic` | `$3552` |
| `helmet-mono` | `$32FA` |
| `helmet-mono-basic` | `$34D8` |
| `helmet-sg6` | `$31D8` |
| `helmet-sg6-basic` | `$33B6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que anda
  passo a passo, rebate ferramenta de capacete, espera a
  porta mudar, atravessa até cumprir a cota de 3 pelo
  teclado, é atingido no difícil, além de pausa, cota 5,
  chegada pelo joystick 1 e derrota ficando debaixo das
  ferramentas:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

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
