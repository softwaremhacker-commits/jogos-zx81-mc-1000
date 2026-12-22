# Guillotine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 364 da frente ZX 81 - MC 1000. Adivinhe a palavra
letra a letra antes que a lâmina desça sobre o prisioneiro —
acerto levanta a lâmina, erro desce dois degraus e o carrasco
puxa a corda de tempos em tempos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cock and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Guillotine**, de **Grahame Chidwick**, type-in para
  **ZX81** em BASIC;
- publicado na seção **The ZX81 At Play** da ***ZX Computing***,
  **junho/julho de 1983**, **p. 106** — a mesma página de
  Computer Golf e Ladder Landings, conforme o índice de
  type-ins da revista (jogo, ZX81, BASIC);
- não confundir com o **Guillotine** de ZX Spectrum da
  Greenweld (1983), outro programa, de outra máquina.

Anti-duplicado: slug `guillotine`, título, autor e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-cock-mouse/` foi renomeada para
`guillotine/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 palavras), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada palavra mostra o **tema** como dica, o relógio e o
  degrau da lâmina (`ANIMAL T42 L2`), os traços da palavra e o
  **alfabeto A–Z** embaixo. **O/P** e **A/Z** movem o cursor
  entre as letras e **M** (ou fogo) confirma o chute. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Letra certa** revela todas as ocorrências, vale
  **10 + 5 por nível** por ocorrência e **levanta a lâmina 1
  degrau**. **Letra errada** vira um ponto no alfabeto e
  **desce a lâmina 2 degraus**. Repetir letra já tentada não
  conta nem penaliza.
- O **carrasco** cruza a praça de tempos em tempos (aviso
  “CARRASCO VEM!”); ao chegar, **puxa a corda** e a lâmina
  desce mais 1 degrau. Se a lâmina chegar ao degrau 8 — ou o
  relógio zerar — ela cai, custa uma vida e a palavra é
  revelada (“ERA …”).
- Completar a palavra salva o prisioneiro e vale
  **100 + 25 por nível + segundos restantes + 10 por degrau
  de folga** da lâmina.
- **Nível fácil:** palavras de 4–5 letras, 60 s, lâmina começa
  no degrau 2. **Normal:** 6 letras, 45 s, degrau 3.
  **Difícil:** 7–8 letras, 30 s, degrau 4. São 18 palavras
  próprias em pt-BR sem acentos, 6 por nível.
- **Cota:** 3 palavras salvas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, palavras salvas/cota e vidas.

## Adaptações declaradas

- Do original vêm o título e a ideia da guilhotina como
  ameaça do jogo de adivinhar; palavras, temas, alfabeto
  navegável, lâmina que sobe no acerto e desce no erro, o
  carrasco que puxa a corda, relógio por palavra, pontos,
  vidas, cota e bônus são a recriação/adaptação declarada,
  no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/guillotine.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `guillotine.wav` / `guillotine.cas` | `guillotine-basic.wav` / `guillotine-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `guillotine-mono.wav` / `guillotine-mono.cas` | `guillotine-mono-basic.wav` / `guillotine-mono-basic.cas` |
| SG6 em blocos | `guillotine-sg6.wav` / `guillotine-sg6.cas` | `guillotine-sg6-basic.wav` / `guillotine-sg6-basic.cas` |

Na CG6, céu azul, estrutura e letras amarelas, lâmina e
carrasco vermelhos, chão, multidão e letras certas verdes.
Na RG6, desenho preto sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos e o alfabeto em fonte de blocos.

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
| `guillotine` | `$3638` |
| `guillotine-basic` | `$3816` |
| `guillotine-mono` | `$35C7` |
| `guillotine-mono-basic` | `$37A5` |
| `guillotine-sg6` | `$35BD` |
| `guillotine-sg6-basic` | `$379B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  palavra, espera o carrasco puxar a corda, acerta e erra
  letras de propósito, repete letra tentada, salva as 3
  palavras da cota pelo teclado, deixa o tempo esgotar, além
  de pausa, cota 5, nível difícil e derrota pelo joystick 1:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
