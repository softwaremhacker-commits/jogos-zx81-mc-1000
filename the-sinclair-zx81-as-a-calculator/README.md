# The Sinclair ZX81 as a Calculator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 450 da frente ZX 81 - MC 1000.
O capítulo da calculadora do manual do
ZX81: com `PRINT` e uma expressão, a
máquina calcula — respeitando a prioridade
das operações. O jogador escolhe o
resultado certo entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Collectors Apprentice and the Rat”** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas. Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The Sinclair ZX81 as a Calculator**,
  capítulo **4**, página **23**, de **ZX81
  BASIC Programming**, de **Steven Vickers**
  (Sinclair Research, 2ª edição, **1981**);
- no sumário o capítulo aparece como “The
  Sinclair ZX81 as a pocket calculator” e no
  corpo como “as a calculator” — é o capítulo
  do `PRINT` como calculadora no ZX81:
  `+ - * / **`, prioridade das operações,
  parênteses, notação científica com `E` e
  `PRINT` com vírgula e ponto-e-vírgula — não
  type-in só de Spectrum nem de ZX80.

Anti-duplicado: slug
`the-sinclair-zx81-as-a-calculator`, título
(inclusive a variante “pocket calculator” do
sumário) e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (`calculator-emulator`,
`bill-calculator` e `area-calculator` são
outros títulos e outras fontes).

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
  em ciclo, com operandos sorteados e o
  enunciado no quadro (linhas 10–40), no estilo
  de listagem BASIC: `PRINT a+b*c` (prioridade
  do `*`); `PRINT (a+b)*c` (parênteses);
  `PRINT a**2-b` (potência); `PRINT aE2+b`
  (notação científica, `aE2 = a*100`);
  `PRINT a-b**2`; `PRINT a/b+c` (divisão
  exata); e a prioridade (de 1 a 16) de `**`,
  `*`, `+` ou do menos unário, com
  `PRINT 1,2;3` no quadro.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas `a-b**2` e da
  prioridade. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina a usar o ZX81
  como calculadora; virou partida solo curta:
  quiz de 4 cartões sobre prioridade,
  parênteses, potência, notação `E`, divisão
  e valores de prioridade, com operandos
  sorteados, distratores, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Do capítulo vêm o tema, os
  operadores e as prioridades (`**` 10, menos
  unário 9, `*`/`/` 8, `+`/`-` 6).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-sinclair-zx81-as-a-calculator.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-sinclair-zx81-as-a-calculator.wav` / `.cas` | `the-sinclair-zx81-as-a-calculator-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-sinclair-zx81-as-a-calculator-mono.wav` / `.cas` | `the-sinclair-zx81-as-a-calculator-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-sinclair-zx81-as-a-calculator-sg6.wav` / `.cas` | `the-sinclair-zx81-as-a-calculator-sg6-basic.wav` / `.cas` |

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
| `the-sinclair-zx81-as-a-calculator` | `$35FF` |
| `the-sinclair-zx81-as-a-calculator-basic` | `$37DD` |
| `the-sinclair-zx81-as-a-calculator-mono` | `$3622` |
| `the-sinclair-zx81-as-a-calculator-mono-basic` | `$3800` |
| `the-sinclair-zx81-as-a-calculator-sg6` | `$37A3` |
| `the-sinclair-zx81-as-a-calculator-sg6-basic` | `$3981` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os operandos,
  recalcula o resultado da expressão, confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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
