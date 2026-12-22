# Motor Madness — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 361 da frente ZX 81 - MC 1000. Corra o Grand Prix
em 8 faixas, desvie dos rivais, cuidado com o gelo que faz
derrapar e use o turbo na hora certa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sheep and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Motor Madness**, type-in **ZX81**, de **Keith
  Ditchburn**;
- revista ***ZX Computing***, edição de **agosto/setembro de
  1983**, páginas **120–121**;
- o corpo da edição confere: o cabeçalho é “ZX81 GAME”, o
  texto apresenta um Grand Prix para o ZX81 dirigido com as
  teclas S e 6 e avisa que o gelo na pista faz o carro
  derrapar — ou seja, é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `motor-madness`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado pela fonte: **Missile Launcher** (*ZX Computing*,
abril/maio de 1983), que divide as páginas 92–93 com
**On Target**, já convertido. A pasta reservada
`cogitado-sheep-cat/` foi renomeada para `motor-madness/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 voltas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- O carro fica na esquerda da pista de **8 faixas** e troca
  de faixa com **A/Z** (no joystick 1, cima/baixo). Rivais e
  manchas de **gelo** vêm da direita: bater num rival custa
  uma vida; passar pelo gelo **inverte a direção** por
  instantes, como a derrapagem do original.
- **M** (ou fogo) aciona o **turbo**: o ritmo dobra e a
  distância pontua mais. São **3 turbos por volta**, e os
  que sobrarem valem 10 pontos cada no fim da volta.
- O **galão** verde vale **50 pontos e +5 segundos** e
  renasce na pista. Cada rival ultrapassado vale **10
  pontos** e a distância rende pontos contínuos.
- A volta tem **36 passos de pista** e prazo de **18/15/12
  segundos** conforme o nível, que também muda a velocidade
  e a frequência dos rivais. Fechar a volta vale **100 mais
  2 por segundo restante**. Estourar o prazo custa uma vida.
- **Cota:** 6 voltas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, voltas/cota e vidas; as linhas
  de informação mostram a volta, o prazo, as ultrapassagens
  e os turbos restantes.

## Adaptações declaradas

- Do original aproveitam-se o título, o Grand Prix, dirigir
  trocando de faixa e o gelo que faz derrapar. A conversão
  acrescenta o jogo completo do padrão da frente para
  partida solo curta: pista de 8 faixas com rivais e gelo
  vindo da direita, galão de 50 pontos e +5 s, turbo 3 por
  volta, cota de 6/10 voltas, prazo e ritmo por nível,
  vidas, pontos e bônus.
- Controles do MC-1000 (A/Z, M ou joystick 1), no lugar do
  S/6 do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/motor-madness.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `motor-madness.wav` / `motor-madness.cas` | `motor-madness-basic.wav` / `motor-madness-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `motor-madness-mono.wav` / `motor-madness-mono.cas` | `motor-madness-mono-basic.wav` / `motor-madness-mono-basic.cas` |
| SG6 em blocos | `motor-madness-sg6.wav` / `motor-madness-sg6.cas` | `motor-madness-sg6-basic.wav` / `motor-madness-sg6-basic.cas` |

Na CG6, asfalto azul, zebras e galão verdes, carro, gelo e
textos amarelos, rivais e informações vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×8
  (carro, rivais, gelo, galão, tracejado) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `motor-madness` | `$30F1` |
| `motor-madness-basic` | `$32CF` |
| `motor-madness-mono` | `$30C4` |
| `motor-madness-mono-basic` | `$32A2` |
| `motor-madness-sg6` | `$3188` |
| `motor-madness-sg6-basic` | `$3366` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  desvia dos rivais e do gelo, apanha o galão na primeira
  volta, usa o turbo, fecha a cota de 6 pelo teclado e
  completa uma volta pelo joystick 1, além de pausa, cota 10
  e derrota por batidas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
