# Invasion from Jupiter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 565 da frente ZX 81 - MC 1000. As naves de
Júpiter descem rumo à Terra e o canhão laser da base só
acerta se a velocidade do disparo for a certa para a altura
da nave.

## Origem e troca declarada

O cogitado reservado da sequência era **"Fossilmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Invasion from Jupiter**, da **ICL**, na fita
  **Cassette G1: Super Programs 1** da **Sinclair** para
  **ZX81** (sem expansão; a Sinclair Library o lista como
  ZX81 1K), **1982**, anunciada em Sinclair Programs,
  julho/agosto de 1982, e em Personal Computer World,
  agosto de 1982;
- o corpo foi conferido: a resenha da biblioteca de
  software da Sinclair em Sinclair User (dezembro de 1982)
  descreve o princípio do jogo — adivinhar a velocidade
  para disparar o canhão laser contra os alienígenas — e
  registra que a linha de fitas nasceu no ZX81 no início de
  1982 (a versão Spectrum é porte posterior, não a fonte).

Anti-duplicado: slug `invasion-from-jupiter`, título,
variante sem hífen e fonte fita+edição foram conferidos no
catálogo, nos catálogos das faixas B e C, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo as paralelas da
sequência 565 — livres (Galactic Invasion, já convertido, é
outro jogo). Candidatos descartados na conferência do
corpo: Generate (Sinclair Programs, set./out. 1982) é
gerador de caracteres do Spectrum, Ol' Faithful (jul./ago.
1982) é programa do ZX80 e Cube Rotate não se confirmou no
corpo da edição. A pasta reservada
`cogitado-fossilmen-apprentice-rat/` foi a origem desta
conversão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 naves), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o canhão laser na base da arena 20×10 (ou
  esquerda/direita do joystick 1); **A/Z** ajusta a
  **velocidade** do laser, de 1 a 8 (ou cima/baixo do
  joystick 1); **M** (ou fogo) dispara.
- O feixe só abate a nave da mesma coluna se a velocidade
  for a certa para a altura dela: **velocidade certa =
  8 menos a fileira da nave** — nave mais alta pede
  velocidade maior. Curto ou passado não acerta, e a nave
  continua descendo. Nave abatida vale **50 pontos** e
  outra surge no topo.
- As naves descem uma fileira por passo; nave que pousa
  custa uma vida e a frota volta ao topo.
- **Nível:** fácil/normal/difícil muda a velocidade da
  descida; no difícil são **4 naves** em campo (3 nos
  demais).
- **Cota:** 6 naves (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, naves/cota e vidas; as linhas de
  informação mostram naves e velocidade/perdas.

## Adaptações declaradas

- Da descrição pública vêm o título, a fita e o princípio:
  adivinhar a velocidade do canhão laser contra os
  alienígenas. A arena 20×10 com grade de rotas e Júpiter
  no canto, o canhão que se move na base, a regra
  velocidade = 8 − fileira, as 3/4 naves que descem em
  passo, o pouso que custa vida, a cota de 6/10, os
  níveis, as vidas, os pontos e o bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/invasion-from-jupiter.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `invasion-from-jupiter.wav` / `invasion-from-jupiter.cas` | `invasion-from-jupiter-basic.wav` / `invasion-from-jupiter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `invasion-from-jupiter-mono.wav` / `invasion-from-jupiter-mono.cas` | `invasion-from-jupiter-mono-basic.wav` / `invasion-from-jupiter-mono-basic.cas` |
| SG6 em blocos | `invasion-from-jupiter-sg6.wav` / `invasion-from-jupiter-sg6.cas` | `invasion-from-jupiter-sg6-basic.wav` / `invasion-from-jupiter-sg6-basic.cas` |

Na CG6, céu azul com grade amarela, Júpiter vermelho de
faixa amarela, naves vermelhas de cúpula amarela e canhão
vermelho sobre o solo verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada
  quando algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `invasion-from-jupiter` | `$2D94` |
| `invasion-from-jupiter-basic` | `$2F72` |
| `invasion-from-jupiter-mono` | `$2DB7` |
| `invasion-from-jupiter-mono-basic` | `$2F95` |
| `invasion-from-jupiter-sg6` | `$2E58` |
| `invasion-from-jupiter-sg6-basic` | `$3036` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  canhão/naves, alinha a coluna, ajusta a velocidade certa
  e dispara — fecha a cota de 6 pelo teclado e abate nave
  pelo joystick 1, além de descida das naves, Q inerte,
  pausa, cota 10 e derrota por pousos:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
