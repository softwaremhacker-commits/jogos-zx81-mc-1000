# Wind Chimes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 335 da frente ZX 81 - MC 1000. A oficina vai
cortar um sino de vento: dado o material, a forma e a
frequência da nota, escolha entre os 4 cartões o
comprimento certo do tubo, em centímetros.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jackdaw and
the Birds”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ainda não convertido:

- **Wind Chimes and the ZX/TS Computer**, de **Scholz**
  (nome completo não consta no índice), type-in
  **ZX81/TS1000** da revista ***SYNC***, vol. 3, nº 6,
  **novembro/dezembro de 1983**, **pp. 32-36**;
- o corpo da edição confere a mecânica: um utilitário de
  oficina para construir sinos de vento afinados — entram
  o material (alumínio/aço/vidro ou latão/cobre), a forma
  (barra, disco ou cilindro) e as dimensões, e o programa
  calcula o comprimento de cada tubo para a frequência
  pedida, o ponto de furar para pendurar (22,42 por cento
  do comprimento) e a ressonância do ar, com tabela de
  materiais e teoria musical das razões simples.

Anti-duplicado: slug `wind-chimes`, título e variantes
`windchimes` e `wind chime` foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/` — livres,
assim como a fonte revista+edição+página. **Windfall** e
**Window Cleaner**, já convertidos, são outros jogos, de
outras fontes. A pasta reservada
`cogitado-jackdaw-birds/` foi renomeada para
`wind-chimes/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 sinos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra a **FREQ HZ** da nota, as chances
  restantes, a linha do material (exemplo:
  `ALU TUBO C120 R4` — alumínio, tubo, constante 120,
  raiz 4), o tempo restante e os erros (E0/3 a E2/3), com
  o tubo pendurado no centro e o ponto de furar marcado.
  Os 4 cartões de comprimento ficam em grade 2x2, com
  moldura vermelha no cartão escolhido. **O/P** muda a
  coluna, **A/Z** muda a fileira e **M** (ou fogo)
  confirma o cartão. No joystick 1, as direções e o fogo
  fazem o mesmo.
- A conta da oficina: **CM = 2 x C / R**, arredondado ao
  centímetro. C vem da tabela material+forma — alumínio:
  tubo 120, fino 90, barra 102; latão: tubo 96, fino 72,
  barra 84 — e R é a raiz da frequência sobre 25
  (225→3, 400→4, 625→5, 900→6, 1225→7). Exemplo da ajuda:
  alumínio tubo, C120, frequência 400, R4 → 2x120/4 =
  **60 CM**. Nota mais aguda pede tubo mais curto; latão
  pede tubo mais curto que alumínio na mesma nota.
- Os cartões errados são contas plausíveis: forma vizinha,
  material trocado, R vizinho, esquecer o vezes 2, ou dez
  por cento a mais ou a menos.
- **Níveis:** fácil, só alumínio tubo/fino e frequências
  de 400 a 900 Hz, com 45 segundos; normal, tubo/fino dos
  dois materiais e 225 a 1225 Hz, com 60 segundos;
  difícil, entra também a barra, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance no mesmo sino. Na **terceira errada**, ou
  quando o **tempo esgota**, o comprimento certo é
  revelado no quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 sinos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, sinos/cota e vidas.

## Adaptações declaradas

- Do original vêm os dados da conta: material, forma,
  frequência e a ideia de comprimento do tubo com ponto de
  furar. A fórmula foi simplificada para a oficina do jogo
  (CM = 2 x C / R, com C tabelado por material+forma e
  frequências quadradas), em vez das equações completas de
  Rayleigh com módulo de Young, densidade e raio de
  giração; a ressonância do ar ficou fora da conta.
- A forma de jogo — o computador sorteia material, forma e
  frequência em vez de o construtor digitá-los, resposta
  escolhida entre 4 cartões com contas erradas plausíveis,
  cartão errado marcado, tempo por sino, níveis, vidas,
  pontos e bônus — é acréscimo do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/wind-chimes.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wind-chimes.wav` / `wind-chimes.cas` | `wind-chimes-basic.wav` / `wind-chimes-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wind-chimes-mono.wav` / `wind-chimes-mono.cas` | `wind-chimes-mono-basic.wav` / `wind-chimes-mono-basic.cas` |
| SG6 em blocos | `wind-chimes-sg6.wav` / `wind-chimes-sg6.cas` | `wind-chimes-sg6-basic.wav` / `wind-chimes-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, tubo
amarelo pendurado com ponto de furar vermelho, cartões
amarelos de moldura verde (vermelha no escolhido) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `wind-chimes` | `$3514` |
| `wind-chimes-basic` | `$36F2` |
| `wind-chimes-mono` | `$352D` |
| `wind-chimes-mono-basic` | `$370B` |
| `wind-chimes-sg6` | `$35EF` |
| `wind-chimes-sg6-basic` | `$37CD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere frequência, combo, constante C, forma e R,
  recalcula o comprimento certo, erra cartões de propósito,
  acerta pelo único cartão do cm, fecha a cota de 6 pelo
  teclado, joga uma rodada pelo joystick 1, acerta no
  difícil e perde as vidas errando cartões, além de cartão
  marcado, pausa, cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
