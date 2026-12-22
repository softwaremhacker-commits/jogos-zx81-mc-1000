# The 'FP-Calculator' Restart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 470 da frente ZX 81 - MC 1000.
O restart da calculadora de ponto
flutuante do ZX81 vira quiz: diante de
uma pergunta sobre o restart, escolhe-se,
entre quatro cartões, a resposta certa,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Scrapmen Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'FP-Calculator' Restart**, seção da
  listagem da **Parte A** de **The Complete
  Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan e Frank
  O'Hara** (Melbourne House, **1982**): o
  restart em 0028 salta direto para a
  calculadora de ponto flutuante em 199D;
  depois do RST 0028 vem a sequência de
  literais da calculadora, e o byte 34
  (END-CALC) encerra a operação; a
  calculadora em si é tratada na Parte B
  do livro;
- o sumário e o corpo da edição conferem:
  a Parte A lista os restarts no início da
  listagem e o corpo traz a seção
  FP-CALCULATOR em 0028 com o salto para
  199D e a seção END-CALC logo depois. É
  material do ZX81/TS1000, não de Spectrum
  nem de ZX80.

Anti-duplicado: slug
`the-fp-calculator-restart`, título e fonte
livro+ano+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen (`fp-calculator-restart`,
`floating-point-calculator`) e as pastas
criadas em paralelo na sequência 470 —
livres. Distinto de **The 'Print a
Character' Restart** (outra seção da mesma
Parte A, sequência 468) e de **Extracts
from the 8K Monitor Program** (apêndice de
outro livro, sequência 467), já convertidos
de outras fontes/seções. Nenhum substituto
foi abandonado por colisão nesta tarefa. A
pasta reservada
`cogitado-scrapmen-apprentice-rat/` foi
renomeada para `the-fp-calculator-restart/`
só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas do restart: **INICIO** (o
  restart fica em 0028), **SALTO** (salta direto
  para 199D), **TIPO** (a calculadora trabalha
  com números de ponto flutuante), **FIM** (o
  byte 34 encerra a operação), **BYTE 34** (o
  byte 34 chama-se END-CALC), **LITERAIS**
  (depois do RST vem a série de literais) e
  **PARTE** (a calculadora em si fica na
  Parte B do livro).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (0010/0020/0030,
  1990/19A0/1A00, INTEIRO/TEXTO/GRAFICO,
  00/FF/28, START/ERROR/PRINT,
  NOME/FITA/TELA, A/C/D); **M** (ou
  fogo) confirma. Erro ou tempo esgotado
  custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de INICIO e LITERAIS.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é uma listagem comentada
  da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as
  7 perguntas do restart, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (0028, salto para 199D, ponto flutuante,
  byte 34, END-CALC, literais, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-fp-calculator-restart.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-fp-calculator-restart.wav` / `.cas` | `the-fp-calculator-restart-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-fp-calculator-restart-mono.wav` / `.cas` | `the-fp-calculator-restart-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-fp-calculator-restart-sg6.wav` / `.cas` | `the-fp-calculator-restart-sg6-basic.wav` / `.cas` |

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
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `the-fp-calculator-restart` | `$3568` |
| `the-fp-calculator-restart-basic` | `$3746` |
| `the-fp-calculator-restart-mono` | `$358B` |
| `the-fp-calculator-restart-mono-basic` | `$3769` |
| `the-fp-calculator-restart-sg6` | `$370C` |
| `the-fp-calculator-restart-sg6-basic` | `$38EA` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa do restart,
  cartões distintos e resposta única, move
  o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além
  de Q inerte, pausa, cota 10 e derrota por
  erros:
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
