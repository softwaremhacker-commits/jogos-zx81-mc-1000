# Execution — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 358 da frente ZX 81 - MC 1000. Jogo de palavras em
forma de forca: chute as letras da palavra oculta antes que
os 7 erros desenhem o prisioneiro inteiro — e cuidado com o
corvo, que cruza o céu para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tortoise and
the Dog”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Execution**, de **Paul Toland**, type-in para **ZX81
  16K** na ***ZX Computing*** de **dezembro de 1982/janeiro
  de 1983**, **pp. 91–92**, no artigo *Starting off at the
  sharp end*;
- o sumário da edição confere o corpo: “EXECUTION and
  ANAGRAMS are two great word games written by Paul Toland
  for the 16K ZX81”, ao lado de *Crasher*, de Dilwyn Jones,
  para 1K, na mesma matéria — ou seja, é ZX81 mesmo, não
  Spectrum nem ZX80.

Anti-duplicado: slug `execution`, título, autor e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado por colisão: *3-Dimensional Cubes*, da mesma
edição da ZX Computing (p. 37), já convertido como
**Three-Dimensional Cubes** com a grafia por extenso; e
*Four in a Row* (ZX Computing, agosto/setembro de 1982,
p. 106), variante do **Connect Four** já convertido. A pasta
reservada `cogitado-tortoise-dog/` foi renomeada para
`execution/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública (jogo
de palavras para ZX81 16K), com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada palavra aparece em **tracinhos**, com o **tema** como
  dica e o relógio ao lado. Embaixo, o **alfabeto** em duas
  fileiras: **O/P** e **A/Z** movem o cursor e **M** (ou
  fogo) chuta a letra. No joystick 1, as direções e o fogo
  fazem o mesmo.
- Letra certa revela todas as ocorrências e vale **10 pontos
  por letra**; a letra fica verde no alfabeto. Letra errada
  fica vermelha e **desenha uma parte do prisioneiro** no
  contorno verde (cabeça, corpo, braços, pernas e o fim):
  **7 erros** e a forca vence — custa uma vida e mostra a
  palavra (“ERA …”). Chutar letra repetida não pune
  (“LETRA JA FOI!”).
- Completar a palavra salva o prisioneiro e vale **50 + 25
  por nível + segundos restantes**.
- **Nível fácil:** palavras de 4–5 letras com tema, 45 s.
  **Normal:** 6 letras com tema, 40 s. **Difícil:** 7–8
  letras **sem dica**, 35 s. Tempo esgotado custa uma vida
  e mostra a palavra.
- O **corvo** cruza o topo de tempos em tempos (aviso “CORVO
  VEM!”); se chegar à forca antes de você completar a
  palavra, rouba **5 s** do relógio.
- **Cota:** 6 palavras salvas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, palavras salvas/cota e vidas; o
  tema e o tempo vão na linha acima dos tracinhos.

## Adaptações declaradas

- Palavras e temas são próprios, em pt-BR sem acentos (6 por
  nível, 18 no total); do original vêm o título, o autor, a
  fonte e ser um jogo de palavras para ZX81 16K — a forca de
  chutar letras é a recriação declarada a partir do título
  *Execution*.
- O alfabeto com cursor, o contorno do prisioneiro que se
  completa a cada erro, o carrasco ao lado da plataforma, o
  corvo que rouba tempo, o relógio por palavra, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/execution.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `execution.wav` / `execution.cas` | `execution-basic.wav` / `execution-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `execution-mono.wav` / `execution-mono.cas` | `execution-mono-basic.wav` / `execution-mono-basic.cas` |
| SG6 em blocos | `execution-sg6.wav` / `execution-sg6.cas` | `execution-sg6-basic.wav` / `execution-sg6-basic.cas` |

Na CG6, céu azul, forca e prisioneiro amarelos, corda, corvo
e carrasco em vermelho, contorno e chão verdes, letra certa
verde e errada vermelha no alfabeto. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e o alfabeto
em fonte de blocos.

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
| `execution` | `$3635` |
| `execution-basic` | `$3813` |
| `execution-mono` | `$35C4` |
| `execution-mono-basic` | `$37A2` |
| `execution-sg6` | `$35CE` |
| `execution-sg6-basic` | `$37AC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  palavra oculta e o alfabeto, espera o corvo cruzar e roubar
  tempo, erra e repete letra de propósito, salva 6 palavras
  pelo teclado fechando a cota, deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo joystick 1
  perdendo 3 palavras com 7 erros cada:
  - CG6: **116/116**;
  - RG6: **117/117** (checagem extra preto sobre branco);
  - SG6: **116/116**.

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
