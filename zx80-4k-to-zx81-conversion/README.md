# ZX80 (4K) to ZX81 Conversion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 432 da frente ZX 81 - MC 1000.
Converter um programa do ZX80 de ROM 4K
para o ZX81: ROM, RAM, ano, tela e expansão.
O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Nawabs Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica.
Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **ZX80 (4K) to ZX81 Conversion**, **Appendix
  A** de **The ZX81 Pocket Book**, de **Trevor
  Toms** (**Phipps Associates, 1981**), página
  **127**;
- o sumário do livro foi conferido na fonte
  pública: o apêndice trata de converter
  programas do ZX80 (ROM de 4K) para o ZX81.

Anti-duplicado: slug `zx80-4k-to-zx81-conversion`,
título e fonte livro+ano+página/apêndice foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto —
livres. Distinto dos outros itens do mesmo
livro já convertidos, como Pin the Tail
(p. 9), Numeric Conversion (p. 89) e os
apêndices B (p. 129), C (p. 133), D (p. 134)
e E (p. 136), e de outras conversões já
convertidas (Conversion Chart, Number Base
Conversion etc.), de fonte e tema diferentes.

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
  em ciclo, com o enunciado no quadro (linhas
  10–40): a ROM do ZX80 em KB (metade dos 8K
  do ZX81); a ROM do ZX81 em KB (o dobro dos
  4K do ZX80); a RAM base do ZX81 (1K, igual
  à do ZX80); o ano do ZX81 (1981, o seguinte
  ao ZX80 de 1980); as colunas da tela do ZX81
  (32, com 24 linhas); as linhas da tela (24,
  com 32 colunas); e a expansão de RAM comum
  (16K sobre a base de 1K).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  100); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas da tela de colunas e da
  expansão. **Cota:** 6 acertos (padrão) ou 10.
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

- O original é um apêndice de referência sobre
  converter programas do ZX80 para o ZX81;
  virou partida solo curta: quiz de 4 cartões
  sobre a conversão (ROM 4K/8K, RAM base 1K,
  ano, tela 32×24 e expansão de 16K), com
  7 perguntas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original
  vêm o tema e a conversão ZX80 → ZX81; a
  ajuda lembra diferenças práticas da
  conversão (inteiros × decimais, SLOW/FAST,
  PLOT, tokens que mudam).
- Os valores das perguntas são os fatos
  públicos das duas máquinas, declarados no
  enunciado de cada pergunta.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/zx80-4k-to-zx81-conversion.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx80-4k-to-zx81-conversion.wav` / `.cas` | `zx80-4k-to-zx81-conversion-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx80-4k-to-zx81-conversion-mono.wav` / `.cas` | `zx80-4k-to-zx81-conversion-mono-basic.wav` / `.cas` |
| SG6 em blocos | `zx80-4k-to-zx81-conversion-sg6.wav` / `.cas` | `zx80-4k-to-zx81-conversion-sg6-basic.wav` / `.cas` |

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
| `zx80-4k-to-zx81-conversion` | `$32AC` |
| `zx80-4k-to-zx81-conversion-basic` | `$348A` |
| `zx80-4k-to-zx81-conversion-mono` | `$32CF` |
| `zx80-4k-to-zx81-conversion-mono-basic` | `$34AD` |
| `zx80-4k-to-zx81-conversion-sg6` | `$3450` |
| `zx80-4k-to-zx81-conversion-sg6-basic` | `$362E` |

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
