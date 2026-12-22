# Adding Bytes from Memory — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 426 da frente ZX 81 - MC 1000. Somar
bytes da memória: carregar um byte no
acumulador, somar outro byte guardado na
memória e guardar o resultado. O jogador
escolhe a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Templars Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Adding Bytes from Memory**, capítulo de
  **Usborne Introduction to Machine Code for
  Beginners**, de **Lisa Watts** e **Mike
  Wharton**, **Usborne**, **1983**, página **27**;
- o sumário e o corpo do livro foram conferidos:
  o livro é para computadores Z80/6502 e cita o
  Spectrum e o ZX81 (Timex 2000 e 1000); o
  capítulo ensina a somar dois bytes guardados
  na memória, usando o acumulador, e a guardar
  o resultado de volta na memória.

Anti-duplicado: slug `adding-bytes-from-memory`,
título e fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres (não
confundir com Adding Machine, Adding to the
Programs nem Changing and Adding to the Program,
de outras fontes). Os capítulos vizinhos do
mesmo livro não foram reusados, e os substitutos
dos outros conversores da sequência não colidem
com este.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): a soma de dois bytes
  da memória (MEM10+MEM11); a soma de três
  bytes A+B+C; o byte que falta para o total;
  o acumulador somando o mesmo byte duas vezes;
  em que endereço o resultado é guardado; o
  byte somado a ele mesmo; e a soma A+B mais 10.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  16); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do endereço e da
  soma e +10. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo que ensina a somar
  bytes da memória em código de máquina (com o
  ZX81 entre os computadores do livro); virou
  partida solo curta: quiz de 4 cartões sobre o
  capítulo, 7 perguntas girando com valores
  sorteados, distratores, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm o tema e o conteúdo
  perguntado (byte da memória, acumulador, soma
  e resultado guardado).
- As perguntas dos três bytes, do byte que
  falta, do acumulador, do endereço, dele mesmo
  e da soma e +10 são exercícios sobre o mesmo
  conteúdo; todas as somas ficam dentro de um
  byte (0 a 255), sem vai-um.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/adding-bytes-from-memory.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `adding-bytes-from-memory.wav` / `.cas` | `adding-bytes-from-memory-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `adding-bytes-from-memory-mono.wav` / `.cas` | `adding-bytes-from-memory-mono-basic.wav` / `.cas` |
| SG6 em blocos | `adding-bytes-from-memory-sg6.wav` / `.cas` | `adding-bytes-from-memory-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `adding-bytes-from-memory` | `$357D` |
| `adding-bytes-from-memory-basic` | `$375B` |
| `adding-bytes-from-memory-mono` | `$35A0` |
| `adding-bytes-from-memory-mono-basic` | `$377E` |
| `adding-bytes-from-memory-sg6` | `$3721` |
| `adding-bytes-from-memory-sg6-basic` | `$38FF` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa da forma e do valor
  perguntado, confere distratores distintos e
  na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
