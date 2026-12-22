# Decimal-Hexadecimal Conversion Table — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 466 da frente ZX 81 - MC 1000.
A tabela de conversão decimal/hexadecimal
vira quiz: diante de um valor da tabela,
escolhe-se, entre quatro cartões, a
conversão certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Platelayers Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas — só conto/fábula clássica
e resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Decimal-Hexadecimal Conversion Table**,
  apêndice iii de **Understanding Your ZX81
  ROM**, de **Ian Logan** (Melbourne House,
  **1981**), nas páginas finais do livro
  (a tabela do byte baixo, decimal 0–255 /
  hex 00–FF com a coluna com sinal
  −128–127, seguida da tabela do byte alto,
  decimal 0–65280; o apêndice iv, Table of
  'Key Values', fecha o livro na p. 162);
- o sumário e o corpo da edição conferem:
  o apêndice iii é a tabela de conversão
  decimal/hexadecimal. É material do ZX81,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug
`decimal-hexadecimal-conversion-table`,
título e fonte livro+ano+apêndice foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 466 —
livres. Distinto de **Decimal/hex
conversion charts** (Usborne Introduction
to Machine Code for Beginners, 1983, p. 41)
e de **Numeric Conversion** (The ZX81
Pocket Book, 1981, p. 89), já convertidos
de outras fontes. Nenhum substituto foi
abandonado por colisão nesta tarefa. A
pasta reservada
`cogitado-platelayers-apprentice-rat/` foi
renomeada para
`decimal-hexadecimal-conversion-table/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 conversões e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 conversões**,
  em ciclo, tiradas da tabela: **DEC>HEX** do
  byte baixo (0–255), **HEX>DEC** do byte
  baixo, **SINAL** (byte 128–255 lido como
  −128–−1), **ALTO** (múltiplo de 256 até
  65280 em hex), **ENDERECO** (decimal de
  16 bits em hex de 4 dígitos), **DIGITO**
  (A=10 até F=15) e **PROXIMO** (o valor
  seguinte ao hex mostrado, com volta de
  FF para 00).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos na tabela (±1, ±16,
  byte alto/baixo trocado); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de SINAL e ENDERECO.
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

- O apêndice original é uma tabela de
  referência impressa; virou partida solo
  curta: quiz de 4 cartões sobre as
  7 conversões da tabela, com valores
  sorteados, distratores vizinhos, níveis,
  tempo, vidas, cota, pontos e bônus do
  padrão da frente. Do apêndice vêm o tema,
  o título, as faixas (0–255, sinal
  −128–127, byte alto até 65280) e a ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/decimal-hexadecimal-conversion-table.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `decimal-hexadecimal-conversion-table.wav` / `.cas` | `decimal-hexadecimal-conversion-table-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `decimal-hexadecimal-conversion-table-mono.wav` / `.cas` | `decimal-hexadecimal-conversion-table-mono-basic.wav` / `.cas` |
| SG6 em blocos | `decimal-hexadecimal-conversion-table-sg6.wav` / `.cas` | `decimal-hexadecimal-conversion-table-sg6-basic.wav` / `.cas` |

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
| `decimal-hexadecimal-conversion-table` | `$38A4` |
| `decimal-hexadecimal-conversion-table-basic` | `$3A82` |
| `decimal-hexadecimal-conversion-table-mono` | `$38C7` |
| `decimal-hexadecimal-conversion-table-mono-basic` | `$3AA5` |
| `decimal-hexadecimal-conversion-table-sg6` | `$3A48` |
| `decimal-hexadecimal-conversion-table-sg6-basic` | `$3C26` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  recalcula a conversão certa a partir do
  valor mostrado, confere cartões distintos
  e a resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até
  fechar a cota de 6 pelo teclado e um acerto
  pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota por erros:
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
