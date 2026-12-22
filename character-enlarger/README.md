# Character Enlarger — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 325 da frente ZX 81 - MC 1000. Um caractere é
ampliado seis vezes no centro da tela e você precisa dizer
qual é, escolhendo entre quatro cartões — enquanto um borrão
de tinta cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Charcoal-Burner
and the Fuller”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (que já
servira de cogitado em troca anterior da frente). Pela regra
de troca, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Character Enlarger**, de **Paul Baylis** (Grey College,
  Durham), programa curto para **ZX81 16K**;
- publicado na ***Sinclair Programs***, **julho de 1983**,
  **página 36** — conferido no sumário (coluna ZX-81) e no
  corpo da edição;
- o corpo da edição confere a mecânica original: o programa
  amplia letras e alguns caracteres a **seis vezes** o tamanho
  normal; pede a letra a ampliar e as coordenadas X e Y do
  canto superior esquerdo (5 e 5 põem a letra no topo esquerdo
  da tela) e rejeita automaticamente os caracteres que não
  consegue ampliar.

Anti-duplicado: slug `character-enlarger`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Eyeball Characters** e **Tunnels and Trolls
Character Generator**, já convertidos, são outros títulos, de
outras fontes e outras mecânicas. A pasta reservada
`cogitado-charcoal-burner/` foi renomeada para
`character-enlarger/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: o jogo foi
recriado a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra um **caractere ampliado 6×** dentro da
  moldura vermelha, com uma **lupa** voando sobre ela, e
  **quatro cartões** embaixo: um certo e três caracteres
  vizinhos no alfabeto. **O/P** e **A/Z** movem o cursor entre
  os cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** letra inteira ampliada, 30 s por pergunta.
  **Normal:** alguns pontos da letra apagados, 25 s.
  **Difícil:** mais pontos apagados, piscando em vermelho,
  20 s. O repertório é A–Z e 0–9.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  letra certa (“ERA …”).
- O **borrão de tinta** cruza o topo de tempos em tempos
  (aviso “BORRAO VEM!”); se chegar ao fim antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta e o tempo com os acertos (`TEMPO 25 AC 2`).

## Adaptações declaradas

- O original é um utilitário de ampliação, sem jogo: aqui a
  ampliação 6× vira a pergunta — identificar o caractere
  ampliado entre quatro cartões. O glifo 3×5 ampliado, a
  moldura, as réguas, as prateleiras e a lupa são desenhos
  próprios; os cartões errados são caracteres vizinhos no
  alfabeto.
- Os pontos apagados/piscando por nível, o borrão que rouba
  tempo, o relógio por pergunta, pontos, vidas, cota e bônus
  são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/character-enlarger.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `character-enlarger.wav` / `character-enlarger.cas` | `character-enlarger-basic.wav` / `character-enlarger-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `character-enlarger-mono.wav` / `character-enlarger-mono.cas` | `character-enlarger-mono-basic.wav` / `character-enlarger-mono-basic.cas` |
| SG6 em blocos | `character-enlarger-sg6.wav` / `character-enlarger-sg6.cas` | `character-enlarger-sg6-basic.wav` / `character-enlarger-sg6-basic.cas` |

Na CG6, fundo azul, letra ampliada e lupa amarelas, moldura e
borrão vermelhos, réguas e chão verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `character-enlarger` | `$3305` |
| `character-enlarger-basic` | `$34E3` |
| `character-enlarger-mono` | `$328F` |
| `character-enlarger-mono-basic` | `$346D` |
| `character-enlarger-sg6` | `$3298` |
| `character-enlarger-sg6-basic` | `$3476` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o borrão cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
