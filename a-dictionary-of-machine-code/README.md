# A Dictionary of Machine Code — ZX81/TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 460 da frente ZX 81 - MC 1000.
O capítulo-dicionário das instruções do livro de
código de máquina do ZX81: diante de um cartão
sobre o capítulo e o sumário do livro, o jogador
escolhe o número certo entre quatro, antes que
o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Coachmen Apprentice and the Rat"**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **A Dictionary of Machine Code**, capítulo
  **8**, página **63**, de **Mastering Machine
  Code on Your ZX81 or ZX80**, de **Toni
  Baker**
  (**1981**);
- é o capítulo que explica todas as
  instruções de código de máquina do ZX, em
  livro do ZX81 (e do ZX80) — não é item só
  de Spectrum.

Anti-duplicado: slug `a-dictionary-of-machine-code`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen (`adictionaryofmachinecode`) —
livres. Outros capítulos do mesmo livro ainda
não convertidos são outros títulos/fontes.

Nenhuma ROM, código, arte, listagem ou texto
foi copiado: a mecânica foi recriada a partir
do título e da descrição pública (sumário do
livro), com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 situações**,
  em ciclo, com o cartão no quadro (linhas
  10–40): o número do **capítulo** (8); a
  página inicial do capítulo (63); a página do
  capítulo anterior, *Printing Things to the
  Screen* (55); a página do capítulo seguinte,
  *A Program to Help You Debug* (75); o ano do livro (1981, cartão 81); o
  total de **capítulos** (17); e a página dos
  **apêndices** (165).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e
  distratores vizinhos; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida, e a mensagem mostra o número certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas situações do ano e dos apêndices.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original é texto técnico, um
  dicionário de instruções; virou partida solo curta:
  quiz de 4 cartões sobre sete números do
  capítulo e do sumário público do livro
  (capítulo, páginas, ano e total), com
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do
  capítulo vêm o tema (dicionário de
  instruções) e a página 63.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-dictionary-of-machine-code.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-dictionary-of-machine-code.wav` / `.cas` | `a-dictionary-of-machine-code-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-dictionary-of-machine-code-mono.wav` / `.cas` | `a-dictionary-of-machine-code-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-dictionary-of-machine-code-sg6.wav` / `.cas` | `a-dictionary-of-machine-code-sg6-basic.wav` / `.cas` |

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
| `a-dictionary-of-machine-code` | `$316F` |
| `a-dictionary-of-machine-code-basic` | `$334D` |
| `a-dictionary-of-machine-code-mono` | `$3192` |
| `a-dictionary-of-machine-code-mono-basic` | `$3370` |
| `a-dictionary-of-machine-code-sg6` | `$3313` |
| `a-dictionary-of-machine-code-sg6-basic` | `$34F1` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a situação, recalcula o número
  certo, confere distratores distintos e na
  faixa, move o cursor 2×2 nos quatro sentidos,
  confirma o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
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
