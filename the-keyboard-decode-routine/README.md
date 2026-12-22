# The Keyboard Decode Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 469 da frente ZX 81 - MC 1000.
A rotina de decodificação do teclado do
livro vira quiz: diante de uma pergunta
sobre a rotina, escolhe-se, entre quatro
cartões, a resposta certa, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Icemen Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The Keyboard Decode Routine**, rotina do
  **apêndice i** ("Extracts from the 8K
  Monitor Program") de **Understanding Your
  ZX81 ROM**, de **Ian Logan** (Melbourne
  House, **1981**): a rotina decodifica os
  valores de tecla, que chegam no par de
  registradores **BC**, em códigos de
  caractere do ZX81, consultando a tabela
  de caracteres em **$007E**; são **78**
  códigos de teclado, na faixa de **1 a 78**,
  e a rotina fica em **$07BD**;
- o sumário e o corpo da edição conferem:
  o apêndice i lista, nesta ordem, as
  rotinas SAVE, LOAD, Keyboard Scanning e
  Keyboard Decode. É material do ZX81, não
  de Spectrum nem de ZX80.

Anti-duplicado: slug
`the-keyboard-decode-routine`, título e
fonte livro+ano+apêndice foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes
com e sem hífen e as pastas criadas em
paralelo na sequência 469 — livres.
Distinto de **Scanning the Keyboard**,
**The Keyboard Scanning Routine**,
**Table of Key Values** e **The SAVE/LOAD
Command Routine**, já convertidos.
Substitutos abandonados por colisão nesta
tarefa: **Echochamber** (p. 70 de Getting
Acquainted With Your ZX81), que é o
**Echo Chamber** já convertido de Making
the Most of Your ZX81; e **1K Extra Games**
(pp. 107–109 do mesmo livro), pois outro
conversor da sequência 469 criou a pasta
`1k-extra-games/` em paralelo antes do
renomear desta pasta — o substituto foi
abandonado e este foi escolhido no lugar.
A pasta reservada
`cogitado-icemen-apprentice-rat/` foi
renomeada para
`the-keyboard-decode-routine/` só após
confirmar que o destino não existia.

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
  em ciclo, tiradas da rotina: **DECODE?**
  (valor da tecla vira código), **CODIGOS?**
  (são 78 códigos), **FAIXA?** (de 1 a 78),
  **TABELA?** (tabela de caracteres em
  $007E), **ROTINA?** (rotina em $07BD),
  **REGISTRO?** (valor chega no par BC) e
  **APENDICE?** (apêndice i do livro).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (SOM/COR/NUMERO,
  40/64/128, 40/99/255, 07BD/4000/0000,
  007E/02BB/0A2A, HL/DE/AF, II/III/IV);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de TABELA e ROTINA.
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

- A rotina original é texto de referência do
  monitor de 8K; virou partida solo curta:
  quiz de 4 cartões sobre as 7 perguntas da
  rotina, com distratores vizinhos, níveis,
  tempo, vidas, cota, pontos e bônus do
  padrão da frente. Da rotina vêm o tema, o
  título e os fatos (código, 78 códigos,
  faixa 1 a 78, tabela em $007E, rotina em
  $07BD, par BC, apêndice i).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-keyboard-decode-routine.c`) gera
três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-keyboard-decode-routine.wav` / `.cas` | `the-keyboard-decode-routine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-keyboard-decode-routine-mono.wav` / `.cas` | `the-keyboard-decode-routine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-keyboard-decode-routine-sg6.wav` / `.cas` | `the-keyboard-decode-routine-sg6-basic.wav` / `.cas` |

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
| `the-keyboard-decode-routine` | `$354F` |
| `the-keyboard-decode-routine-basic` | `$372D` |
| `the-keyboard-decode-routine-mono` | `$3572` |
| `the-keyboard-decode-routine-mono-basic` | `$3750` |
| `the-keyboard-decode-routine-sg6` | `$36F3` |
| `the-keyboard-decode-routine-sg6-basic` | `$38D1` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da rotina,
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
