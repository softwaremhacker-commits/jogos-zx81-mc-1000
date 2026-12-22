# Happy Landings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 362 da frente ZX 81 - MC 1000. Guie o avião na
aproximação, regule a velocidade e pouse na pista sem
atropelar os pássaros nem ficar sem combustível.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Happy Landings**, type-in **ZX81**, de **Christopher
  Dawber**;
- revista ***ZX Computing***, edição de **dezembro de
  1983/janeiro de 1984**, página **50**, na seção **The 1K
  Corral**;
- o índice de type-ins da revista classifica o programa como
  jogo para **ZX81** em BASIC — ou seja, é ZX81, não Spectrum
  nem ZX80.

Anti-duplicado: slug `happy-landings`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. É título e
fonte distintos de **Helicopter Landing** (Sinclair User,
1982), já convertido. Candidatos descartados por colisão de
espírito com títulos já convertidos: **Cheque Book Balancer**
(com Checkbook Balance), **Fireman** (com The Fireman) e
**Four in a Row** (com Connect Four/Link 4/Line Four). A
pasta reservada `cogitado-fox-mouse/` foi renomeada para
`happy-landings/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pousos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- O avião avança sozinho da esquerda para a direita sobre o
  campo, com a **pista à direita** (colunas 14–18). **A/Z**
  sobe e desce (no joystick 1, cima/baixo); **O/P** regula a
  velocidade em três marchas (0 lento, 1 normal, 2 rápido),
  um toque por marcha; **M** (ou fogo) é o **freio aéreo**,
  que reduz uma marcha.
- **Pouso:** tocar a pista com velocidade 0 ou 1. Rápido
  demais (2), o avião **quica** e volta a subir já freado.
  Tocar o chão fora da pista é queda e custa uma vida.
  Passar do fim da tela **arremete**: nova aproximação, com
  o relógio correndo.
- Lento demais tem preço: na marcha 0 o avião **perde
  altitude** aos poucos, como numa perda de sustentação.
- **Pássaros** voam contra o avião nas fileiras altas:
  bater num deles custa uma vida. O **anel de aproximação**
  vale **50 pontos e +5 segundos** de combustível.
- O prazo é o **combustível**: 35/30/25 segundos conforme o
  nível, que também muda o ritmo do voo e a frequência dos
  pássaros. Cada pouso vale **100 mais 2 por segundo
  restante** e 10 pela marcha do toque.
- **Cota:** 6 pousos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as linhas
  de informação mostram o pouso em curso, o combustível, a
  velocidade e os anéis apanhados.

## Adaptações declaradas

- Do original aproveitam-se o título e a ideia de pousar o
  avião, compatível com um type-in de 1K. A conversão
  acrescenta o jogo completo do padrão da frente para
  partida solo curta: aproximação lateral em grade 20×8,
  três marchas de velocidade com freio aéreo, quique por
  excesso de velocidade, perda de altitude na marcha lenta,
  arremetida, pássaros, anel de 50 pontos e +5 s, cota de
  6/10 pousos, combustível e ritmo por nível, vidas, pontos
  e bônus.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/happy-landings.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `happy-landings.wav` / `happy-landings.cas` | `happy-landings-basic.wav` / `happy-landings-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `happy-landings-mono.wav` / `happy-landings-mono.cas` | `happy-landings-mono-basic.wav` / `happy-landings-mono-basic.cas` |
| SG6 em blocos | `happy-landings-sg6.wav` / `happy-landings-sg6.cas` | `happy-landings-sg6-basic.wav` / `happy-landings-sg6-basic.cas` |

Na CG6, céu azul, avião, nuvens e textos amarelos, pássaros,
anel e informações vermelhos, chão e pista verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×8
  (avião, pássaros, anel, nuvens, pista) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `happy-landings` | `$31F0` |
| `happy-landings-basic` | `$33CE` |
| `happy-landings-mono` | `$31E4` |
| `happy-landings-mono-basic` | `$33C2` |
| `happy-landings-sg6` | `$3230` |
| `happy-landings-sg6-basic` | `$340E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  desce na rampa de aproximação desviando dos pássaros,
  apanha o anel no primeiro pouso, testa freio e marchas
  O/P, fecha a cota de 6 pelo teclado e completa um pouso
  pelo joystick 1, além de pausa, cota 10 e derrota por
  quedas fora da pista:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
