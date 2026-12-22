# The Keyboard Scanning Routine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 469 da frente ZX 81 - MC 1000.
A rotina de varredura do teclado do ZX81
vira quiz: diante de uma pergunta sobre a
rotina, escolhe-se, entre quatro cartões,
a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Nightwatchmen Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **The Keyboard Scanning Routine**,
  terceira rotina do **apêndice i**, de
  **Understanding Your ZX81 ROM**, de
  **Ian Logan** (Melbourne House, **1981**):
  a rotina do monitor de 8K que lê as linhas
  do teclado a partir da porta FEFE, faz
  8 leituras, monta o valor final da tecla
  em HL e testa a linha 6 para o padrão
  UK/USA do ZX81; começa no endereço 02BB
  e remete ao apêndice iv, a tabela de
  valores das teclas;
- o sumário e o corpo da edição conferem:
  o sumário lista a rotina entre os extratos
  do monitor do apêndice i (SAVE, LOAD,
  Keyboard Scanning e Keyboard Decode) e o
  corpo traz o cabeçalho "Keyboard Scanning
  Routine" com os comentários citados. É
  material do ZX81, não de Spectrum nem
  de ZX80.

Anti-duplicado: slug
`the-keyboard-scanning-routine`, título e fonte
livro+ano+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen e as pastas criadas em paralelo
na sequência 469 — livres. Distinta das
rotinas SAVE e LOAD do mesmo apêndice i.
Substitutos abandonados por colisão nesta
tarefa: **About This Book** (The ZX81 Pocket
Book, 1981, seção 1.1, p. 5 — slug já
convertido, de Computer Spacegames),
**Fruit Machine** (The ZX81 Pocket Book,
1981, p. 91 — já convertido na sequência
21) e **The LOAD Command Routine**
(Understanding Your ZX81 ROM, 1981,
apêndice i, p. 151 — pasta com esse slug
criada em paralelo na sequência 469 por
outro conversor; abandonado antes do
renomeio). A pasta reservada
`cogitado-nightwatchmen-apprentice-rat/`
foi renomeada para `the-keyboard-scanning-routine/`
só após confirmar que o destino não existia.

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
  em ciclo, tiradas da rotina: **INICIO**
  (começa em 02BB), **PORTA** (primeira linha
  lida pela porta FEFE), **LINHAS** (8
  leituras), **VALOR** (valor final da tecla
  em HL), **PADRAO** (linha 6 testa o padrão
  UK/USA), **APENDICE** (tabela de valores
  das teclas no apêndice iv) e **VARRE**
  (lê as linhas do teclado).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (0340/07BD/02C1,
  FEFF/FFFE/00FE, 5/40/64, BC/DE/AF);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de VALOR e PADRAO.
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

- A seção original é listagem comentada da
  rotina; virou partida solo curta: quiz de
  4 cartões sobre as 7 perguntas da rotina,
  com distratores vizinhos, níveis, tempo,
  vidas, cota, pontos e bônus do padrão da
  frente. Da seção vêm o tema, o título e os
  fatos (início 02BB, porta FEFE, 8 leituras,
  valor em HL, padrão UK/USA, apêndice iv e
  varredura do teclado).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-keyboard-scanning-routine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-keyboard-scanning-routine.wav` / `.cas` | `the-keyboard-scanning-routine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-keyboard-scanning-routine-mono.wav` / `.cas` | `the-keyboard-scanning-routine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-keyboard-scanning-routine-sg6.wav` / `.cas` | `the-keyboard-scanning-routine-sg6-basic.wav` / `.cas` |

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
| `the-keyboard-scanning-routine` | `$35BD` |
| `the-keyboard-scanning-routine-basic` | `$379B` |
| `the-keyboard-scanning-routine-mono` | `$35E0` |
| `the-keyboard-scanning-routine-mono-basic` | `$37BE` |
| `the-keyboard-scanning-routine-sg6` | `$3761` |
| `the-keyboard-scanning-routine-sg6-basic` | `$393F` |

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
