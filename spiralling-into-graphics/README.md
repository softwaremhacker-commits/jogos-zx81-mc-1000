# Spiralling into Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 574 da frente ZX 81 - MC 1000. Um
espirografo desenha o modelo pontilhado: ajuste
pétalas, tamanho e onda até a sua roseta coincidir
com ele, antes que o tempo e as tentativas acabem.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Jacksonvillemen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse título
nas buscas. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Spiralling into Graphics**, de **Keith Hewson**,
  type-in ZX81 16K na revista *ZX Computing*, dezembro
  de 1982/janeiro de 1983, pp. 43–44;
- o corpo da edição foi conferido: é um programa de
  espirografo (Spirograph) para o ZX81 16K, que gera
  até padrões “impossíveis” — não é Spectrum nem ZX80.

Anti-duplicado: slug `spiralling-into-graphics`,
título, variantes com e sem hífen
(`spirallingintographics`) e fonte+edição+página foram
conferidos nos 3 catálogos, em `repo/` e em todas as
pastas `sequencia-*/` das três faixas, incluindo as
paralelas das sequências 573 e 574 — livres. Square
Spiral, Overlapping Spirals e Spiral Plot/Unplot, já
convertidos, são outros programas. A pasta reservada
`cogitado-jacksonvillemen-apprentice-rat/` foi
renomeada para `spiralling-into-graphics/` logo ao
decidir o substituto, após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 desenhos),
  **H** abre a ajuda com um exemplo, e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada desenho é uma roseta de espirografo com 3
  medidas escondidas: **P** pétalas (3–9), **T**
  tamanho (3–7) e **O** onda (1–5). O modelo aparece
  pontilhado e a sua roseta, em traço contínuo. **O/P**
  escolhe a medida (marcada com `>`), **A/Z** aumenta
  ou diminui o valor (ou as direções do joystick 1) e
  **M** (ou fogo) confirma o desenho. Acertar as 3
  medidas vale 100 pontos, mais bônus pelo tempo que
  sobrou e pelas tentativas restantes.
- São **3 tentativas** por desenho. Confirmar errado
  mostra as setas de erro — **+** a medida deve subir,
  **−** deve descer, **=** já está certa — conforme o
  nível: no fácil (60 s por desenho) as setas ficam
  sempre visíveis; no normal (45 s), aparecem depois
  do primeiro erro; no difícil (30 s), só aparece a
  contagem de medidas certas. Esgotar as tentativas,
  ou deixar o tempo acabar, custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, desenhos/cota e vidas; a
  linha de informação mostra o número do desenho e o
  tempo restante.

## Adaptações declaradas

- No original, o programa só desenha os padrões do
  espirografo a partir dos parâmetros. Aqui o padrão
  virou modelo a igualar: as 3 medidas (pétalas,
  tamanho e onda) são sorteadas e escondidas, e a sua
  roseta é ajustada ao vivo sobre o modelo pontilhado.
- Níveis, cota 6/10, tentativas, vidas, pontos e bônus
  são acréscimos do padrão da frente para partida solo
  curta. Do original vêm o espirografo no ZX81 e os
  padrões de roseta gerados por parâmetros.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/spiralling-into-graphics.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spiralling-into-graphics.wav` / `spiralling-into-graphics.cas` | `spiralling-into-graphics-basic.wav` / `spiralling-into-graphics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spiralling-into-graphics-mono.wav` / `spiralling-into-graphics-mono.cas` | `spiralling-into-graphics-mono-basic.wav` / `spiralling-into-graphics-mono-basic.cas` |
| SG6 em blocos | `spiralling-into-graphics-sg6.wav` / `spiralling-into-graphics-sg6.cas` | `spiralling-into-graphics-sg6-basic.wav` / `spiralling-into-graphics-sg6-basic.cas` |

Na CG6, fundo verde, a sua roseta e os textos amarelos
e o modelo pontilhado vermelho. Na RG6, desenhos
pretos sobre fundo branco, o modelo em pontos. Na
SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: a arena só é redesenhada quando
  uma medida muda, e só as linhas alteradas são
  reescritas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `spiralling-into-graphics` | `$3537` |
| `spiralling-into-graphics-basic` | `$3715` |
| `spiralling-into-graphics-mono` | `$3559` |
| `spiralling-into-graphics-mono-basic` | `$3737` |
| `spiralling-into-graphics-sg6` | `$36EB` |
| `spiralling-into-graphics-sg6-basic` | `$38C9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere as
  faixas e a coerência das 3 medidas do modelo e da
  sua roseta, a contagem de medidas certas, as
  tentativas e as linhas de estado, erra de propósito
  para ver as setas, joga pelo teclado ajustando as
  medidas até cumprir a cota de 6 desenhos (com vida
  extra na metade), testa pausa/R/T, cota 10, Q inerte,
  e pelo joystick 1 vence um desenho e depois confirma
  errado até perder as vidas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
