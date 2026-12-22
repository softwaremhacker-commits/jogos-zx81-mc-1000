# Galactic Intruders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 333 da frente ZX 81 - MC 1000. A formação de
intrusos desce atirando o canhão para cima — e de tempos em
tempos o pássaro negro aparece no topo e mergulha direto no
canhão.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Owl and the
Birds”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Galactic Intruders**, listagem para o **ZX81** (precisa de
  mais de 1K);
- publicado em ***49 Explosive Games for the ZX81***, edição
  de **Tim Hartnell** (Interface, **1981**), **pp. 15–16**;
- o corpo do livro confere a mecânica: os intrusos têm uma
  arma temível, um **pássaro negro** que mergulha no jogador
  sem aviso; as teclas **5/8** movem e **1** atira; o placar
  sobe a cada intruso destruído e os intrusos marcam ponto
  cada vez que o pássaro acerta o jogador; o total final é a
  **diferença** entre os dois placares, com recorde guardado.

Anti-duplicado: slug `galactic-intruders`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados ao conferir o corpo das
edições: Fire Brigade é o Fire Escape já convertido;
Paintpad, Clearance e Generate são de Spectrum; Rock
Scissors Paper é o Scissors Paper Rock já convertido;
4-in-a-Row é o Connect Four já convertido. A pasta reservada
`cogitado-owl-birds/` foi renomeada para
`galactic-intruders/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 intrusos abatidos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move o **canhão** pela base da grade 20×10 e
  **A/Z** sobe/desce entre as duas fileiras de baixo. **M**
  (ou fogo) atira: um tiro por vez, valendo **+50** por
  intruso abatido.
- A **formação de 12 intrusos** (duas fileiras de 6) anda de
  lado a lado e **desce** uma fileira a cada seis passos —
  mais rápido nos níveis normal e difícil. Se a formação
  **pousar**, os intrusos marcam ponto e perde-se uma vida.
  Limpar a onda inteira vale **+100** e traz uma formação
  nova no topo.
- De tempos em tempos o **pássaro negro** aparece no topo
  com aviso (“PASSARO NEGRO!”) e depois **mergulha mirando o
  canhão**. Desvie da coluna dele ou abata-o no ar (**+25**).
  Se ele acertar o canhão, os intrusos marcam ponto
  (“DELES” no placar de estado) e perde-se uma vida — como
  no original, em que o total é a diferença entre os dois
  lados.
- **Cota:** 12 intrusos abatidos (padrão) ou 20. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, abatidos/cota e vidas; a linha de
  estado mostra os pontos deles e os pássaros abatidos.

## Adaptações declaradas

- Do original vêm o canhão que move e atira, o pássaro negro
  que mergulha no jogador, o ponto dos intrusos quando o
  pássaro acerta e o total como diferença entre os lados.
- A formação de 12 que anda e desce, o aviso antes do
  mergulho, abater o pássaro por bônus, onda nova ao limpar
  a formação, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/galactic-intruders.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `galactic-intruders.wav` / `galactic-intruders.cas` | `galactic-intruders-basic.wav` / `galactic-intruders-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `galactic-intruders-mono.wav` / `galactic-intruders-mono.cas` | `galactic-intruders-mono-basic.wav` / `galactic-intruders-mono-basic.cas` |
| SG6 em blocos | `galactic-intruders-sg6.wav` / `galactic-intruders-sg6.cas` | `galactic-intruders-sg6-basic.wav` / `galactic-intruders-sg6-basic.cas` |

Na CG6, espaço azul, intrusos vermelhos, canhão e tiro
amarelos e pássaro verde-escuro. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `galactic-intruders` | `$3344` |
| `galactic-intruders-basic` | `$3522` |
| `galactic-intruders-mono` | `$3300` |
| `galactic-intruders-mono-basic` | `$34DE` |
| `galactic-intruders-sg6` | `$327D` |
| `galactic-intruders-sg6-basic` | `$345B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que move
  o canhão nas quatro direções, mira e abate intrusos,
  espera o pássaro negro aparecer, fecha a cota de 12
  desviando do mergulho, além de pausa, cota 20, nível
  difícil e derrota pelo joystick 1 parado (o pássaro e a
  formação cobram as vidas, com os pontos deles contados):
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
