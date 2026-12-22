# Shuffler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 391 da frente ZX 81 - MC 1000. O baralho de
**52 cartas** é embaralhado e distribuído **carta a
carta**: ponha cada carta na pilha do naipe certo antes
que o tempo dela acabe. Treze cartas fecham a mão.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Etcher and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Shuffler**, de **Derek Sorensen**, type-in **ZX81 1K**
  na seção **The 1K Corral** da revista **ZX Computing**,
  **agosto/setembro de 1983**, página **27**;
- o corpo da edição confere a mecânica: o programa
  simula o embaralhamento de um baralho padrão de 52
  cartas (100 trocas) e depois o distribui carta a carta.

Anti-duplicado: slug `shuffler`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Também
foram descartados candidatos que colidem com variantes já
convertidas: Moon Lander (`moonlander`), Rock Scissors
Paper (`scissors-paper-rock`), Number Guess
(`guess-the-number`), Artist, Zombie (`zombies`),
Resistor Colour Code (`resistor`, mesma edição),
Shoot-Out (`shootout`) e Sinclair Snooker (`snooker`).
A pasta reservada `cogitado-etcher-rat/` foi renomeada
para `shuffler/` só após confirmar que o destino não
existia; as irmãs da sequência 391 reivindicaram
`maths-demonstration`, `missile-launcher` e
`number-juggle`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 mãos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A carta da vez aparece no topo (valor e naipe, ex.:
  `3H`). As quatro pilhas ficam em grade 2×2: **H copas**,
  **C paus**, **D ouros** e **S espadas**, com a contagem
  de cada pilha. **O/P** e **A/Z** (ou o joystick 1)
  movem o seletor `>` entre as pilhas e **M** (ou fogo)
  põe a carta na pilha escolhida.
- **Acerto** vale **20 pontos mais os segundos
  restantes** da carta (ás e rei valem **+10**); uma
  **sequência de 5 acertos** vale **+50**. **Naipe
  errado** ou **tempo esgotado** conta um erro, quebra a
  sequência e tira 10 pontos; **3 erros na mão** custam
  uma vida e a mão recomeça embaralhada.
- **13 cartas** colocadas fecham a mão (**+100 pontos**)
  e um baralho novo é embaralhado com 100 trocas, como
  no original.
- **Nível (A):** tempo por carta de **10/7/5 segundos**
  (fácil/normal/difícil).
- **Cota:** 3 mãos (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, mãos/cota e vidas; a linha de
  informação mostra a mão, o tempo da carta e as cartas
  colocadas.

## Adaptações declaradas

- Do original vêm o baralho de 52 cartas, o
  embaralhamento com 100 trocas e a distribuição carta a
  carta. As pilhas por naipe em grade 2×2, o seletor, o
  tempo por carta, os erros e vidas, a mão de 13 cartas,
  a cota de 3/5 mãos, os níveis, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
- Na SG6 a tela vai em blocos, com mesa, pilhas e placar
  também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/shuffler.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `shuffler.wav` / `shuffler.cas` | `shuffler-basic.wav` / `shuffler-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `shuffler-mono.wav` / `shuffler-mono.cas` | `shuffler-mono-basic.wav` / `shuffler-mono-basic.cas` |
| SG6 em blocos | `shuffler-sg6.wav` / `shuffler-sg6.cas` | `shuffler-sg6-basic.wav` / `shuffler-sg6-basic.cas` |

Na CG6, feltro verde da mesa com texto amarelo e
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as fileiras da mesa que
  mudaram (cache por fileira), a informação e o placar
  são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `shuffler` | `$3180` |
| `shuffler-basic` | `$335E` |
| `shuffler-mono` | `$31A3` |
| `shuffler-mono-basic` | `$3381` |
| `shuffler-sg6` | `$32AC` |
| `shuffler-sg6-basic` | `$348A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê naipe e seletor da memória e põe as cartas na pilha
  certa — movimentos nas quatro direções, Q inerte no
  teclado, naipe errado contando erro, cota de 3 mãos
  pelo teclado com vida extra na metade, pausa, cota 5,
  mão pelo joystick 1 e derrota por erros repetidos:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
