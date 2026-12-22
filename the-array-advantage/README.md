# The Array Advantage — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 440 da frente ZX 81 - MC 1000.
Vetores e matrizes: elementos livres, linhas,
colunas, índices e bytes. O jogador escolhe
a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Throwers Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **The Array Advantage**, type-in
  TS1000/ZX81 de **Sharon Aker** na revista
  **SYNC**, vol. 4, nº 2, março/abril de
  **1984**, páginas **28–33**;
- no sumário, “Understanding and using
  arrays”; catalogado no Timex/Sinclair
  Computers como TS 1000, type-in program —
  não é programa só de Spectrum nem de ZX80.

Anti-duplicado: slugs `the-array-advantage`
e `array-advantage`, título e fonte
revista+edição+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen e com/sem “the” — livres (arrays,
arrays-of-strings, in-glorious-array e
drawing-pictures-and-storing-them-in-an-array
são outros títulos; SYNC v4n2 pp. 28–33 sem
uso anterior).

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
  no quadro (linhas 10–40): os elementos livres
  de um vetor de A com B usados (A−B); os
  elementos de uma matriz de A linhas e B
  colunas (A×B); os que restam de um vetor de A
  com B lidos (A−B); as linhas de um total de A
  com B por linha (A/B exato); o total de A
  vetores de tamanho B mais 10 de cabeçalho
  (A×B+10); os bytes que sobram de A gastando B
  vetores de 4 (A−4B); e o total de A índices
  com passo B mais 5 (A×B+5).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas dos vetores e dos
  índices. **Cota:** 6 acertos (padrão) ou 10.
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

- O artigo original ensina a entender e usar
  arrays (vetores e matrizes) no TS1000/ZX81;
  virou partida solo curta: quiz de 4 cartões
  sobre livres, elementos, resto, linhas,
  cabeçalho, sobra e índices, 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente. Do
  artigo vêm o tema e os conceitos de vetor e
  matriz.
- As regras de cada conta (cabeçalho de 10,
  vetores de 4 bytes, mais 5 nos índices) são
  valores redondos de exercício, declarados no
  enunciado de cada pergunta e na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-array-advantage.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-array-advantage.wav` / `.cas` | `the-array-advantage-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-array-advantage-mono.wav` / `.cas` | `the-array-advantage-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-array-advantage-sg6.wav` / `.cas` | `the-array-advantage-sg6-basic.wav` / `.cas` |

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
| `the-array-advantage` | `$3489` |
| `the-array-advantage-basic` | `$3667` |
| `the-array-advantage-mono` | `$34AC` |
| `the-array-advantage-mono-basic` | `$368A` |
| `the-array-advantage-sg6` | `$362D` |
| `the-array-advantage-sg6-basic` | `$380B` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores A e B,
  recalcula a resposta certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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
