# Drop-Out — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 356 da frente ZX 81 - MC 1000. Os pisos sobem sem
parar: corra sobre o piso, ache o vão e caia para o piso de
baixo antes de ser esmagado no teto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Raven and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Drop-Out**, type-in **ZX81** de **SP Stratford**;
- revista ***ZX Computing***, edição de **outubro/novembro
  de 1983**, página **130**;
- o sumário da edição o apresenta como adaptação de um velho
  jogo de fliperama, e o índice de type-ins da revista o
  registra como jogo ZX81.

Anti-duplicado: slug `drop-out`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Alien Dropout
e Dropper, já convertidos, são outros jogos. A pasta
reservada `cogitado-raven-dog/` foi renomeada para
`drop-out/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (20 ou 30 quedas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** corre sobre o piso (ou se desloca no ar, mais
  devagar). Os pisos sobem um degrau de cada vez e carregam
  quem está em cima: caia pelo **vão** para o piso de baixo.
  Cada vão vencido vale **25 pontos** e conta uma queda na
  cota; cair pelo último piso devolve o jogador ao topo.
- A **estrela** sobre o piso vale **50 pontos** ao passar
  por ela em pé sobre o piso.
- **M** (ou fogo) aciona o **freio**: a subida para por 3
  segundos. São 3 freios por tentativa, e o piso freado
  ganha marcas amarelas (na SG6, muda de cor).
- Ser carregado até o **teto** esmaga o jogador e custa uma
  vida. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- Nível (A): no fácil a subida é lenta e o vão tem 4 casas;
  no normal e no difícil o vão tem 3 casas e a subida
  acelera.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quedas/cota e vidas; as linhas de
  informação mostram quedas, estrelas, freios restantes e a
  largura do vão.

## Adaptações declaradas

- Do original vêm o título, a fonte e a ideia de adaptação
  de fliperama; a mecânica de pisos que sobem com vão,
  estrela, freio, cota de 20/30 quedas, níveis, vidas,
  pontos e bônus são a recriação declarada para partida
  solo curta no padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/drop-out.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `drop-out.wav` / `drop-out.cas` | `drop-out-basic.wav` / `drop-out-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `drop-out-mono.wav` / `drop-out-mono.cas` | `drop-out-mono-basic.wav` / `drop-out-mono-basic.cas` |
| SG6 em blocos | `drop-out-sg6.wav` / `drop-out-sg6.cas` | `drop-out-sg6-basic.wav` / `drop-out-sg6-basic.cas` |

Na CG6, fundo azul, pisos verdes, estrela e textos amarelos,
jogador vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `drop-out` | `$3668` |
| `drop-out-basic` | `$3846` |
| `drop-out-mono` | `$3629` |
| `drop-out-mono-basic` | `$3807` |
| `drop-out-sg6` | `$36C7` |
| `drop-out-sg6-basic` | `$38A5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  corre até o vão do piso de baixo e cai em ciclo — fecha a
  cota de 20 quedas pelo teclado e 3 quedas pelo joystick
  1, além de freio, pausa, cota 30 e derrota por
  esmagamento fugindo do vão:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
